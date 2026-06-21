#include "gim6010.h"
#include "Dbg/dbg.h"
#include "gim6010_consts.h"
#include <Common/common.h>
#include <MyMath/Common/base.h>
#include <memory.h> // for memcpy


//!!#ifdef USE_GIM6010

#include <MotorState/motor_state.h>

Gim6010::Gim6010( MyCan & can, u8 node_id, float max_velocity, float max_torque, float gear_ratio, float angle_addon, bool is_inverted )
  : can         ( can )
  , node_id     ( node_id )

  , max_velocity( max_velocity )
  , max_torque  ( max_torque )

  , gear_ratio  ( gear_ratio )
  , angle_addon ( angle_addon )

  , is_inverted ( is_inverted )
  , mode        ( Gim6010_ControlMode::POSITION_CONTROL )
{
  MyAssert( gear_ratio >= 1 && gear_ratio <= 50 );
}

Gim6010::~Gim6010()
{
}

void Gim6010::reset()
{
  logg( "Gim6010::reset()  node_id %d", node_id );
  can.sendStd( node_id, (u8)Gim6010_Command::CLEAR_ERRORS, NULL, 0 );
  HAL_Delay( 10 );

  setStateIdle();
  //stopSpeed();
  //setAngle( 0.0f );
}

void Gim6010::setLimits( float velocity_limit_turns_s, float current_limit_A )
{
  can.sendTwoFloats( node_id, (u8)Gim6010_Command::SET_LIMITS, velocity_limit_turns_s, current_limit_A );
  HAL_Delay( 5 );
}

bool Gim6010::waitForState( Gim6010_AxisState const & needed_state, u32 timeout )
{
  logg( "-----------------------------------------" );
  logg( "Gim6010::waitForState( %d )  node_id %d", (u8)needed_state, node_id );

  u8 motor_id = motorId();
  MotorState const & motor = motors_snapshot[motor_id];

  u32 t0 = HAL_GetTick();
  while ( (HAL_GetTick() - t0) < timeout )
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

bool Gim6010::waitForTargetAngle( float pos_tolerance_deg, float velocity_tolerance, u32 timeout )
{
  //logg( "-----------------------------------------" );
  //logg( "Gim6010::waitForTargetAngle( pos_tolerance_deg %0.3f, velocity_tolerance %0.3f )  node_id %d  has_target %s  target_pos_turns %0.3f", pos_tolerance_deg, velocity_tolerance, node_id, B2STR(has_target), target_pos_turns );

  if ( !has_target )
    return false;

  float target_turns  = target_pos_turns;
  float pos_tolerance_turns = pos_tolerance_deg * (gear_ratio / 360.0f);

  u8 motor_id = motorId();
  MotorState const & motor = motors_snapshot[motor_id];

  u32 t0 = HAL_GetTick();
  float pos = 0.0f;
  float vel = 0.0f;

  while ( (HAL_GetTick() - t0) < timeout )
  {
    HAL_Delay( 1 );
    u32 t = HAL_GetTick();

    takeOneMotorSnapshot( motor_id );

    if ( t - motor.encoder.last_t > 200 ) // no new data from encoder
      continue;

    pos = motor.encoder.pos;
    vel = motor.encoder.vel;

    //logg( "  pos %0.3f  vel %0.3f", pos, vel );

    if ( fabsf( pos - target_turns ) <= pos_tolerance_turns &&
         fabsf( vel ) <= velocity_tolerance )
    {
      //u32 dt = t - t0;
      //logg( "needed pos achieved! returning true   total time: %ds %dms", dt/1000, dt%1000 );
      return true;
    }
  }

  logg( "Gim6010::waitForTargetAngle( pos_tolerance_deg %0.3f, velocity_tolerance %0.3f )  node_id %d  has_target %s  target_turns %0.3f  pos %0.3f  vel %0.3f", pos_tolerance_deg, velocity_tolerance, node_id, B2STR(has_target), target_turns, pos, vel );
  logg( "  Timeout, returning false" );
  return false;
}

void Gim6010::waitForDuration( u32 duration )
{
  logg( "-----------------------------------------" );
  logg( "Gim6010::waitForDuration( %d )   node_id %d", duration, node_id );

  u32 t0 = HAL_GetTick();

  while ( (HAL_GetTick() - t0) < duration )
    HAL_Delay( 10 );
}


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
void Gim6010::setModeVelocity()
{
  logg( "Gim6010::setModeVelocity()  node_id %d  mode %d", node_id, mode );

  mode = Gim6010_ControlMode::VELOCITY_CONTROL;

  can.sendTwoU32( node_id, (u8)Gim6010_Command::SET_CONTROLLER_MODE, (u32)Gim6010_ControlMode::VELOCITY_CONTROL, (u32)Gim6010_InputMode::PASSTHROUGH );
  HAL_Delay( 10 );
}

void Gim6010::setModePosition()
{
  logg( "Gim6010::setModePosition()  node_id %d  mode %d", node_id, mode );

  //if ( isModePosition() )
  //  return;

  mode = Gim6010_ControlMode::POSITION_CONTROL;

  can.sendTwoU32( node_id, (u8)Gim6010_Command::SET_CONTROLLER_MODE, (u32)Gim6010_ControlMode::POSITION_CONTROL, (u32)Gim6010_InputMode::PASSTHROUGH ); // POS_FILTER
  HAL_Delay( 10 );
}

// ------------------------------------------------------------------------------
void Gim6010::setStateIdle() // motor disable
{
  logg( "Gim6010::setStateIdle()  node_id %d", node_id );
  can.sendU32( node_id, (u16)Gim6010_Command::SET_AXIS_STATE, (u32)Gim6010_AxisState::IDLE );
  waitForState( Gim6010_AxisState::IDLE );
}

void Gim6010::setStateClosedLoop() // motor enable
{
  logg( "Gim6010::setStateClosedLoop()  node_id %d", node_id );
  can.sendU32( node_id, (u16)Gim6010_Command::SET_AXIS_STATE, (u32)Gim6010_AxisState::CLOSED_LOOP_CONTROL );
  waitForState( Gim6010_AxisState::CLOSED_LOOP_CONTROL );
}

void Gim6010::calibrateMotor()
{
  logg( "Gim6010::calibrateMotor()  node_id %d", node_id );
  can.sendU32( node_id, (u16)Gim6010_Command::SET_AXIS_STATE, (u32)Gim6010_AxisState::MOTOR_CALIBRATION );
  waitForState( Gim6010_AxisState::MOTOR_CALIBRATION, 500 );
  waitForState( Gim6010_AxisState::IDLE );
}

void Gim6010::calibrateEncoder()
{
  logg( "Gim6010::calibrateEncoder()  node_id %d", node_id );
  can.sendU32( node_id, (u16)Gim6010_Command::SET_AXIS_STATE, (u32)Gim6010_AxisState::ENCODER_OFFSET_CALIBRATION );
  waitForState( Gim6010_AxisState::ENCODER_OFFSET_CALIBRATION, 500 );
  waitForState( Gim6010_AxisState::IDLE );
}

void Gim6010::calibrateEncoderIndex()
{
  logg( "Gim6010::calibrateEncoderIndex()  node_id %d", node_id );
  can.sendU32( node_id, (u16)Gim6010_Command::SET_AXIS_STATE, (u32)Gim6010_AxisState::ENCODER_INDEX_SEARCH );
  waitForState( Gim6010_AxisState::ENCODER_INDEX_SEARCH, 500 );
  //HAL_Delay( 6000 );
  waitForState( Gim6010_AxisState::IDLE );
}


// ------------------------------------------------------------------------------
bool Gim6010::isInClosedLoop()
{
  u8 motor_id = motorId();

  takeOneMotorSnapshot( motor_id );
  MotorState const & m = motors_snapshot[motor_id];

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

float Gim6010::angleDegToMotorTurns( float angle_deg ) const
{
  if ( is_inverted )
    angle_deg = -angle_deg;

  angle_deg += angle_addon;
  return angle_deg * (gear_ratio / 360.0f);
}

// ------------------------------------------------------------------------------
void Gim6010::setAngleRad( float angle_rad, float velocity_ff, float torque_ff )
{
  setAngleDeg( RAD2DEG(angle_rad), velocity_ff, torque_ff );
}

void Gim6010::setAngleDeg( float angle_deg, float velocity_ff, float torque_ff )
{
  logg( "Gim6010::setAngleDeg( %0.3f )   node_id %d", angle_deg, node_id );

  if ( !isModePosition() )
  {
    logErr( "Not in POSITION_CONTROL!  mode %d", mode );
    return;
  }

  float target_turns = angleDegToMotorTurns( angle_deg );

  target_pos_turns = target_turns;
  has_target       = true;

  uint8_t b[8];

  MyCan::packLE_f32( &b[0], target_turns );

  i16 vel_ff_int    = (i16)(velocity_ff * 1000);
  i16 torque_ff_int = (i16)(torque_ff   * 1000);

  MyCan::packLE_i16( &b[4],    vel_ff_int );
  MyCan::packLE_i16( &b[6], torque_ff_int );

  can.sendStd( node_id, (u8)Gim6010_Command::SET_INPUT_POS, b, 8 );
}

void Gim6010::setVelocity( float vel, float torque_ff )
{
  logg( "Gim6010::setVelocity( %0.2f )  node_id %d", vel, node_id );

  if ( !isModeVelocity() )
  {
    logErr( "Not in VELOCITY_CONTROL!  mode %d", mode );
    return;
  }

  can.sendTwoFloats( node_id, (u8)Gim6010_Command::SET_INPUT_VEL, vel, torque_ff );
  //can.sendFloat( node_id, (u8)Gim6010_Command::SET_INPUT_VEL, vel );
}

void Gim6010::setTorque( float torque_nm )
{
  can.sendFloat( node_id, (u8)Gim6010_Command::SET_INPUT_TORQUE, torque_nm );
}

void Gim6010::stopSpeed()
{
  logg( "Gim6010::stopSpeed()  node_id %d", node_id );

  if ( !isModeVelocity() )
  {
    logErr( "Not in VELOCITY_CONTROL!  mode %d", mode );
    return;
  }

  setVelocity( 0.0f, 0.0f );
}


void Gim6010::logMotorState()
{
  u8 motor_id = motorId();

  MotorState const & motor = motors_snapshot[motor_id];

  takeOneMotorSnapshot( motor_id );
  u32 err = motor.heartbeat.axis_error;
  Gim6010_AxisState state = (Gim6010_AxisState)motor.heartbeat.axis_state;
  float pos = motor.encoder.pos;
  float vel = motor.encoder.vel;

  logg( "motor_id %d (node_id %d)   err %lu  state %d   pos %0.4f   vel %0.4f", motor_id, node_id, err, state, pos, vel );
}

/*
bool Gim6010::readAxisState_fromHeartBeat( Gim6010_AxisState & axis_state )
{
  //logg( "----- Gim6010::readAxisState_fromHeartBeat()" );

  while ( HAL_FDCAN_GetRxFifoFillLevel( can.getHandle(), FDCAN_RX_FIFO0 ) > 0 )
  {
    if ( readOneFrame_checkAxisState( axis_state ) )
      return true;
  }

  return false;
}

bool Gim6010::readPos( float & pos )
{
  //logg( "----- Gim6010::readAxisState_fromHeartBeat()" );

  while ( HAL_FDCAN_GetRxFifoFillLevel( can.getHandle(), FDCAN_RX_FIFO0 ) > 0 )
  {
    float vel;
    if ( readOneFramePos( pos, vel ) )
      return true;
  }

  return false;
}

bool Gim6010::readOneFrame_checkAxisState( Gim6010_AxisState & axis_state )
{
  FDCAN_RxHeaderTypeDef rxh;
  u8 data[8] = {0};

  HAL_StatusTypeDef res = HAL_FDCAN_GetRxMessage( can.getHandle(), FDCAN_RX_FIFO0, &rxh, data );
  if ( res != HAL_OK )
  {
    logErr( "HAL_FDCAN_GetRxMessage() returned %d", res );
    return false;
  }

  u8 cmd_id  = (u8)(rxh.Identifier & 0x1F);
  u8 node_id = (u8)(rxh.Identifier >> 5);

  logg( " cmd_id %u   node_id %u", cmd_id, node_id );

  if ( node_id != this->node_id )
    return false;

  if ( cmd_id != (u8)Gim6010_Command::HEARTBEAT )
  {
    logErr( "bad cmd_id   %d", cmd_id );
    return false;
  }

  u32 axis_err = (u32)data[0] | ((u32)data[1]<<8) | ((u32)data[2]<<16) | ((u32)data[3]<<24);
  u8  state = data[4];
  //logg( "HB:  state %u   axis_err 0x%08lX", state, axis_err );

  axis_state = (Gim6010_AxisState)state;

  if ( axis_err )
  {
    logErr( "HB: axis_err 0x%08lX state %u", axis_err, state );
    return false;
  }

  return true;
}

bool Gim6010::readOneFramePos( float & pos, float & vel )
{
  FDCAN_RxHeaderTypeDef rxh;
  u8 data[8] = {0};

  HAL_StatusTypeDef res = HAL_FDCAN_GetRxMessage( can.getHandle(), FDCAN_RX_FIFO0, &rxh, data );
  if ( res != HAL_OK )
  {
    logErr( "HAL_FDCAN_GetRxMessage() returned %d", res );
    return false;
  }

  u8 cmd_id  = (u8)(rxh.Identifier & 0x1F);
  u8 node_id = (u8)(rxh.Identifier >> 5);

  //logg( " cmd_id %u   node_id %u", cmd_id, node_id );

  if ( node_id != this->node_id )
    return false;

  if ( cmd_id != (u8)Gim6010_Command::GET_ENCODER_ESTIMATES )
  {
    //logErr( "bad cmd_id   %d", cmd_id );
    return false;
  }

  memcpy( &pos, &data[0], 4 );
  memcpy( &vel, &data[4], 4 );
  logg( "========= Encoder:  pos %.3f turns   vel %.4f turns/s", pos, vel );

  return true;
}


void Gim6010::readOneFrame_andLog()
{
  FDCAN_RxHeaderTypeDef rxh;
  u8 data[8] = {0};

  HAL_StatusTypeDef res = HAL_FDCAN_GetRxMessage( can.getHandle(), FDCAN_RX_FIFO0, &rxh, data );
  if ( res != HAL_OK )
  {
    logErr( "HAL_FDCAN_GetRxMessage() returned %d", res );
    return;
  }

  u8 cmd_id  = (u8)(rxh.Identifier & 0x1F);
  u8 node_id = (u8)(rxh.Identifier >> 5);

  if ( node_id != this->node_id ) // TODO!!
    return;

  if ( cmd_id == (u8)Gim6010_Command::GET_ENCODER_ESTIMATES )
  {
    float pos, vel;
    memcpy( &pos, &data[0], 4 );
    memcpy( &vel, &data[4], 4 );
    logg( "Encoder:  pos %.3f turns   vel %.4f turns/s", pos, vel );
  } else
  if ( cmd_id == (u8)Gim6010_Command::HEARTBEAT )
  {
    //u32 axis_err = (u32)data[0] | ((u32)data[1]<<8) | ((u32)data[2]<<16) | ((u32)data[3]<<24);
    //u8  axis_state = data[4];
    //!!logg( "HB:  state %u   axis_err 0x%08lX", axis_state, axis_err );
  } else
  if ( cmd_id == (u8)Gim6010_Command::GET_BUS_VOLTAGE_CURRENT )
  {
    float vbus, ibus;
    memcpy( &vbus, &data[0], 4 );
    memcpy( &ibus, &data[4], 4 );
    logg( "Bus: V=%.2fV I=%.2fA", vbus, ibus );
  } else
  {
    logg( "RX ID=0x%03lX (node_id %d, cmd_id %d)  DATA=%02X %02X %02X %02X %02X %02X %02X %02X",
           rxh.Identifier,
           node_id,
           cmd_id,
           data[0],data[1],data[2],data[3],data[4],data[5],data[6],data[7]);
  }
}


void Gim6010::readAllData()
{
#if 0
  while ( true )
  {
    int cnt = HAL_FDCAN_GetRxFifoFillLevel( can.getHandle(), FDCAN_RX_FIFO0 );
    if ( cnt <= 0 )
      break;
    logg( "cnt %d", cnt );
    readOneFrame_andLog();
  }
#else
  while ( HAL_FDCAN_GetRxFifoFillLevel( can.getHandle(), FDCAN_RX_FIFO0 ) > 0 )
    readOneFrame_andLog();
#endif
}
*/

//!!#endif // USE_GIM6010
