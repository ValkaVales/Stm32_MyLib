#pragma once

#include "spi_ports.h"


#ifdef USE_SPI

//#define USE_SLOW_HAL_SPI

#ifdef STM32H7
#define H7_SPI_SUPPORT
#define INIT_SPI_NOT_USED_FIELDS         spi.initSpiTransfers_notUsedFields()
//#define START_SPI_TRANSFER(bytes_count)  spi.startSpiTransfer( bytes_count )
#define START_SPI_TRANSFER_RECT(w,h)     spi.startSpiTransfer_rectBlock( w, h )
#else
#define INIT_SPI_NOT_USED_FIELDS
//#define START_SPI_TRANSFER(bytes_count)
#define START_SPI_TRANSFER_RECT(w,h)
#endif

class MySpi
{
private:
  SPI_HandleTypeDef * spi_hal;
  SpiPorts & spi_ports;
  u32 eot_guard_cycles;

public:
  MySpi(
      SPI_HandleTypeDef * spi_hal,
      SpiPorts & spi_ports
      );
  ~MySpi();

  //inline SPI_HandleTypeDef * getSpiHal() { return spi_hal; } // for DEBUG only

  void transmitDMA( u8 const * buf, u16 size_in_bytes );
  bool isPreviousDmaTransmitted() const;
  void waitForDMAtransmit();

  void enableSPI_ifNotEnabled();

  // ------------------------------------------------------------------------------ SpiPorts delegates
  inline void setCommandMode() { spi_ports.setCommandMode(); }
  inline void setDataMode   () { spi_ports.setDataMode   (); }

  inline void resetOn () { spi_ports.resetOn(); }
  inline void resetOff() { spi_ports.resetOff(); }

  // Chip Select
  inline void chipSelect  () { spi_ports.chipSelect (); }
  inline void chipRelease () { spi_ports.chipRelease(); }

  inline void selectLcd   () { spi_ports.chipSelect (); } // the same as chipSelect()
  inline void releaseLcd  () { spi_ports.chipRelease(); } // the same as chipRelease()

#ifdef USE_TOUCH
  inline void selectTouch () { spi_ports.selectTouch(); }
  inline void releaseTouch() { spi_ports.releaseTouch(); }
#endif

  inline void backLightOn () { spi_ports.backLightOn (); }
  inline void backLightOff() { spi_ports.backLightOff(); }

  // ------------------------------------------------------------------------------
#ifdef H7_SPI_SUPPORT
  void initSpiTransfers_notUsedFields();
  void startSpiTransfer( u16 data_sz ); // u8 const * data,
  void startSpiTransfer_rectBlock( u16 w, u16 h );
#endif
  void finishSpiTransfer();

  inline void transmitWord_noWait( u16 data )
  {
#ifdef USE_SLOW_HAL_SPI
    slowTransmitWord( data );
#else
    fastTransmitWord_noBusyWait( data );
#endif
  }

  void fastTransmitWordsArray     ( u16 * data, u32 size ); // NOT used yet. NOT implemented for STM32H7 !!
  void fastTransmitOneWordAsArray ( u16   data, u32 size );

  //
#if defined(USE_SLOW_HAL_SPI) || defined(H7_SPI_SUPPORT)
  void sendCommand ( u8 command );
  void sendDataByte( u8 data );
  void sendDataWord( u16 data );
#else
  inline void sendCommand( u8 command )
  {
    setCommandMode();
    fastTransmitByte_withBusyWait( command );
  }

  inline void sendDataByte( u8 data )
  {
    setDataMode();
    fastTransmitByte_withBusyWait( data );
  }

  inline void sendDataWord( u16 data )
  {
    setDataMode();
    fastTransmitWord_withBusyWait( data );
  }
#endif // USE_SLOW_HAL_SPI

#ifdef USE_18BIT_COLOR
  void transmitThreeBytes(
      u8 b1,
      u8 b2,
      u8 b3
      );
#endif // USE_18BIT_COLOR

  void sendCommandAnd2BytesOfData(
      u8 command,
      u8 data1,
      u8 data2
      );

  void sendCommandAnd4BytesOfData(
      u8 command,
      u8 data1,
      u8 data2,
      u8 data3,
      u8 data4
      );

  void sendDataArray( u16 data_sz, u8 data[] );

  //
  void sendAndReceive(
      u16 data_sz,
      u8 tx_data[],
      u8 rx_data[]
      );

  //
  u8   readByteFromReg ( u8 reg );
  void readBytesFromReg( u8 reg, u8 * buf, u16 len );
  void readBytes       (         u8 * buf, u16 len );
  void writeByteToReg  ( u8 reg, u8 data );
  void writeBytesToReg ( u8 reg, u8 const * buf, u16 len );


private:
  void initEotGuard();
  void waitEotGuard() const;

  void fastTransmitByte_withBusyWait( u8  data );
  void fastTransmitWord_withBusyWait( u16 data );

#ifdef USE_SLOW_HAL_SPI
  void slowTransmitByte( u8  data );
  void slowTransmitWord( u16 data );
#else
  void fastTransmitByte_noBusyWait( u8  data );
  void fastTransmitWord_noBusyWait( u16 data );

#ifdef USE_18BIT_COLOR
  void fastTransmitThreeBytes(
      u8 b1,
      u8 b2,
      u8 b3
      );
#endif // USE_18BIT_COLOR
#endif // USE_SLOW_HAL_SPI

#if defined(H7_SPI_SUPPORT) && !defined(USE_SLOW_HAL_SPI)
  void closeTransferH7();
  void fastTransmitOneWordAsArray_frameHelperH7( u16 data, u16 frame_size );
#endif
};

#endif // USE_SPI
