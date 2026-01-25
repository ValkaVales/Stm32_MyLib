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
  HAL_StatusTypeDef sendStd( u16 id, u8 const * data, u8 len );

  HAL_StatusTypeDef sendTwoU32( u16 id, u16 command, u32 d1, u32 d2 );
  HAL_StatusTypeDef sendU32   ( u16 id, u16 command, u32 d );

  HAL_StatusTypeDef sendTwoFloats( u16 id, u16 command, float f1, float f2 );
  HAL_StatusTypeDef sendFloat    ( u16 id, u16 command, float f );

private:
  void packLE_u32( u8 *dst, u32 v );
  void packLE_f32( u8 *dst, float f );

  inline u16 calcID( u8 id, u8 cmd_id )
  {
    return (((u16)id) << 5) | (u16)(cmd_id & 0x1F);
  }

};

//#endif // USE_MY_CAN
