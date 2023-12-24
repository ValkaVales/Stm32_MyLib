#pragma once

#include "Connection/MySpi/my_spi.h"


#ifdef USE_LORA2

class LoRa2
{
private:
  MySpi spi;

  static LoRa2 * _instance;

  i16 _frequency;
  i16 _packetIndex;
  i16 _implicitHeaderMode;

  void (*_onReceive)( i16 );

public:
  LoRa2(
      SPI_HandleTypeDef * spi_hal,
      SpiPorts & spi_ports
      );
  ~LoRa2();

  i16 begin( i32 frequency );
  void end();

  i16 beginPacket( i16 implicit_header = false );
  i16 endPacket();

  i16 parsePacket( i16 size = 0 );
  i16 packetRssi();
  float packetSnr();

  // from Print
  virtual u16 write( u8 byte );
  virtual u16 write( u8 const *buf, u16 size );

  // from Stream
  virtual i16   available();
  virtual i16   read();
  virtual i16   peek();
  virtual void  flush();

  void onReceive(void(*callback)(i16));

  void receive(i16 size = 0);
  void idle();
  void sleep();

  void setTxPowerRFO    ( i16 level );
  void setTxPowerPaBoost( i16 level );

  void setFrequency       ( i32 frequency );
  void setSpreadingFactor ( i16 spreading_factor );
  void setSignalBandwidth ( i32 band_width );
  void setCodingRate4     ( i16 denominator );
  void setPreambleLength  ( i32 length );
  void setSyncWord        ( i16 sync_word );

  void enableCrc();
  void disableCrc();

  // deprecated
  void crc() { enableCrc(); }
  void noCrc() { disableCrc(); }

  u8 random();

  //void setSPIFrequency( u32 frequency );

  void logAllRegisters();

private:
  void explicitHeaderMode();
  void implicitHeaderMode();

  void handleDio0Rise();

  u8    readByte  ( u8 address );
  void  writeByte ( u8 address, u8 value );
  u8    singleTransfer( u8 address, u8 value );

  static void onDio0Rise();
};

#endif // USE_LORA2
