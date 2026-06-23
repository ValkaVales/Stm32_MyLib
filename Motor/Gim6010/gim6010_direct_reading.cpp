#include "gim6010.h"
#include <Dbg/dbg.h>
#include <Common/common.h>
#include <MyMath/Common/base.h>


//!!#ifdef USE_GIM6010

/*
void Gim6010::requestEncoderEstimates()
{
  can.sendStd( node_id, (u8)Gim6010_Command::GET_ENCODER_ESTIMATES, nullptr, 0, true );
  //HAL_Delay( 10 );
}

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
