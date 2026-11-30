#include "gim6010.h"
#include <Dbg/dbg.h>
#include <zygo/math/common/scalar.h>
#include <zygo/dbg/useful_macros.h>
#include <memory.h> // for memcpy
#include <cmath>
#include <stdio.h>


//!!#ifdef USE_GIM6010

#include <MotorState/motor_state.h>

const u32 MAX_WAITFORSTATE_INIT_DELAY_MS = 500;
const u32 MIN_DELAY_BETWEEN_IDENTICAL_SET_ANGLES_MS = 100;
const float SAFETY_VELOCITY_MARGIN = 1.5f;


Gim6010::Gim6010(
    MyCan & can,
    u8 node_id,
    float max_velocity_deg_s,
    //float safety_velocity_margin,
    float max_output_torque_Nm,
    float gear_ratio,
    float angle_addon_deg,
    bool is_inverted,
    u32 encoder_max_dt,
    u32 heartbeat_max_dt
    )
  : can         ( can )
  , node_id     ( node_id )

  , max_velocity_deg_s    ( max_velocity_deg_s )
  //, safety_velocity_margin( safety_velocity_margin )
  , max_output_torque_Nm  ( max_output_torque_Nm )

  , gear_ratio      ( gear_ratio )
  , angle_addon_deg ( angle_addon_deg )

  , is_inverted       ( is_inverted )
  , encoder_max_dt    ( encoder_max_dt )
  , heartbeat_max_dt  ( heartbeat_max_dt )

  , mode              ( Gim6010_ControlMode::UNKNOWN )
  , input_mode        ( Gim6010_InputMode::NONE )

  , target_angle_deg      ( 0.0f )
  , target_velocity_deg_s ( 0.0f )
  , has_target_angle      ( false )
  , has_target_velocity   ( false )
  , last_position_tx_ms ( 0 )

  , position_tx_pending       ( false )
  , position_tx_fail_since_ms ( 0 )
  , last_tx_delay_log_ms      ( 0 )

  , target_velocity_ff_deg_s ( 0.0f )
  , target_torque_ff_nm      ( 0.0f )
  , target_vel_ff_int        ( 0 )
  , target_torque_ff_int     ( 0 )
{
  MyAssert( node_id < CAN_NODES_PER_BUS || node_id == NO_NODE_ID ); // ODrive IDs 0..5 are valid in this project.
  MyAssert( motorId() < MOTORS_COUNT    || node_id == NO_NODE_ID );
  MyAssert( gear_ratio >= 1.0f && gear_ratio <= 50.0f );

  MyAssert( max_velocity_deg_s    > EPSILON );
  MyAssert( max_output_torque_Nm  > EPSILON );

  setName( nullptr, nullptr );
}

void Gim6010::setName( char const* owner_name, char const* joint_name )
{
  char where[16];
  if ( node_id == NO_NODE_ID )
    snprintf( where, sizeof(where), "no drive" );
  else
    snprintf( where, sizeof(where), "CAN%u #%u", (unsigned)can.busIndex(), (unsigned)node_id );

  if ( owner_name && owner_name[0] )
    snprintf( tag_str, sizeof(tag_str), "%s %s (%s)", owner_name, joint_name ? joint_name : "", where );
  else
    snprintf( tag_str, sizeof(tag_str), "%s", where );
}

Gim6010::~Gim6010()
{
}

bool Gim6010::reset()
{
  logg( "Gim6010::reset()  %s", tag() );

  mode = Gim6010_ControlMode::UNKNOWN;
  invalidateTargetCache();

  if ( HAL_OK != can.sendStd( node_id, (u8)Gim6010_Command::CLEAR_ERRORS, NULL, 0 ) )
    return false;

  HAL_Delay( 10 );

  return setStateIdle();
}

bool Gim6010::setLimitsDegSimple( float traj_velocity_deg_s, float current_limit_A )
{
  return setLimitsDeg( traj_velocity_deg_s, traj_velocity_deg_s * SAFETY_VELOCITY_MARGIN, current_limit_A );
}

bool Gim6010::setLimitsDeg( float traj_velocity_deg_s, float safety_velocity_deg_s, float current_limit_A )
{
  // MyAssertRet2, not MyAssert: MyAssert ends in a bare "return;", which does not compile in a function that returns a value -
  // so with DEBUG defined this file did not build, and the asserts of the whole project had never run.
  MyAssertRet2( traj_velocity_deg_s   > EPSILON, false );
  MyAssertRet2( safety_velocity_deg_s > EPSILON, false );
  MyAssertRet2( current_limit_A       > EPSILON, false );

  if ( !std::isfinite( traj_velocity_deg_s   ) || traj_velocity_deg_s   <= EPSILON
    || !std::isfinite( safety_velocity_deg_s ) || safety_velocity_deg_s <= EPSILON
    || !std::isfinite( current_limit_A       ) || current_limit_A       <= EPSILON
    )
  {
    logErr( "%s: invalid limits - vel=%0.3f safety=%0.3f current=%0.3f (setLimitsDeg)", tag(), traj_velocity_deg_s, safety_velocity_deg_s, current_limit_A );
    return false;
  }

  // The emergency threshold is set no higher than the motor's physical limit, and the operating speed is kept safely below that threshold;
  // otherwise, controller.vel_limit would simply clip the command, and the profile would never reach its target speed.
  applyMax( safety_velocity_deg_s, max_velocity_deg_s );
  applyMax( traj_velocity_deg_s, safety_velocity_deg_s / SAFETY_VELOCITY_MARGIN );

  const float safety_vel_turns_s = safety_velocity_deg_s * gear_ratio / 360.0f;
  const float traj_vel_turns_s   = traj_velocity_deg_s   * gear_ratio / 360.0f;

  // Safety limit first, then operating speed: in reverse order, the profile would momentarily exceed the threshold before it has even been raised.
  HAL_StatusTypeDef res = can.sendTwoFloats( node_id, (u8)Gim6010_Command::SET_LIMITS, safety_vel_turns_s, current_limit_A );
  HAL_Delay( 5 );
  if ( HAL_OK != res )
  {
    logErr( "%s: SET_LIMITS failed (setLimitsDeg)", tag() );
    return false;
  }

  res = can.sendFloat( node_id, (u8)Gim6010_Command::SET_TRAJ_VEL_LIMIT, traj_vel_turns_s );
  HAL_Delay( 5 );
  if ( HAL_OK != res )
  {
    logErr( "%s: SET_TRAJ_VEL_LIMIT failed (setLimitsDeg)", tag() );
    return false;
  }

  return true;
}

void Gim6010::shiftZeroDeg( float delta_joint_deg )
{
  //const float sign = is_inverted ? -1.0f : 1.0f;
  angle_addon_deg += delta_joint_deg; // sign *

  // The coordinate system has changed - a cached target no longer means the same thing.
  invalidateTargetCache();
}

// Expands the driver display to the window where the joint can physically be.
// Call ONCE after entering the closed loop and BEFORE the first setAngle*.
// Angles are passed in DRIVE coordinates (for the knee, this is a2 = q1 + q2, not q2!).
void Gim6010::logAngle( char const* when ) const
{
  if ( node_id == NO_NODE_ID )
    return;

  const u8 motor_id = motorId();
  takeOneMotorSnapshot( motor_id );
  MotorState const& m = motors_snapshot[motor_id];

  if ( m.encoder.last_t == 0 )
  {
    logg( "%s%-30s no encoder data yet", when, tag() );
    return;
  }

  const float own_deg = ( is_inverted ? -1.0f : 1.0f ) * m.encoder.pos * 360.0f / gear_ratio;
  logg( "%s%-30s %+9.4f turns  own %+8.2f  addon %+8.2f  ->  joint %+8.2f deg   (encoder %lu ms old)", when, tag(),
        m.encoder.pos, own_deg, angle_addon_deg, own_deg - angle_addon_deg, (unsigned long)( HAL_GetTick() - m.encoder.last_t ) );
}

bool Gim6010::readAnglesDeg( float& own_deg, float& joint_deg ) const
{
  if ( node_id == NO_NODE_ID )
    return false;

  const u8 motor_id = motorId();
  takeOneMotorSnapshot( motor_id );
  MotorState const& m = motors_snapshot[motor_id];
  if ( m.encoder.last_t == 0 || !std::isfinite( m.encoder.pos ) )
    return false;

  own_deg   = ( is_inverted ? -1.0f : 1.0f ) * m.encoder.pos * 360.0f / gear_ratio;
  joint_deg = own_deg - angle_addon_deg;
  return true;
}

bool Gim6010::hasEncoderData() const
{
  if ( node_id == NO_NODE_ID )
    return true;

  const u8 motor_id = motorId();
  takeOneMotorSnapshot( motor_id );
  return motors_snapshot[motor_id].encoder.last_t != 0;
}

bool Gim6010::alignZeroToJointRange( float min_joint_deg, float max_joint_deg, float tolerance_deg, float ambiguity_period_motor_turns )
{
  const float range_deg = max_joint_deg - min_joint_deg;
  logg( "Gim6010::alignZeroToJointRange( min_joint_deg %0.2f, max_joint_deg %0.2f, tolerance_deg %0.2f )", min_joint_deg, max_joint_deg, tolerance_deg );
  MyAssertRet2( range_deg > 0.0f, false );

  const float period_turns     = (ambiguity_period_motor_turns > 0.0f) ? ambiguity_period_motor_turns : gear_ratio;
  const float period_joint_deg = period_turns * 360.0f / gear_ratio;

  if ( range_deg >= period_joint_deg )
  {
    logErr( "%s: zero NOT resolvable - window %0.1f deg >= ambiguity period %0.1f deg", tag(), range_deg, period_joint_deg );
    return false;
  }

  const u8 motor_id = motorId();
  takeOneMotorSnapshot( motor_id );

  MotorState const & m = motors_snapshot[motor_id];
  const u32 now_ms = HAL_GetTick();
  const u32 age_ms = now_ms - m.encoder.last_t;

  if ( m.encoder.last_t == 0
    || age_ms > encoder_max_dt
    || !std::isfinite( m.encoder.pos )
    || !std::isfinite( m.encoder.vel )
    )
  {
    logErr( "%s: no fresh encoder data (age %lu ms) -- can NOT align", tag(), age_ms );
    return false;
  }

  if ( m.heartbeat.last_t == 0
    || m.heartbeat.axis_error != 0
    || (now_ms - m.heartbeat.last_t) > heartbeat_max_dt
    )
  {
    logErr( "%s: heartbeat stale or axis fault 0x%08lX -- can NOT align", tag(), m.heartbeat.axis_error );
    return false;
  }

  const float pos_turns = curPosTurns( false );
  const float mid_turns = jointAngleDegToMotorTurns( 0.5f * (min_joint_deg + max_joint_deg) );

  // One output shaft revolution == gear_ratio rotor revolutions
  const float k = roundf( (pos_turns - mid_turns) / period_turns );

  // What the check works with, all of it (UART only): the drive's own reading, the addon, the joint angle, and the unwrap it is about to try.
  {
    const float own_deg = ( is_inverted ? -1.0f : 1.0f ) * pos_turns * 360.0f / gear_ratio;
    logg( "  %s: %+0.4f turns  own %+0.2f deg  addon %+0.2f  ->  joint %+0.2f deg;  window [%0.2f .. %0.2f] +-%0.2f;  unwrap by %+0.0f output rev(s)",
          tag(), pos_turns, own_deg, angle_addon_deg, own_deg - angle_addon_deg, min_joint_deg, max_joint_deg, tolerance_deg, k );
  }

  // joint = sign * motor_deg - addon, so k extra output revolutions in MOTOR coordinates show up as sign * k * period in the joint reading.
  const float sign                = is_inverted ? -1.0f : 1.0f;
  const float old_addon_deg       = angle_addon_deg;
  const float candidate_addon_deg = old_addon_deg + sign * k * period_joint_deg;

  angle_addon_deg = candidate_addon_deg;
  const float now_deg = motorTurnsToJointAngleDeg( pos_turns );
  const bool  ok      = (now_deg >= min_joint_deg - tolerance_deg)
                     && (now_deg <= max_joint_deg + tolerance_deg);

  if ( !ok )
  {
    angle_addon_deg = old_addon_deg;
    logErr( "%s: angle %0.2f deg OUTSIDE its range -- NOT arming (range [%0.2f .. %0.2f] +-%0.2f)", tag(), now_deg, min_joint_deg, max_joint_deg, tolerance_deg );
    return false;
  }

  if ( !isZero( k ) )
  {
    invalidateTargetCache();
    logg( "%s: unwrapped by %+0.1f output rev(s),  addon -> %0.2f deg", tag(), k, angle_addon_deg );
  }

  return true;
}

bool Gim6010::waitForIdle( u32 timeout_ms )
{
  return waitForState( Gim6010_AxisState::IDLE, timeout_ms );
}

bool Gim6010::waitForState( Gim6010_AxisState const & needed_state, u32 timeout_ms )
{
  logg( "-----------------------------------------" );
  logg( "Gim6010::waitForState( %d )  %s", (u8)needed_state, tag() );

  u8 motor_id = motorId();
  logg( "   can bus index %d  motor_id %d", can.busIndex(), motor_id );
  MotorState const & motor = motors_snapshot[motor_id];

  u32 t0 = HAL_GetTick();
  while ( (HAL_GetTick() - t0) < timeout_ms )
  {
    HAL_Delay( 100 );
    u32 t = HAL_GetTick();

    takeOneMotorSnapshot( motor_id );

    // Only a heartbeat received AFTER this wait began counts. An older one still shows the state (and the error) from before the command:
    // right after CLEAR_ERRORS it would report the fault that has just been cleared, and a drive that has gone silent
    // would "confirm" its last state forever.
    const bool hb_is_new = motor.heartbeat.last_t != 0
                        && (u32)( motor.heartbeat.last_t - t0 ) < 0x80000000u;
    if ( !hb_is_new )
    {
      logg( "  %s   no new heartbeat yet", tag() );
      continue;
    }

    Gim6010_AxisState state = (Gim6010_AxisState)motor.heartbeat.axis_state;

    if ( motor.heartbeat.axis_error != 0 )
    {
      logErr( "%s: axis fault 0x%08lX (waiting for state %d)", tag(), motor.heartbeat.axis_error, (u8)needed_state );
      return false;
    }

    logg( "  %s   state %d", tag(), (u8)state );

    if ( state == needed_state )
    {
      u32 dt = t - t0;
      logg( "needed state achieved! returning true   total time: %ds %dms\n", dt/1000, dt%1000 );
      return true;
    }
  }

  logg( "Timeout, returning false" );
  return false;
}

bool Gim6010::waitForTargetAngle( float pos_tolerance_deg, float velocity_tolerance_deg_s, u32 timeout_ms )
{
  //logg( "Gim6010::waitForTargetAngle( pos_tolerance_deg %0.3f, velocity_tolerance_deg_s %0.3f )  node_id %d  has_target_angle %s  target_angle_deg %0.3f", pos_tolerance_deg, velocity_tolerance_deg_s, node_id, B2STR(has_target_angle), target_angle_deg );

  if ( !has_target_angle )
    return false;

  u8 motor_id = motorId();
  MotorState const & motor = motors_snapshot[motor_id];

  if ( motor.heartbeat.last_t == 0 )
    return false;

  u32 t0 = HAL_GetTick();
  float position_deg    = 0.0f;
  float velocity_deg_s  = 0.0f;

  while ( (HAL_GetTick() - t0) < timeout_ms )
  {
    HAL_Delay( 1 );
    u32 t = HAL_GetTick();

    takeOneMotorSnapshot( motor_id );

    if ( motor.heartbeat.last_t == 0 || t - motor.heartbeat.last_t > heartbeat_max_dt )
      continue;

    if ( motor.heartbeat.axis_error != 0 ||
         motor.heartbeat.axis_state != (u8)Gim6010_AxisState::CLOSED_LOOP_CONTROL )
    {
      return false;
    }

    if ( motor.encoder.last_t == 0
      || t - motor.encoder.last_t > encoder_max_dt
      || !std::isfinite( motor.encoder.pos )
      || !std::isfinite( motor.encoder.vel )
      )
    {
      continue;
    }

    position_deg    = motorTurnsToJointAngleDeg         ( motor.encoder.pos );
    velocity_deg_s  = motorTurnsPerSecToJointVelocityDeg( motor.encoder.vel );

    if ( fabsf( position_deg - target_angle_deg ) <= pos_tolerance_deg
      && fabsf( velocity_deg_s ) <= velocity_tolerance_deg_s )
    {
      //u32 dt = t - t0;
      //logg( "needed pos achieved! returning true   total time: %ds %dms", dt/1000, dt%1000 );
      return true;
    }
  }

  logg( "Gim6010::waitForTargetAngle( pos_tolerance_deg %0.3f, velocity_tolerance_deg_s %0.3f )  TIMEOUT  %s  has_target_angle %s  target_angle_deg %0.3f  position_deg %0.3f  velocity_deg_s %0.3f",
      pos_tolerance_deg, velocity_tolerance_deg_s, tag(), B2STR(has_target_angle), target_angle_deg, position_deg, velocity_deg_s );
  return false;
}

// ------------------------------------------------------------------------------
void Gim6010::requestBusVoltageCurrent()
{
  can.sendStd( node_id, (u8)Gim6010_Command::GET_BUS_VOLTAGE_CURRENT, nullptr, 0, true );
}

void Gim6010::requestIq()
{
  can.sendStd( node_id, (u8)Gim6010_Command::GET_IQ, nullptr, 0, true );
}

// The command ids are the same in both ODrive protocol generations, their meaning is not: 0x04 is Get_Encoder_Error on 0.5.x but RxSdo
// (an endpoint request) on genuine 0.6.x - so a drive on a real 0.6 protocol (odrive_05 = false) gets only 0x03. The GIM6010 firmware here
// numbers itself 0.6.x but is built on 0.5 (odrivetool shows 0.5's axis/motor/encoder error tree): RobotDog asks it the 0.5 way.
// All of them go out as RTR: a request to send, the drive changes nothing.
static const u8 DIAG_GET_ERROR         = 0x03;
static const u8 DIAG_GET_ENCODER_ERROR = 0x04;
static const u8 DIAG_GET_ENCODER_COUNT = 0x0A;

void Gim6010::requestDiagnostics( bool odrive_05 )
{
  if ( node_id == NO_NODE_ID )
    return;

  can.sendStd( node_id, (u8)Gim6010_Command::GET_BUS_VOLTAGE_CURRENT, nullptr, 0, true );
  can.sendStd( node_id, DIAG_GET_ERROR, nullptr, 0, true );
  if ( odrive_05 )
  {
    can.sendStd( node_id, DIAG_GET_ENCODER_ERROR, nullptr, 0, true );
    can.sendStd( node_id, DIAG_GET_ENCODER_COUNT, nullptr, 0, true );
  }
}

bool Gim6010::readRawEstimates( float& pos_turns, float& vel_turns_s, u32& age_ms ) const
{
  if ( node_id == NO_NODE_ID )
    return false;

  const u8 motor_id = motorId();
  takeOneMotorSnapshot( motor_id );
  MotorState const& m = motors_snapshot[motor_id];
  if ( m.encoder.last_t == 0 )
    return false;

  pos_turns   = m.encoder.pos;
  vel_turns_s = m.encoder.vel;
  age_ms      = HAL_GetTick() - m.encoder.last_t;
  return true;
}

// Bit names: ODrive 0.6 ODriveError (GIM) and ODrive 0.5 Encoder::Error (ODESC). The hex value is always printed too.
struct DiagBitName { u32 bit; char const* name; };

static const DiagBitName ODRIVE06_ERRORS[] =
{
  { 0x00000001, "INITIALIZING" },            { 0x00000002, "SYSTEM_LEVEL" },          { 0x00000004, "TIMING_ERROR" },
  { 0x00000008, "MISSING_ESTIMATE" },        { 0x00000010, "BAD_CONFIG" },            { 0x00000020, "DRV_FAULT" },
  { 0x00000040, "MISSING_INPUT" },           { 0x00000100, "DC_BUS_OVER_VOLTAGE" },   { 0x00000200, "DC_BUS_UNDER_VOLTAGE" },
  { 0x00000400, "DC_BUS_OVER_CURRENT" },     { 0x00000800, "DC_BUS_OVER_REGEN_CURRENT" },
  { 0x00001000, "CURRENT_LIMIT_VIOLATION" }, { 0x00002000, "MOTOR_OVER_TEMP" },       { 0x00004000, "INVERTER_OVER_TEMP" },
  { 0x00008000, "VELOCITY_LIMIT_VIOLATION" },{ 0x00010000, "POSITION_LIMIT_VIOLATION" },
  { 0x01000000, "WATCHDOG_TIMER_EXPIRED" },  { 0x02000000, "ESTOP_REQUESTED" },       { 0x04000000, "SPINOUT_DETECTED" },
  { 0x08000000, "BRAKE_RESISTOR_DISARMED" }, { 0x10000000, "THERMISTOR_DISCONNECTED" },{ 0x40000000, "CALIBRATION_ERROR" },
};

static const DiagBitName ODRIVE05_ENCODER_ERRORS[] =
{
  { 0x001, "UNSTABLE_GAIN" },      { 0x002, "CPR_POLEPAIRS_MISMATCH" }, { 0x004, "NO_RESPONSE" },
  { 0x008, "UNSUPPORTED_ENCODER_MODE" }, { 0x010, "ILLEGAL_HALL_STATE" }, { 0x020, "INDEX_NOT_FOUND_YET" },
  { 0x040, "ABS_SPI_TIMEOUT" },    { 0x080, "ABS_SPI_COM_FAIL" },       { 0x100, "ABS_SPI_NOT_READY" },
  { 0x200, "HALL_NOT_CALIBRATED_YET" },
};

template<size_t N>
static int appendBitNames( char* out, int size, u32 value, DiagBitName const (&names)[N] )
{
  int n = 0;
  for ( size_t i = 0; i < N && n < size; ++i )
    if ( value & names[i].bit )
      n += snprintf( out + n, size - n, "%s%s", n ? "," : " (", names[i].name );
  if ( n > 0 && n < size )
    n += snprintf( out + n, size - n, ")" );
  return n;
}

static u32 diagU32( u8 const* data, int offset )
{
  u32 v;
  memcpy( &v, data + offset, 4 );
  return v;
}

void Gim6010::logDiagnostics( bool odrive_05, char const* note ) const
{
  if ( node_id == NO_NODE_ID )
    return;

  const u8 motor_id = motorId();
  takeOneMotorSnapshot( motor_id );
  MotorState const& m   = motors_snapshot[motor_id];
  const u32         now = HAL_GetTick();

  char line[400];
  int  n = snprintf( line, sizeof(line), "  %-30s", tag() );

  // The encoder frame exactly as it came: the value and its bits, so "exactly 0.0" and "a tiny number" can be told apart.
  if ( m.encoder.last_t == 0 )
    n += snprintf( line + n, sizeof(line) - n, " enc: NOTHING received" );
  else
    n += snprintf( line + n, sizeof(line) - n, " enc pos %+.6g [%08lX] vel %+.6g [%08lX] %lu ms ago",
                   (double)m.encoder.pos, (unsigned long)diagU32( (u8 const*)&m.encoder.pos, 0 ),
                   (double)m.encoder.vel, (unsigned long)diagU32( (u8 const*)&m.encoder.vel, 0 ),
                   (unsigned long)( now - m.encoder.last_t ) );

  if ( m.heartbeat.last_t == 0 )
    n += snprintf( line + n, sizeof(line) - n, " | hb: NOTHING" );
  else
  {
    n += snprintf( line + n, sizeof(line) - n, " | hb state %u err %08lX bytes5-7 %02X %02X %02X",
                   (unsigned)m.heartbeat.axis_state, (unsigned long)m.heartbeat.axis_error,
                   m.heartbeat.extra[0], m.heartbeat.extra[1], m.heartbeat.extra[2] );
    if ( !odrive_05 && n < (int)sizeof(line) )
      n += appendBitNames( line + n, sizeof(line) - n, m.heartbeat.axis_error, ODRIVE06_ERRORS );
    else if ( odrive_05 && ( m.heartbeat.extra[0] | m.heartbeat.extra[1] | ( m.heartbeat.extra[2] & 0x7F ) ) && n < (int)sizeof(line) )
      n += snprintf( line + n, sizeof(line) - n, " (flags:%s%s%s)", m.heartbeat.extra[0] ? " MOTOR" : "",
                     m.heartbeat.extra[1] ? " ENCODER" : "", ( m.heartbeat.extra[2] & 0x7F ) ? " CONTROLLER" : "" );
  }

  if ( n < (int)sizeof(line) )
    n += ( m.bus.last_t != 0 && now - m.bus.last_t < 2000 )
       ? snprintf( line + n, sizeof(line) - n, " | vbus %.2f V %.2f A", (double)m.bus.voltage, (double)m.bus.current )
       : snprintf( line + n, sizeof(line) - n, " | vbus --" );

  DriveReplyState const& err = m.reply[DRIVE_REPLY_GET_ERROR];
  if ( n < (int)sizeof(line) )
  {
    if ( err.last_t == 0 )
      n += snprintf( line + n, sizeof(line) - n, odrive_05 ? " | motor err --" : " | errors --" );
    else if ( odrive_05 )
      n += snprintf( line + n, sizeof(line) - n, " | motor err %08lX%08lX",
                     (unsigned long)diagU32( err.data, 4 ), (unsigned long)diagU32( err.data, 0 ) );
    else
    {
      const u32 active = diagU32( err.data, 0 );
      n += snprintf( line + n, sizeof(line) - n, " | active %08lX disarm %08lX", (unsigned long)active, (unsigned long)diagU32( err.data, 4 ) );
      if ( n < (int)sizeof(line) )
        n += appendBitNames( line + n, sizeof(line) - n, active, ODRIVE06_ERRORS );
    }
  }

  if ( odrive_05 && n < (int)sizeof(line) )
  {
    DriveReplyState const& enc_err = m.reply[DRIVE_REPLY_GET_ENCODER_ERROR];
    DriveReplyState const& count   = m.reply[DRIVE_REPLY_GET_ENCODER_COUNT];

    if ( enc_err.last_t == 0 )
      n += snprintf( line + n, sizeof(line) - n, " | enc err --" );
    else
    {
      const u32 e = diagU32( enc_err.data, 0 );
      n += snprintf( line + n, sizeof(line) - n, " | enc err %08lX", (unsigned long)e );
      if ( n < (int)sizeof(line) )
        n += appendBitNames( line + n, sizeof(line) - n, e, ODRIVE05_ENCODER_ERRORS );
    }

    if ( n < (int)sizeof(line) )
    {
      if ( count.last_t == 0 )
        n += snprintf( line + n, sizeof(line) - n, " | count --" );
      else
      {
        int32_t shadow, in_cpr;
        memcpy( &shadow, count.data,     4 );
        memcpy( &in_cpr, count.data + 4, 4 );
        n += snprintf( line + n, sizeof(line) - n, " | count %ld (in cpr %ld)", (long)shadow, (long)in_cpr );
      }
    }
  }

  if ( note && note[0] && n < (int)sizeof(line) )
    snprintf( line + n, sizeof(line) - n, " | %s", note );

  logg( "%s", line );
}

// ------------------------------------------------------------------------------
bool Gim6010::setModeVelocity()
{
  //logg( "Gim6010::setModeVelocity()  node_id %d  mode %d  input_mode %d", node_id, mode, (u8)input_mode );

  Gim6010_InputMode new_input_mode = Gim6010_InputMode::PASSTHROUGH;

  if ( isModeVelocity() && input_mode == new_input_mode )
    return true;

  HAL_StatusTypeDef res = can.sendTwoU32( node_id, (u8)Gim6010_Command::SET_CONTROLLER_MODE, (u32)Gim6010_ControlMode::VELOCITY_CONTROL, (u32)new_input_mode );
  HAL_Delay( 5 );
  if ( HAL_OK != res )
    return false;

  mode = Gim6010_ControlMode::VELOCITY_CONTROL;
  input_mode = new_input_mode;

  invalidateTargetCache();
  return true;
}

bool Gim6010::setModePosition( bool use_trap_traj )
{
  //logg( "Gim6010::setModePosition( use_trap_traj %s )  node_id %d  mode %d  input_mode %d", B2STR(use_trap_traj), node_id, mode, (u8)input_mode );

  Gim6010_InputMode new_input_mode = use_trap_traj
      ? Gim6010_InputMode::TRAP_TRAJ
      : Gim6010_InputMode::PASSTHROUGH;

  if ( isModePosition() && input_mode == new_input_mode )
    return true;

  HAL_StatusTypeDef res = can.sendTwoU32(
      node_id
    , (u8)Gim6010_Command::SET_CONTROLLER_MODE
    , (u32)Gim6010_ControlMode::POSITION_CONTROL
    , (u32)new_input_mode
    );

  HAL_Delay( 5 );
  if ( HAL_OK != res )
    return false;

  mode = Gim6010_ControlMode::POSITION_CONTROL;
  input_mode = new_input_mode;

  invalidateTargetCache();
  return true;
}

// ------------------------------------------------------------------------------
bool Gim6010::requestStateIdle( bool quiet )
{
  if ( !quiet )
    logg( "Gim6010::requestStateIdle()  %s", tag() );

  invalidateTargetCache();
  return HAL_OK == can.sendU32( node_id, (u16)Gim6010_Command::SET_AXIS_STATE, (u32)Gim6010_AxisState::IDLE );
}

bool Gim6010::setStateIdle() // motor disable
{
  logg( "Gim6010::setStateIdle()  %s", tag() );
  if ( !requestStateIdle() )
    return false;

  return waitForIdle();
}

bool Gim6010::requestStateClosedLoop()
{
  logg( "Gim6010::requestStateClosedLoop()  %s", tag() );
  invalidateTargetCache();
  return HAL_OK == can.sendU32( node_id, (u16)Gim6010_Command::SET_AXIS_STATE, (u32)Gim6010_AxisState::CLOSED_LOOP_CONTROL );
}

bool Gim6010::setStateClosedLoop() // motor enable
{
  logg( "Gim6010::setStateClosedLoop()  %s", tag() );
  if ( !requestStateClosedLoop() )
    return false;

  return waitForState( Gim6010_AxisState::CLOSED_LOOP_CONTROL );
}

bool Gim6010::calibrateMotor()
{
  logg( "Gim6010::calibrateMotor()  %s", tag() );
  has_target_angle    = false;
  has_target_velocity = false;

  if ( HAL_OK != can.sendU32( node_id, (u16)Gim6010_Command::SET_AXIS_STATE, (u32)Gim6010_AxisState::MOTOR_CALIBRATION ) )
    return false;

  if ( !waitForState( Gim6010_AxisState::MOTOR_CALIBRATION, MAX_WAITFORSTATE_INIT_DELAY_MS ) )
    return false;

  return waitForIdle();
}

bool Gim6010::calibrateEncoder()
{
  logg( "Gim6010::calibrateEncoder()  %s", tag() );
  has_target_angle    = false;
  has_target_velocity = false;

  if ( HAL_OK != can.sendU32( node_id, (u16)Gim6010_Command::SET_AXIS_STATE, (u32)Gim6010_AxisState::ENCODER_OFFSET_CALIBRATION ) )
    return false;

  if ( !waitForState( Gim6010_AxisState::ENCODER_OFFSET_CALIBRATION, MAX_WAITFORSTATE_INIT_DELAY_MS ) )
    return false;

  return waitForIdle();
}

bool Gim6010::requestEncoderIndexSearch()
{
  has_target_angle    = false;
  has_target_velocity = false;
  
  invalidateTargetCache();
  if ( HAL_OK != can.sendU32( node_id, (u16)Gim6010_Command::SET_AXIS_STATE, (u32)Gim6010_AxisState::ENCODER_INDEX_SEARCH ) )
    return false;

  if ( !waitForState( Gim6010_AxisState::ENCODER_INDEX_SEARCH, MAX_WAITFORSTATE_INIT_DELAY_MS ) ) // this should be very fast
    return false;

  return true;
}

bool Gim6010::calibrateEncoderIndex() //bool wait_for_idle
{
  logg( "Gim6010::calibrateEncoderIndex()  %s", tag() );
  if ( !requestEncoderIndexSearch() )
    return false;

  //if ( !waitForState( Gim6010_AxisState::ENCODER_INDEX_SEARCH, MAX_WAITFORSTATE_INIT_DELAY_MS ) ) // this should be very fast
  //  return false;

  //if ( wait_for_idle )
    return waitForIdle();

  //return true;
}


// ------------------------------------------------------------------------------
bool Gim6010::isInClosedLoop()
{
  u8 motor_id = motorId();

  takeOneMotorSnapshot( motor_id );
  MotorState const & m = motors_snapshot[motor_id];

  if ( m.heartbeat.last_t == 0 )
    return false;

  // At the same time, we check the freshness of the heartbeat - otherwise the status is outdated/the engine is offline
  u32 age = HAL_GetTick() - m.heartbeat.last_t;
  if ( age > heartbeat_max_dt )
    return false;

  return m.heartbeat.axis_state == (u8)Gim6010_AxisState::CLOSED_LOOP_CONTROL;
}

bool Gim6010::checkIsAlive( u32 timeout_ms )
{
  u8 motor_id = motorId();
  takeOneMotorSnapshot( motor_id );
  MotorState const & m = motors_snapshot[motor_id];

  if ( m.heartbeat.last_t == 0 )
  {
    logErr( "%s OFFLINE (no heartbeat at all)", tag() );
    return false;
  }

  u32  age    = HAL_GetTick() - m.heartbeat.last_t;
  bool online = age < timeout_ms;
  bool fault  = m.heartbeat.axis_error != 0;

  if ( !online )
  {
    logErr( "%s OFFLINE (heartbeat %lu ms old)", tag(), age );
    return false;
  }

  if ( fault )
  {
    logErr( "%s FAULT, err 0x%08lX", tag(), m.heartbeat.axis_error );
    // TODO:
    //stop();   // или setStateIdle() + clear_errors + повторный arming
    return false;
  }

  return true;
}

bool Gim6010::checkIsOnline( u32 timeout_ms )
{
  u8 motor_id = motorId();

  takeOneMotorSnapshot( motor_id );
  MotorState const & m = motors_snapshot[motor_id];

  if ( m.heartbeat.last_t == 0 )
    return false;

  // At the start, last_t == 0 => age large => false, until the first heartbeat arrives - this is correct.
  u32 age = HAL_GetTick() - m.heartbeat.last_t;
  return age < timeout_ms;
}

bool Gim6010::checkHasFault()
{
  u8 motor_id = motorId();

  takeOneMotorSnapshot( motor_id );
  return motors_snapshot[motor_id].heartbeat.axis_error != 0;
}

u32 Gim6010::getAxisError()
{
  u8 motor_id = motorId();

  takeOneMotorSnapshot( motor_id );
  return motors_snapshot[motor_id].heartbeat.axis_error;
}

bool Gim6010::isIdleInSnapshot( u32 now ) const
{
  MotorState const & m = motors_snapshot[motorId()];

  return m.heartbeat.last_t != 0
      && now - m.heartbeat.last_t <= heartbeat_max_dt
      && m.heartbeat.axis_state == (u8)Gim6010_AxisState::IDLE;
}

void Gim6010::invalidateTargetCache()
{
  has_target_angle    = false;
  has_target_velocity = false;
  position_tx_pending = false;
}

// ------------------------------------------------------------------------------
float Gim6010::curPosTurns( bool take_snapshot ) const
{
  u8 motor_id = motorId();
  if ( take_snapshot )
    takeOneMotorSnapshot( motor_id );

  return motors_snapshot[motor_id].encoder.pos;
}

float Gim6010::curPosDeg( bool take_snapshot ) const
{
  const u8 motor_id = motorId();
  if ( take_snapshot )
    takeOneMotorSnapshot( motor_id );

  return motorTurnsToJointAngleDeg( motors_snapshot[motor_id].encoder.pos );
}

float Gim6010::curPosRad( bool take_snapshot ) const
{
  return DEG2RAD( curPosDeg( take_snapshot ) );
}

float Gim6010::curVelocityDegPerSec( bool take_snapshot ) const
{
  const u8 motor_id = motorId();
  if ( take_snapshot )
    takeOneMotorSnapshot( motor_id );

  return motorTurnsPerSecToJointVelocityDeg( motors_snapshot[motor_id].encoder.vel );
}

float Gim6010::curVelocityRadPerSec( bool take_snapshot ) const
{
  return DEG2RAD( curVelocityDegPerSec( take_snapshot ) );
}

// ------------------------------------------------------------------------------
bool Gim6010::setAngleRad( float angle_rad, float velocity_ff_rad_s, float output_torque_ff_nm )
{
  return setAngleDeg( RAD2DEG(angle_rad), RAD2DEG(velocity_ff_rad_s), output_torque_ff_nm );
}

bool Gim6010::setAngleDeg( float angle_deg, float velocity_ff_deg_s, float output_torque_ff_nm )
{
  return sendPositionTarget( angle_deg, velocity_ff_deg_s, output_torque_ff_nm, 0 );
}

bool Gim6010::streamAngleRad( float angle_rad, float velocity_ff_rad_s, float output_torque_ff_nm, u32 tx_tolerance_ms )
{
  return sendPositionTarget( RAD2DEG(angle_rad), RAD2DEG(velocity_ff_rad_s), output_torque_ff_nm, tx_tolerance_ms );
}

bool Gim6010::streamAngleDeg( float angle_deg, float velocity_ff_deg_s, float output_torque_ff_nm, u32 tx_tolerance_ms )
{
  return sendPositionTarget( angle_deg, velocity_ff_deg_s, output_torque_ff_nm, tx_tolerance_ms );
}

bool Gim6010::sendPositionTarget( float angle_deg, float velocity_ff_deg_s, float output_torque_ff_nm, u32 tx_tolerance_ms )
{
  //logg( "Gim6010::setAngleDeg( %0.2f )   target_angle_deg %0.2f  angle_addon_deg %0.2f  node_id %d", angle_deg, target_angle_deg, angle_addon_deg, node_id );

  if ( !isModePosition() )
  {
    logErr( "Not in POSITION_CONTROL!  mode %d", mode );
    return false;
  }

  if ( !std::isfinite( angle_deg )
    || !std::isfinite( velocity_ff_deg_s )
    || !std::isfinite( output_torque_ff_nm )
    )
  {
    logErr( "Gim6010::setAngleDeg(): non-finite command" );
    return false;
  }

  toRange( velocity_ff_deg_s  , -max_velocity_deg_s  , max_velocity_deg_s   );
  toRange( output_torque_ff_nm, -max_output_torque_Nm, max_output_torque_Nm );

  const float target_motor_turns        = jointAngleDegToMotorTurns         ( angle_deg );
  const float velocity_ff_motor_turns_s = jointVelocityDegToMotorTurnsPerSec( velocity_ff_deg_s );
  const float torque_ff_motor_nm        = outputTorqueToMotorTorque         ( output_torque_ff_nm );

  i16 vel_ff_int    = packFloat_to_Milli_I16( velocity_ff_motor_turns_s );
  i16 torque_ff_int = packFloat_to_Milli_I16( torque_ff_motor_nm );

  // Keep stationary axes alive if their firmware has a CAN setpoint watchdog.
  // Avoid saturating the bus: identical commands at most every MIN_DELAY_BETWEEN_IDENTICAL_SET_ANGLES_MS.
  // "Identical" includes the feed-forwards exactly as they would be packed: a new torque on the same angle (a load fading in during a HOLD) goes out at once.
  // A target that is still waiting for a free TX slot is never "identical": the drive has not received it.
  const u32 now = HAL_GetTick();

  if ( has_target_angle
    && !position_tx_pending
    && eq( angle_deg, target_angle_deg )
    && vel_ff_int    == target_vel_ff_int
    && torque_ff_int == target_torque_ff_int
    && now - last_position_tx_ms < MIN_DELAY_BETWEEN_IDENTICAL_SET_ANGLES_MS )
    return true;

  u8 b[8];
  MyCan::packLE_f32( &b[0], target_motor_turns );

  MyCan::packLE_i16( &b[4],    vel_ff_int );
  MyCan::packLE_i16( &b[6], torque_ff_int );

  if ( HAL_OK != can.sendStd( node_id, (u8)Gim6010_Command::SET_INPUT_POS, b, 8 ) )
  {
    // One-shot command: the caller deals with it. The cache is left alone - it still describes what the drive really has.
    if ( tx_tolerance_ms == 0 )
      return false;

    // Stream: remember what the drive SHOULD have; the next call sends it (see streamAngleDeg()).
    if ( !position_tx_pending )
    {
      position_tx_pending       = true;
      position_tx_fail_since_ms = now;
    }

    target_angle_deg = angle_deg;
    has_target_angle = true;

    target_velocity_ff_deg_s = velocity_ff_deg_s;
    target_torque_ff_nm      = output_torque_ff_nm;
    target_vel_ff_int        = vel_ff_int;
    target_torque_ff_int     = torque_ff_int;

    const u32 gap_ms = now - position_tx_fail_since_ms;
    if ( gap_ms <= tx_tolerance_ms )
      return true;

    logErr( "%s: no position target sent for %lu ms", tag(), (unsigned long)gap_ms );
    return false;
  }

  if ( position_tx_pending )
  {
    position_tx_pending = false;

    // At most one line a second per drive: a bus that keeps choking must not flood the log.
    if ( now - last_tx_delay_log_ms >= 1000 )
    {
      last_tx_delay_log_ms = now;
      logg( "%s: position target went out %lu ms late (CAN TX was busy)", tag(), (unsigned long)( now - position_tx_fail_since_ms ) );
    }
  }

  target_angle_deg = angle_deg;
  has_target_angle = true;
  last_position_tx_ms = now;

  target_velocity_ff_deg_s = velocity_ff_deg_s;
  target_torque_ff_nm      = output_torque_ff_nm;
  target_vel_ff_int        = vel_ff_int;
  target_torque_ff_int     = torque_ff_int;
  return true;
}

// Resends the last target WITH its feed-forwards. It used to resend the bare angle, which silently dropped any torque feed-forward to zero.
bool Gim6010::refreshPositionTarget()
{
  return has_target_angle && setAngleDeg( target_angle_deg, target_velocity_ff_deg_s, target_torque_ff_nm );
}

bool Gim6010::setVelocityRad( float velocity_rad_s, float output_torque_ff_nm )
{
  return setVelocityDeg( RAD2DEG(velocity_rad_s), output_torque_ff_nm );
}

bool Gim6010::setVelocityDeg( float velocity_deg_s, float output_torque_ff_nm )
{
  //logg( "Gim6010::setVelocityDeg( %0.2f )  node_id %d", velocity_deg_s, node_id );

  if ( !isModeVelocity() )
  {
    logErr( "Not in VELOCITY_CONTROL!  mode %d", mode );
    return false;
  }

  if ( !std::isfinite( velocity_deg_s )
    || !std::isfinite( output_torque_ff_nm ) )
  {
    logErr( "Gim6010::setVelocityDeg(): non-finite command" );
    return false;
  }

  toRange( velocity_deg_s     , -max_velocity_deg_s  , max_velocity_deg_s   );
  toRange( output_torque_ff_nm, -max_output_torque_Nm, max_output_torque_Nm );

  if ( has_target_velocity && eq( velocity_deg_s, target_velocity_deg_s ) )
    return true;

  const float motor_velocity_turns_s  = jointVelocityDegToMotorTurnsPerSec( velocity_deg_s );
  const float motor_torque_ff_nm      = outputTorqueToMotorTorque         ( output_torque_ff_nm );

  if ( HAL_OK != can.sendTwoFloats( node_id, (u8)Gim6010_Command::SET_INPUT_VEL, motor_velocity_turns_s, motor_torque_ff_nm ) )
    return false;

  target_velocity_deg_s = velocity_deg_s;
  has_target_velocity   = true;
  return true;
}

bool Gim6010::setOutputTorque( float output_torque_nm )
{
  if ( !std::isfinite( output_torque_nm ) )
    return false;

  toRange( output_torque_nm, -max_output_torque_Nm, max_output_torque_Nm );
  const float motor_torque_nm = outputTorqueToMotorTorque( output_torque_nm );

  return HAL_OK == can.sendFloat( node_id, (u8)Gim6010_Command::SET_INPUT_TORQUE, motor_torque_nm );
}

bool Gim6010::stopVelocity()
{
  //logg( "Gim6010::stopVelocity()  node_id %d", node_id );

  if ( !isModeVelocity() )
  {
    logErr( "Not in VELOCITY_CONTROL!  mode %d", mode );
    return false;
  }

  return setVelocityDeg( 0.0f, 0.0f );
}


//!!#endif // USE_GIM6010
