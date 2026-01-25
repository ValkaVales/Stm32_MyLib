#include "gim6010.h"
#include "Dbg/dbg.h"
#include "gim6010_enums.h"
#include "gim6010_consts.h"
#include <string.h>  // for memcpy (TODO)


//!!#ifdef USE_GIM6010

Gim6010::Gim6010( MyCan & can, u8 node_id )
  : can     ( can )
  , node_id ( node_id )
{
}

Gim6010::~Gim6010()
{
}

void Gim6010::init()
{
  can.start_acceptAll();
}

void Gim6010::reset()
{
  can.sendStd( node_id, (u8)Gim6010_Command::CLEAR_ERRORS, NULL, 0 ); // TODO: check
}

// ------------------------------------------------------------------------------
void Gim6010::setModeVelocity()
{
  can.sendTwoU32( node_id, (u8)Gim6010_Command::SET_CONTROLLER_MODE, (u32)Gim6010_ControlMode::VELOCITY_CONTROL, (u32)Gim6010_InputMode::PASSTHROUGH );
  HAL_Delay( 10 );
}

void Gim6010::setModePosition()
{
  can.sendTwoU32( node_id, (u8)Gim6010_Command::SET_CONTROLLER_MODE, (u32)Gim6010_ControlMode::POSITION_CONTROL, (u32)Gim6010_InputMode::POS_FILTER );
  HAL_Delay( 10 );
}

// ------------------------------------------------------------------------------
void Gim6010::setStateIdle() // motor disable
{
  can.sendU32( node_id, (u16)Gim6010_Command::SET_AXIS_STATE, (u32)Gim6010_AxisState::IDLE );
}

void Gim6010::setStateClosedLoop() // motor enable
{
  can.sendU32( node_id, (u16)Gim6010_Command::SET_AXIS_STATE, (u32)Gim6010_AxisState::CLOSED_LOOP_CONTROL );
  HAL_Delay( 10 );
}

// ------------------------------------------------------------------------------
void Gim6010::setAngle( float angle, float velocity_ff, float torque_ff )
{
  uint8_t b[8];

  MyCan::packLE_f32( &b[0], angle );

  i16 vel_ff_int    = (i16)(velocity_ff * 1000);
  i16 torque_ff_int = (i16)(torque_ff   * 1000);

  MyCan::packLE_i16( &b[4],    vel_ff_int );
  MyCan::packLE_i16( &b[6], torque_ff_int );

  can.sendStd( node_id, (u8)Gim6010_Command::SET_INPUT_POS, b, 8 );
}

void Gim6010::setVelocity( float vel, float torque_ff )
{
  can.sendTwoFloats( node_id, (u8)Gim6010_Command::SET_INPUT_VEL, vel, torque_ff );
}

void Gim6010::setTorque( float torque_nm )
{
  can.sendFloat( node_id, (u8)Gim6010_Command::SET_INPUT_TORQUE, torque_nm );
}

void Gim6010::stop()
{
  const u8 TRY_COUNT = 3;
  for ( u8 i = 0; i < TRY_COUNT; i++ )
  {
    setVelocity( 0.0f, 0.0f );
    HAL_Delay( 20 );
  }
}

void Gim6010::readOneData()
{
  if ( HAL_FDCAN_GetRxFifoFillLevel( can.getHandle(), FDCAN_RX_FIFO0 ) == 0 )
    return;

  FDCAN_RxHeaderTypeDef rxh;
  u8 data[8] = {0};

  if ( HAL_FDCAN_GetRxMessage( can.getHandle(), FDCAN_RX_FIFO0, &rxh, data ) != HAL_OK )
    return;

  u8 cmd_id  = (u8)(rxh.Identifier & 0x1F);
  u8 node_id = (u8)(rxh.Identifier >> 5);

  if ( node_id == this->node_id && cmd_id == (u8)Gim6010_Command::GET_ENCODER_ESTIMATES )
  {
    float pos, vel;
    memcpy( &pos, &data[0], 4 );
    memcpy( &vel, &data[4], 4 );
    logg( "Encoder:  pos %.3f turns   vel %.4f turns/s", pos, vel );
  } else
  if ( node_id == this->node_id && cmd_id == (u8)Gim6010_Command::HEARTBEAT )
  {
    u32 axis_err = (u32)data[0] | ((u32)data[1]<<8) | ((u32)data[2]<<16) | ((u32)data[3]<<24);
    u8  axis_state = data[4];
    logg( "HB:  state %u   axis_err 0x%08lX", axis_state, axis_err );
  } else
  {
    logg( "RX ID=0x%03lX  DATA=%02X %02X %02X %02X %02X %02X %02X %02X",
           rxh.Identifier,
           data[0],data[1],data[2],data[3],data[4],data[5],data[6],data[7]);
  }
}


//!!#endif // USE_GIM6010
