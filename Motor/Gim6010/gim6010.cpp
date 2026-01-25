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


// ------------------------------------------------------------------------------
void Gim6010::setModeVelocity()
{
  //pack_u32_le(&b[0], CONTROL_MODE_VELOCITY_CONTROL);
  //pack_u32_le(&b[4], INPUT_MODE_PASSTHROUGH);
  //can_send_std(can_id(NODE, CMD_SET_CTRL_MODE), b, 8);

  can.sendTwoU32( node_id, (u16)Gim6010_Command::SET_CTRL_MODE, (u32)Gim6010_ControlMode::VELOCITY_CONTROL, INPUT_MODE_PASSTHROUGH );
  HAL_Delay( 50 );
}

void Gim6010::setModePosition()
{

}

// ------------------------------------------------------------------------------
void Gim6010::setStateIdle()
{
  //pack_u32_le(&b[0], AXIS_STATE_IDLE);
  //can_send_std(can_id(NODE, CMD_SET_AXIS_STATE), b, 4);
  can.sendU32( node_id, (u16)Gim6010_Command::SET_AXIS_STATE, (u32)Gim6010_AxisState::IDLE );
}

void Gim6010::setStateClosedLoop()
{
  //pack_u32_le(&b[0], AXIS_STATE_CLOSED_LOOP_CONTROL);
  //can_send_std(can_id(NODE, CMD_SET_AXIS_STATE), b, 4);

  can.sendU32( node_id, (u16)Gim6010_Command::SET_AXIS_STATE, (u32)Gim6010_AxisState::CLOSED_LOOP_CONTROL );
  HAL_Delay( 200 );
}

// ------------------------------------------------------------------------------
void Gim6010::setVelocity( float vel, float torque_ff )
{
  can.sendTwoFloats( node_id, (u16)Gim6010_Command::SET_INPUT_VEL, vel, torque_ff );
/*
  u8 b[8];

  pack_f32_le(&b[0], vel);
  pack_f32_le(&b[4], torque_ff);

  can_send_std( calcID( node, CMD_SET_INPUT_VEL ), b, 8 );
*/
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

  if ( node_id == 1 && cmd_id == 0x09 )
  {
    float pos, vel;
    memcpy( &pos, &data[0], 4 );
    memcpy( &vel, &data[4], 4 );
    logg( "Encoder:  pos %.3f turns   vel %.4f turns/s", pos, vel );
  } else
  if ( node_id == 1 && cmd_id == 0x01 )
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

  //int len = strlen(buf);
  //HAL_UART_Transmit( &huart4, (const u8 *)buf, len, 1000 );
}


//!!#endif // USE_GIM6010
