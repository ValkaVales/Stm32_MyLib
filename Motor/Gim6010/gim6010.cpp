#include "gim6010.h"
#include "gim6010_consts.h"
#include <Dbg/dbg.h>
#include <Common/common.h>
#include <MyMath/Common/base.h>
#include <memory.h> // for memcpy


//!!#ifdef USE_GIM6010

#include <MotorState/motor_state.h>


Gim6010::Gim6010( MyCan & can, u8 node_id, float max_velocity_deg_s, float max_output_torque_Nm, float gear_ratio, float angle_addon_deg, bool is_inverted )
  : can         ( can )
  , node_id     ( node_id )

  , max_velocity_deg_s    ( max_velocity_deg_s )
  , max_output_torque_Nm  ( max_output_torque_Nm )

  , gear_ratio      ( gear_ratio )
  , angle_addon_deg ( angle_addon_deg )

  //, has_angle_limits( false )
  //, min_angle_deg   ( 0.0f )
  //, max_angle_deg   ( 0.0f )

  , is_inverted ( is_inverted )
  , mode        ( Gim6010_ControlMode::UNKNOWN )

  //, target_pos_turns  ( 0.0f )
  , target_angle_deg  ( 0.0f )
  , has_target        ( false )
{
  MyAssert( node_id >= 1 );
  MyAssert( motorId() < MOTORS_COUNT );
  MyAssert( gear_ratio >= 1.0f && gear_ratio <= 50.0f );

  MyAssert( max_velocity_deg_s    > EPSILON );
  MyAssert( max_output_torque_Nm  > EPSILON );
}

Gim6010::~Gim6010()
{
}

bool Gim6010::reset()
{
  logg( "Gim6010::reset()  node_id %d", node_id );
  if ( HAL_OK != can.sendStd( node_id, (u8)Gim6010_Command::CLEAR_ERRORS, NULL, 0 ) )
    return false;

  HAL_Delay( 10 );

  return setStateIdle();
}

bool Gim6010::setLimitsDeg( float velocity_limit_deg_s, float current_limit_A )
{
  MyAssert( velocity_limit_deg_s > EPSILON );
  MyAssert( current_limit_A > EPSILON );

  applyMax( velocity_limit_deg_s, max_velocity_deg_s );

  const float motor_velocity_limit_turns_s = velocity_limit_deg_s * gear_ratio / 360.0f;

  HAL_StatusTypeDef res = can.sendTwoFloats( node_id, (u8)Gim6010_Command::SET_LIMITS, motor_velocity_limit_turns_s, current_limit_A );
  HAL_Delay( 5 );
  return HAL_OK == res;
}

/*
void Gim6010::setAngleLimitsDeg( float new_min_angle_deg, float new_max_angle_deg )
{
  MyAssert( new_max_angle_deg > new_min_angle_deg );

  min_angle_deg = new_min_angle_deg;
  max_angle_deg = new_max_angle_deg;
  has_angle_limits = true;

  logg(
    "Gim6010::setAngleLimitsDeg() node_id %d [%0.2f, %0.2f] deg",
    node_id,
    min_angle_deg,
    max_angle_deg
  );
}

void Gim6010::clearAngleLimits()
{
  has_angle_limits = false;
}
*/

bool Gim6010::waitForState( Gim6010_AxisState const & needed_state, u32 timeout_ms )
{
  logg( "-----------------------------------------" );
  logg( "Gim6010::waitForState( %d )  node_id %d", (u8)needed_state, node_id );

  u8 motor_id = motorId();
  MotorState const & motor = motors_snapshot[motor_id];

  u32 t0 = HAL_GetTick();
  while ( (HAL_GetTick() - t0) < timeout_ms )
  {
    HAL_Delay( 100 );
    u32 t = HAL_GetTick();

    takeOneMotorSnapshot( motor_id );
    Gim6010_AxisState state = (Gim6010_AxisState)motor.heartbeat.axis_state;

    logg( "  node_id %d   state %d", node_id, (u8)state );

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
  //logg( "-----------------------------------------" );
  //logg( "Gim6010::waitForTargetAngle( pos_tolerance_deg %0.3f, velocity_tolerance_deg_s %0.3f )  node_id %d  has_target %s  target_pos_turns %0.3f", pos_tolerance_deg, velocity_tolerance_deg_s, node_id, B2STR(has_target), target_pos_turns );

  if ( !has_target )
    return false;

  //float target_turns  = target_pos_turns;
  //float pos_tolerance_turns = pos_tolerance_deg * (gear_ratio / 360.0f);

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

    if ( t - motor.encoder.last_t > 200 ) // no new data from encoder
      continue;

    //float pos = motor.encoder.pos;
    //float vel = motor.encoder.vel;

    //can.checkCanHealth( 200,  motor_id );

    position_deg    = motorTurnsToJointAngleDeg         ( motor.encoder.pos );
    velocity_deg_s  = motorTurnsPerSecToJointVelocityDeg( motor.encoder.vel );

    //logg( "  pos %0.3f  vel %0.3f", pos, vel );

    if ( fabsf( position_deg - target_angle_deg ) <= pos_tolerance_deg
      && fabsf( velocity_deg_s ) <= velocity_tolerance_deg_s )
    {
      //u32 dt = t - t0;
      //logg( "needed pos achieved! returning true   total time: %ds %dms", dt/1000, dt%1000 );
      return true;
    }
  }

  logg( "Gim6010::waitForTargetAngle( pos_tolerance_deg %0.3f, velocity_tolerance_deg_s %0.3f )  TIMEOUT  node_id %d  has_target %s  target_angle_deg %0.3f  position_deg %0.3f  velocity_deg_s %0.3f",
      pos_tolerance_deg, velocity_tolerance_deg_s, node_id, B2STR(has_target), target_angle_deg, position_deg, velocity_deg_s );
  return false;
}

/*
void Gim6010::waitForDuration( u32 duration )
{
  logg( "-----------------------------------------" );
  logg( "Gim6010::waitForDuration( %d )   node_id %d", duration, node_id );

  u32 t0 = HAL_GetTick();

  while ( (HAL_GetTick() - t0) < duration )
    HAL_Delay( 10 );
}
*/

// ------------------------------------------------------------------------------
/*
void Gim6010::requestEncoderEstimates()
{
  can.sendStd( node_id, (u8)Gim6010_Command::GET_ENCODER_ESTIMATES, nullptr, 0, true );
  //HAL_Delay( 10 );
}
*/
void Gim6010::requestBusVoltageCurrent()
{
  can.sendStd( node_id, (u8)Gim6010_Command::GET_BUS_VOLTAGE_CURRENT, nullptr, 0, true );
  //HAL_Delay( 10 );
}

void Gim6010::requestIq()
{
  can.sendStd( node_id, (u8)Gim6010_Command::GET_IQ, nullptr, 0, true );
  //HAL_Delay( 10 );
}

// ------------------------------------------------------------------------------
bool Gim6010::setModeVelocity()
{
  logg( "Gim6010::setModeVelocity()  node_id %d  mode %d", node_id, mode );

  mode = Gim6010_ControlMode::VELOCITY_CONTROL;

  HAL_StatusTypeDef res = can.sendTwoU32( node_id, (u8)Gim6010_Command::SET_CONTROLLER_MODE, (u32)Gim6010_ControlMode::VELOCITY_CONTROL, (u32)Gim6010_InputMode::PASSTHROUGH );
  HAL_Delay( 5 );
  return HAL_OK == res;
}

bool Gim6010::setModePosition()
{
  logg( "Gim6010::setModePosition()  node_id %d  mode %d", node_id, mode );

  //if ( isModePosition() )
  //  return;

  mode = Gim6010_ControlMode::POSITION_CONTROL;

  HAL_StatusTypeDef res = can.sendTwoU32( node_id, (u8)Gim6010_Command::SET_CONTROLLER_MODE, (u32)Gim6010_ControlMode::POSITION_CONTROL, (u32)Gim6010_InputMode::PASSTHROUGH ); // POS_FILTER
  HAL_Delay( 5 );
  return HAL_OK == res;
}

// ------------------------------------------------------------------------------
bool Gim6010::setStateIdle() // motor disable
{
  logg( "Gim6010::setStateIdle()  node_id %d", node_id );
  can.sendU32( node_id, (u16)Gim6010_Command::SET_AXIS_STATE, (u32)Gim6010_AxisState::IDLE );
  return waitForState( Gim6010_AxisState::IDLE );
}

bool Gim6010::setStateClosedLoop() // motor enable
{
  logg( "Gim6010::setStateClosedLoop()  node_id %d", node_id );
  can.sendU32( node_id, (u16)Gim6010_Command::SET_AXIS_STATE, (u32)Gim6010_AxisState::CLOSED_LOOP_CONTROL );
  return waitForState( Gim6010_AxisState::CLOSED_LOOP_CONTROL );
}

bool Gim6010::calibrateMotor()
{
  logg( "Gim6010::calibrateMotor()  node_id %d", node_id );
  can.sendU32( node_id, (u16)Gim6010_Command::SET_AXIS_STATE, (u32)Gim6010_AxisState::MOTOR_CALIBRATION );
  if ( !waitForState( Gim6010_AxisState::MOTOR_CALIBRATION, 500 ) ) return false;
  return waitForState( Gim6010_AxisState::IDLE );
}

bool Gim6010::calibrateEncoder()
{
  logg( "Gim6010::calibrateEncoder()  node_id %d", node_id );
  can.sendU32( node_id, (u16)Gim6010_Command::SET_AXIS_STATE, (u32)Gim6010_AxisState::ENCODER_OFFSET_CALIBRATION );
  if ( !waitForState( Gim6010_AxisState::ENCODER_OFFSET_CALIBRATION, 500 ) ) return false;
  return waitForState( Gim6010_AxisState::IDLE );
}

bool Gim6010::calibrateEncoderIndex()
{
  logg( "Gim6010::calibrateEncoderIndex()  node_id %d", node_id );
  can.sendU32( node_id, (u16)Gim6010_Command::SET_AXIS_STATE, (u32)Gim6010_AxisState::ENCODER_INDEX_SEARCH );
  if ( !waitForState( Gim6010_AxisState::ENCODER_INDEX_SEARCH, 500 ) ) return false;
  return waitForState( Gim6010_AxisState::IDLE );
}


// ------------------------------------------------------------------------------
bool Gim6010::isInClosedLoop()
{
  u8 motor_id = motorId();

  takeOneMotorSnapshot( motor_id );
  MotorState const & m = motors_snapshot[motor_id];

  if ( m.heartbeat.last_t == 0 )
    return false;

  // заодно проверяем свежесть heartbeat — иначе состояние устарело/мотор offline
  u32 age = HAL_GetTick() - m.heartbeat.last_t;
  if ( age > 300 )  // мс; heartbeat обычно ~10 Гц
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
    logErr( "node_id %d OFFLINE (m.heartbeat.last_t == 0)", node_id );
    return false;
  }

  u32  age    = HAL_GetTick() - m.heartbeat.last_t;
  bool online = age < timeout_ms;
  bool fault  = m.heartbeat.axis_error != 0;

  if ( !online )
  {
    logErr( "node_id %d OFFLINE (age %lu ms)", node_id, age );
    return false;
  }

  if ( fault )
  {
    logErr( "node_id %d FAULT, err 0x%08lX", node_id, m.heartbeat.axis_error );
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

  // та же беззнаковая (wrap-safe) разность, что и в таймаутах.
  // На старте last_t == 0 => age большой => false, пока не придёт первый heartbeat — это правильно.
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

// ------------------------------------------------------------------------------
float Gim6010::curPosTurns() const
{
  u8 motor_id = motorId();
  takeOneMotorSnapshot( motor_id );
  return motors_snapshot[motor_id].encoder.pos;
}

float Gim6010::curPosDeg() const
{
  const u8 motor_id = motorId();
  takeOneMotorSnapshot( motor_id );

  return motorTurnsToJointAngleDeg( motors_snapshot[motor_id].encoder.pos );
}

float Gim6010::curPosRad() const
{
  return DEG2RAD( curPosDeg() );
}

float Gim6010::curVelocityDegPerSec() const
{
  const u8 motor_id = motorId();
  takeOneMotorSnapshot( motor_id );

  return motorTurnsPerSecToJointVelocityDeg( motors_snapshot[motor_id].encoder.vel );
}

float Gim6010::curVelocityRadPerSec() const
{
  return DEG2RAD( curVelocityDegPerSec() );
}

// ------------------------------------------------------------------------------
bool Gim6010::setAngleRad( float angle_rad, float velocity_ff_rad_s, float output_torque_ff_nm )
{
  return setAngleDeg( RAD2DEG(angle_rad), RAD2DEG(velocity_ff_rad_s), output_torque_ff_nm );
}

bool Gim6010::setAngleDeg( float angle_deg, float velocity_ff_deg_s, float output_torque_ff_nm )
{
  //logg( "Gim6010::setAngleDeg( %0.3f )   node_id %d", angle_deg, node_id );

  if ( !isModePosition() )
  {
    logErr( "Not in POSITION_CONTROL!  mode %d", mode );
    return false;
  }
/*
  if ( has_angle_limits )
  {
    const float requested_angle_deg = angle_deg;
    toRange( angle_deg, min_angle_deg, max_angle_deg );

    if ( fabsf(requested_angle_deg - angle_deg) > 0.001f )
    {
      logErr(
        "setAngleDeg: node_id %d target %0.2f clamped to %0.2f deg",
        node_id,
        requested_angle_deg,
        angle_deg
      );
    }
  }
*/

  toRange( velocity_ff_deg_s  , -max_velocity_deg_s  , max_velocity_deg_s   );
  toRange( output_torque_ff_nm, -max_output_torque_Nm, max_output_torque_Nm );

  const float target_motor_turns        = jointAngleDegToMotorTurns         ( angle_deg );
  const float velocity_ff_motor_turns_s = jointVelocityDegToMotorTurnsPerSec( velocity_ff_deg_s );
  const float torque_ff_motor_nm        = outputTorqueToMotorTorque         ( output_torque_ff_nm );

  //target_pos_turns = target_turns;
  target_angle_deg = angle_deg;
  has_target       = true;

  u8 b[8];

  MyCan::packLE_f32( &b[0], target_motor_turns );

  i16 vel_ff_int    = packFloat_to_Milli_I16( velocity_ff_motor_turns_s );
  i16 torque_ff_int = packFloat_to_Milli_I16( torque_ff_motor_nm );

  MyCan::packLE_i16( &b[4],    vel_ff_int );
  MyCan::packLE_i16( &b[6], torque_ff_int );

  return HAL_OK == can.sendStd( node_id, (u8)Gim6010_Command::SET_INPUT_POS, b, 8 );
}

bool Gim6010::setVelocityRad( float velocity_rad_s, float output_torque_ff_nm )
{
  return setVelocityDeg( RAD2DEG(velocity_rad_s), output_torque_ff_nm );
}

bool Gim6010::setVelocityDeg( float velocity_deg_s, float output_torque_ff_nm )
{
  logg( "Gim6010::setVelocityDeg( %0.2f )  node_id %d", velocity_deg_s, node_id );

  if ( !isModeVelocity() )
  {
    logErr( "Not in VELOCITY_CONTROL!  mode %d", mode );
    return false;
  }

  toRange( velocity_deg_s, -max_velocity_deg_s, max_velocity_deg_s );

  const float motor_velocity_turns_s  = jointVelocityDegToMotorTurnsPerSec( velocity_deg_s );
  const float motor_torque_ff_nm      = outputTorqueToMotorTorque         ( output_torque_ff_nm );

  return HAL_OK == can.sendTwoFloats( node_id, (u8)Gim6010_Command::SET_INPUT_VEL, motor_velocity_turns_s, motor_torque_ff_nm );
}

bool Gim6010::setOutputTorque( float output_torque_nm )
{
  toRange( output_torque_nm, -max_output_torque_Nm, max_output_torque_Nm );
  const float motor_torque_nm = outputTorqueToMotorTorque( output_torque_nm );

  return HAL_OK == can.sendFloat( node_id, (u8)Gim6010_Command::SET_INPUT_TORQUE, motor_torque_nm );
}

bool Gim6010::stopVelocity()
{
  logg( "Gim6010::stopVelocity()  node_id %d", node_id );

  if ( !isModeVelocity() )
  {
    logErr( "Not in VELOCITY_CONTROL!  mode %d", mode );
    return false;
  }

  return setVelocityDeg( 0.0f, 0.0f );
}


void Gim6010::logMotorState()
{
  u8 motor_id = motorId();

  takeOneMotorSnapshot( motor_id );
  MotorState const & motor = motors_snapshot[motor_id];

  u32 err = motor.heartbeat.axis_error;
  Gim6010_AxisState state = (Gim6010_AxisState)motor.heartbeat.axis_state;
  float pos = motor.encoder.pos;
  float vel = motor.encoder.vel;

  logg( "motor_id %d (node_id %d)   err %lu  state %d   pos %0.4f   vel %0.4f", motor_id, node_id, err, state, pos, vel );
}


//!!#endif // USE_GIM6010
