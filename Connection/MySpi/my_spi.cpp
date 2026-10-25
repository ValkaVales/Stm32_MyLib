#include "my_spi.h"
#include "Dbg/dbg.h"
#include "my_spi_common_defines.h"

#ifdef USE_SPI
#ifndef H7_SPI_SUPPORT
#ifndef USE_SLOW_HAL_SPI


void MySpi::fastTransmitWordsArray( u16 * data, u32 size ) // NOT used yet
{
  CS;

#ifdef USE_SPI_16BIT
  while ( size-- )
  {
    WAIT_TXE
    TRANSMIT_WORD( *data++ );
  }
#else
  while ( size-- )
  {
    register u16 k = *data++;
    WAIT_AND_TRANSMIT_WORD_AS_2_BYTES( k );
  }
#endif

  WAIT_BSY
  CR;
}

void MySpi::fastTransmitOneWordAsArray( u16 data, u32 data_sz )
{
  while ( data_sz-- )
  {
    WAIT_AND_TRANSMIT_WORD_AS_2_BYTES( data );
  }
  WAIT_BSY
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

  // TODO: check in 16-bit mode
  WAIT_AND_TRANSMIT_BYTE( data1 );
  WAIT_AND_TRANSMIT_BYTE( data2 );
  WAIT_BSY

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

  // TODO: check in 16-bit mode
  WAIT_AND_TRANSMIT_BYTE( data1 );
  WAIT_AND_TRANSMIT_BYTE( data2 );
  WAIT_AND_TRANSMIT_BYTE( data3 );
  WAIT_AND_TRANSMIT_BYTE( data4 );
  WAIT_BSY

  CR;
}

void MySpi::sendDataArray(
    u16 data_sz,
    u8 data[]
    )
{
  CS;
  setDataMode();

  switch ( data_sz )
  {
  case 1:
    fastTransmitByte_noBusyWait( *data );
    break;

  case 2:
    fastTransmitWord_noBusyWait( *data ); // TODO: fix ERROR!! only 1 byte is used
    //fastTransmitByte_noBusyWait(data[0]);
    //fastTransmitByte_noBusyWait(data[1]);
    break;

  default:
    // TODO: check in 16-bit mode
    register u8 * p = data;
    //register u16 i = data_sz;
    //while ( i-- )
    while ( spi_hal->TxXferCount )
    {
      WAIT_AND_TRANSMIT_BYTE( *p++ );

      //++spi_hal->pTxBuffPtr;
      --spi_hal->TxXferCount;
    }

    break;
  }

  WAIT_BSY
  CR;
}

void MySpi::finishSpiTransfer()
{
  WAIT_BSY
}

#endif // USE_SLOW_HAL_SPI
#endif // H7_SPI_SUPPORT
#endif // USE_SPI
