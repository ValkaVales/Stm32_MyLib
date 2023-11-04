#pragma once

#include "main.h"
#include "Config/the_lib_config.hpp"
#include "Common/types.h"


#ifdef USE_I2C

class MyI2c
{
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

  // SpiPorts delegates
  //inline void setCommandMode() {}
  inline void setDataMode   () {}

  inline void selectLcd   () {}
  inline void releaseLcd  () {}

  //
  void fastTransmitWordsArray     ( u16 * data, u16 size );
  void fastTransmitOneWordAsArray ( u16   data, u16 size );

  //
  void sendCommand( u8 command );
  void sendDataArray( u16 data_sz, u8 data[] );
};

#endif // USE_I2C
