#pragma once

//#ifdef USE_MY_CAN
#include "Common/types.h"
#include "main.h"


class MyCan
{
private:
  FDCAN_HandleTypeDef & hfdcan;

public:
  MyCan( FDCAN_HandleTypeDef & hfdcan );
  ~MyCan();

  inline FDCAN_HandleTypeDef * getHandle() { return &hfdcan; }

  void start_acceptAll(); // Accept-all filter for Standard IDs into FIFO0
  HAL_StatusTypeDef sendStd( u8 node_id, u8 command, u8 const * data, u8 len, bool is_remote_frame = false );

  HAL_StatusTypeDef sendTwoU32( u8 node_id, u8 command, u32 d1, u32 d2 );
  HAL_StatusTypeDef sendU32   ( u8 node_id, u8 command, u32 d );

  HAL_StatusTypeDef sendTwoFloats( u8 node_id, u8 command, float f1, float f2 );
  HAL_StatusTypeDef sendFloat    ( u8 node_id, u8 command, float f );

  static void packLE_u32( u8 *dst, u32 v );
  static void packLE_u16( u8 *dst, u16 v );
  static void packLE_i16( u8 *dst, i16 v );
  static void packLE_f32( u8 *dst, float f );

private:
  static inline u16 calcID( u8 id, u8 cmd_id )
  {
    return (((u16)id) << 5) | (u16)(cmd_id & 0x1F);
  }
};

//#endif // USE_MY_CAN
