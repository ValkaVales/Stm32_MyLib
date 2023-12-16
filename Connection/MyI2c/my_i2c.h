#pragma once

#include "main.h"
#include "Config/the_lib_config.hpp"
#include "Common/types.h"


#ifdef USE_I2C

class MyI2c
{
private:
  enum ErrType
  {
    ERR_OK      = 0,
    ERR_ERROR,
    ERR_BUSY,
    ERR_TIMEOUT
  };

private:
  I2C_HandleTypeDef * i2c_hal;

public:
  MyI2c( I2C_HandleTypeDef * i2c_hal );
  ~MyI2c();

  //inline I2C_HandleTypeDef * getI2cHal() { return i2c_hal; }
  void waitForDMAtransmit();

#ifdef USE_DISPLAY_I2C_DMA
  void flushDataBufferUsingDMA( u8 * data, u16 size ); // First byte of the buffer should be not used!
#endif

  // LCD commands
  void sendLcdCommand( u8 command );
  void sendDataArrayToLcd( u16 data_sz, u8 data[] );

  // Read commands
  bool readBytes( u8 device_address, u8 mem_address, u8 len, u8  * data );
  bool readWords( u8 device_address, u8 mem_address, u8 len, u16 * data );
  u8   readByte ( u8 device_address, u8 mem_address );
  u16  readWord ( u8 device_address, u8 mem_address );
  bool readTwoBytes( u8 device_address, u8 mem_address, u8 * data );

  // Write commands
  void writeBytes   ( u8 device_address, u8 mem_address, u8 len, u8 * data );
  void writeWords   ( u8 device_address, u8 mem_address, u8 len, u16 * data );
  void writeByte    ( u8 device_address, u8 mem_address, u8 data );
  void writeWord    ( u8 device_address, u8 mem_address, u16 data );
  void writeTwoBytes( u8 device_address, u8 mem_address, u8 * data );

  // Bit Read commands
  bool readBitFromByte ( u8 device_address, u8 mem_address, u8 bit_idx );
  bool readBitFromWord ( u8 device_address, u8 mem_address, u8 bit_idx );
  u8   readBitsFromByte( u8 device_address, u8 mem_address, i8 start_bit_idx, u8 len );
  u16  readBitsFromWord( u8 device_address, u8 mem_address, i8 start_bit_idx, u8 len );

  // Bit Change commands
  void writeBitToByte ( u8 device_address, u8 mem_address, u8 bit_idx, bool value );
  void writeBitToWord ( u8 device_address, u8 mem_address, u8 bit_idx, bool value );
  void writeBitsToByte( u8 device_address, u8 mem_address, i8 start_bit_idx, u8 len, u8 value );
  void writeBitsToWord( u8 device_address, u8 mem_address, i8 start_bit_idx, u8 len, u16 value );

private:
  void enableI2c_ifNotEnabled();

  ErrType myMemRead         ( u8 device_address, u8 mem_address, u8 * data, u16 len, u32 timeout );
  ErrType requestMemoryRead ( u8 device_address, u8 MemAddress, u32 timeout, u32 time_start );

  ErrType waitUntilBTF_flagIsSet      ();
  ErrType waitOnTXE_flagUntilTimeout  ( u32 timeout, u32 time_start );
  ErrType waitOnRXNE_FlagUntilTimeout ( u32 timeout, u32 time_start );

  ErrType waitOnFlagUntilTimeout              ( u32 Flag, FlagStatus Status, u32 timeout, u32 time_start);
  ErrType waitOnMasterAddressFlagUntilTimeout ( u32 Flag,                    u32 timeout, u32 time_start );

  ErrType isAcknowledgeFailed();

};

#endif // USE_I2C
