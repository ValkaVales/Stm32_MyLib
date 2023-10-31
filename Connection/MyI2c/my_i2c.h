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

  void setSpeedFast();
  void setSpeedSlow();

  //inline I2C_HandleTypeDef * getI2cHal() { return i2c_hal; }
  void waitForDMAtransmit();

#ifdef USE_DISPLAY_I2C_DMA
  void flushDataBufferUsingDMA( u8 * data, u16 size ); // First byte of the buffer should be not used!
#endif

  //void enableSPI_ifNotEnabled();

  // SpiPorts delegates
  //inline void setCommandMode() {}
  inline void setDataMode   () {}

  //inline void resetOn () {}
  //inline void resetOff() {}

  inline void selectLcd   () {}
  inline void releaseLcd  () {}

  //inline void backLightOn() { spi_ports.backLightOn(); }

  //
  void fastTransmitWordsArray     ( u16 * data, u16 size );
  void fastTransmitOneWordAsArray ( u16   data, u16 size );

  //
  void sendCommand( u8 command );
  void sendDataArray( u16 data_sz, u8 data[] );
  void sendAndReceive(
      u16 data_sz,
      u8 tx_data[],
      u8 rx_data[]
      );

  void sendDataWord( u16 data );

  void sendData2Words(
      u16 data1,
      u16 data2
      );

  void sendCommandAnd2WordsOfData(
      u8 command,
      u16 data1,
      u16 data2
      );

private:
/*  void slowTransmitByte   ( u8 data );
  void slowTransmitWord   ( u16 data );

  void fastTransmitByte   ( u8 data );
  void fastTransmitWord   ( u16 data );
  void fastTransmit2Words ( u16 data1, u16 data2 );
*/
};

#endif // USE_I2C
