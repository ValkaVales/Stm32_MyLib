#pragma once

#include "main.h"
#include "Config/the_lib_config.hpp"
#include <zygo/core/types.h>
#include <vector>

using namespace zygo;
using namespace std;


#ifdef USE_I2C

class MyI2c
{
private:
  I2C_HandleTypeDef * i2c_hal;
  u8 device_address;
  ErrType last_error;

public:
  MyI2c( I2C_HandleTypeDef * i2c_hal, u8 device_address );
  ~MyI2c();

  void scanAllAdresses( vector<u8> & addresses );

  inline ErrType lastError() const { return last_error; }

  //inline I2C_HandleTypeDef * getI2cHal() { return i2c_hal; }
  void waitForDMAtransmit();

#ifdef USE_DISPLAY_I2C_DMA
  void flushDataBufferUsingDMA( u8 * data, u16 size ); // First byte of the buffer should be not used!
#endif

  // Read commands
  bool readBytes      ( u8 mem_address, u8  * data, u8 len );
  bool readWords      ( u8 mem_address, u16 * data, u8 len );
  bool readByte       ( u8 mem_address, u8  & data );
  bool readWord       ( u8 mem_address, u16 & data );
  bool readTwoBytes   ( u8 mem_address, u8  * data );
  u8   readByteSimple ( u8 mem_address );
  u16  readWordSimple ( u8 mem_address );

  inline bool readI8  ( u8 mem_address, i8  & data ) { return readByte( mem_address, (u8&) data ); }
  inline bool readI16 ( u8 mem_address, i16 & data ) { return readWord( mem_address, (u16&)data ); }

  // Write commands
  bool writeBytes   ( u8 mem_address, u8  * data, u8 len );
  bool writeWords   ( u8 mem_address, u16 * data, u8 len );
  bool writeByte    ( u8 mem_address, u8   data );
  bool writeWord    ( u8 mem_address, u16  data );
  bool writeTwoBytes( u8 mem_address, u8 * data );
  bool writeU32     ( u8 mem_address, u32  data );

  // Bit Read commands
  bool readBitFromByte ( u8 mem_address, u8 bit_idx );
  bool readBitFromWord ( u8 mem_address, u8 bit_idx );
  u8   readBitsFromByte( u8 mem_address, i8 start_bit_idx, u8 len );
  u16  readBitsFromWord( u8 mem_address, i8 start_bit_idx, u8 len );

  // Bit Change commands
  bool writeBitToByte ( u8 mem_address, u8 bit_idx, bool value );
  bool writeBitToWord ( u8 mem_address, u8 bit_idx, bool value );
  bool writeBitsToByte( u8 mem_address, i8 start_bit_idx, u8 len, u8 value );
  bool writeBitsToWord( u8 mem_address, i8 start_bit_idx, u8 len, u16 value );

  // Direct commands, without mem_address
  bool writeBytes( u8 * data, u8 len );
  bool readBytes ( u8 * data, u8 len );


private:
  void enableI2c_ifNotEnabled();

  bool myMemRead        ( u8 mem_address, u8 * data, u16 len, u32 timeout );
  bool requestMemoryRead( u8 MemAddress, u32 timeout, u32 time_start );

  bool waitUntilBTF_flagIsSet     ();
  bool waitOnTXE_flagUntilTimeout ( u32 timeout, u32 time_start );
  bool waitOnRXNE_FlagUntilTimeout( u32 timeout, u32 time_start );

  bool waitOnFlagUntilTimeout             ( u32 Flag, FlagStatus Status, u32 timeout, u32 time_start);
  bool waitOnMasterAddressFlagUntilTimeout( u32 Flag,                    u32 timeout, u32 time_start );

  bool isAcknowledgeSucceeded();
};

#endif // USE_I2C
