#include "my_spi.h"
#include "my_spi_common_defines.h"


#ifdef USE_SPI
#ifdef USE_SLOW_HAL_SPI


void MySpi::slowTransmitByte( u8 data )
{
  HAL_SPI_Transmit( spi_hal, &data, 1, __SPI_MAX_DELAY__ );
}

void MySpi::slowTransmitWord( u16 data )
{
  HAL_SPI_Transmit( spi_hal, (const u8*)&data, 2, __SPI_MAX_DELAY__ );
}


void MySpi::sendCommand( u8 command )
{
  CS;
  setCommandMode();
  HAL_SPI_Transmit( spi_hal, &command, 1, __SPI_MAX_DELAY__ );
  CR;
}

void MySpi::sendDataByte( u8 data )
{
  CS;
  setDataMode();
  HAL_SPI_Transmit( spi_hal, &data, 1, __SPI_MAX_DELAY__ );
  CR;
}

void MySpi::sendDataWord( u16 data )
{
  CS;
  setDataMode();
  HAL_SPI_Transmit( spi_hal, (const u8*)&data, 2, __SPI_MAX_DELAY__ );
  CR;
}


void MySpi::fastTransmitWordsArray( u16 * data, u32 size ) // NOT used yet
{
  CS;
  HAL_SPI_Transmit( spi_hal, (const u8*)data, size * 2, __SPI_MAX_DELAY__ );
  CR;
}

void MySpi::fastTransmitOneWordAsArray( u16 data, u32 data_sz )
{
  while ( data_sz-- )
  {
    CS;
    HAL_SPI_Transmit( spi_hal, (const u8*)&data, 2, __SPI_MAX_DELAY__ );
    CR;
  }
}

void MySpi::sendDataArray(
    u16 data_sz,
    u8 data[]
    )
{
  CS;
  setDataMode();
  HAL_SPI_Transmit( spi_hal, data, data_sz, __SPI_MAX_DELAY__ );
  CR;
}

void MySpi::sendCommandAnd2BytesOfData(
    u8 command,
    u8 data1,
    u8 data2
    )
{
  sendCommand( command );

  CS;
  setDataMode();

  const u8 data[2] = { data1, data2 };
  HAL_SPI_Transmit( spi_hal, data, 2, __SPI_MAX_DELAY__ );

  CR;
}

void MySpi::sendCommandAnd4BytesOfData(
    u8 command,
    u8 data1,
    u8 data2,
    u8 data3,
    u8 data4
    )
{
  sendCommand( command );

  CS;
  setDataMode();

  const u8 data[4] = { data1, data2, data3, data4 };
  HAL_SPI_Transmit( spi_hal, data, 4, __SPI_MAX_DELAY__ );

  CR;
}

void MySpi::finishSpiTransfer()
{
}


#endif // USE_SLOW_HAL_SPI
#endif // USE_SPI
