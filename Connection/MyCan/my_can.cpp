#include "my_can.h"
#include <string.h>  // for memcpy (TODO)

//#ifdef USE_MY_CAN

MyCan::MyCan( FDCAN_HandleTypeDef & hfdcan )
  : hfdcan ( hfdcan )
{
}

MyCan::~MyCan()
{
}


void MyCan::start_acceptAll() // Accept-all filter for Standard IDs into FIFO0
{
  FDCAN_FilterTypeDef f = {0};
  f.IdType       = FDCAN_STANDARD_ID;
  f.FilterIndex  = 0;
  f.FilterType   = FDCAN_FILTER_MASK;
  f.FilterConfig = FDCAN_FILTER_TO_RXFIFO0;
  f.FilterID1    = 0x000;   // ID
  f.FilterID2    = 0x000;   // MASK 0 => accept all
  HAL_FDCAN_ConfigFilter( &hfdcan, &f );

  // Start FDCAN
  HAL_FDCAN_Start(&hfdcan);
}

#if 0
HAL_StatusTypeDef MyCan::sendStd( u8 node_id, u8 command, const u8* data, u8 len, bool is_remote_frame )
{
  u16 id = calcID(node_id, command);

  u8 b[8] = {0};

  if ( data && len )
    memcpy( b, data, (len > 8) ? 8 : len );

  FDCAN_TxHeaderTypeDef txh = {0};

  txh.Identifier          = id;
  txh.IdType              = FDCAN_STANDARD_ID;
  txh.TxFrameType         = is_remote_frame ? FDCAN_REMOTE_FRAME : FDCAN_DATA_FRAME;
  txh.FDFormat            = FDCAN_CLASSIC_CAN;
  txh.BitRateSwitch       = FDCAN_BRS_OFF;
  txh.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
  txh.TxEventFifoControl  = FDCAN_NO_TX_EVENTS;
  txh.DataLength          = FDCAN_DLC_BYTES_8;

  return HAL_FDCAN_AddMessageToTxFifoQ( &hfdcan, &txh, b );
}
#else
HAL_StatusTypeDef MyCan::sendStd( u8 node_id, u8 command, u8 const * data, u8 len, bool is_remote_frame )
{
  u16 id = calcID( node_id, command );

  FDCAN_TxHeaderTypeDef txh = {0};

  txh.Identifier          = id;
  txh.IdType              = FDCAN_STANDARD_ID;
  txh.TxFrameType         = is_remote_frame ? FDCAN_REMOTE_FRAME : FDCAN_DATA_FRAME;
  txh.FDFormat            = FDCAN_CLASSIC_CAN;
  txh.BitRateSwitch       = FDCAN_BRS_OFF;
  txh.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
  txh.TxEventFifoControl  = FDCAN_NO_TX_EVENTS;

  txh.DataLength = (len == 8) ? FDCAN_DLC_BYTES_8 :
                   (len == 4) ? FDCAN_DLC_BYTES_4 :
                                FDCAN_DLC_BYTES_0;

  return HAL_FDCAN_AddMessageToTxFifoQ( &hfdcan, &txh, (u8*)data );
}
#endif

HAL_StatusTypeDef MyCan::sendTwoU32( u8 node_id, u8 command, u32 d1, u32 d2 )
{
  uint8_t b[8];

  packLE_u32( &b[0], d1 );
  packLE_u32( &b[4], d2 );

  return sendStd( node_id, command, b, 8 );
}

HAL_StatusTypeDef MyCan::sendU32( u8 node_id, u8 command, u32 d )
{
  uint8_t b[4];
  packLE_u32( &b[0], d );

  return sendStd( node_id, command, b, 4 );
}

HAL_StatusTypeDef MyCan::sendTwoFloats( u8 node_id, u8 command, float f1, float f2 )
{
  uint8_t b[8];

  packLE_f32( &b[0], f1 );
  packLE_f32( &b[4], f2 );

  return sendStd( node_id, command, b, 8 );
}

HAL_StatusTypeDef MyCan::sendFloat( u8 node_id, u8 command, float f )
{
  uint8_t b[4];
  packLE_f32( &b[0], f );

  return sendStd( node_id, command, b, 4 );
}

// -----------------------------------------------------------------------------------------------
void MyCan::packLE_u32( u8 *dst, u32 v )
{
  dst[0] = (u8) v;
  dst[1] = (u8)(v>> 8);
  dst[2] = (u8)(v>>16);
  dst[3] = (u8)(v>>24);
}

void MyCan::packLE_u16( u8 *dst, u16 v )
{
  dst[0] = (u8) v;
  dst[1] = (u8)(v>>8);
}

void MyCan::packLE_i16( u8 *dst, i16 v )
{
  dst[0] = (u8) v;
  dst[1] = (u8)(v>>8);
}

void MyCan::packLE_f32( u8 *dst, float f )
{
  memcpy( dst, &f, 4 );
}

//#endif // USE_MY_CAN
