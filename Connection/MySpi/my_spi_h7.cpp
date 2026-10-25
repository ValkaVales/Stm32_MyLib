#include "my_spi.h"
#include "my_spi_common_defines.h"
#include <zygo/math/common/scalar.h>
#include "Timer/cur_time.h"


#ifdef USE_SPI
#ifdef H7_SPI_SUPPORT


void MySpi::initSpiTransfers_notUsedFields()
{
  spi_hal->ErrorCode   = HAL_SPI_ERROR_NONE;
  spi_hal->pTxBuffPtr  = NULL;

  spi_hal->pRxBuffPtr  = NULL;
  spi_hal->RxXferSize  = (uint16_t) 0UL;
  spi_hal->RxXferCount = (uint16_t) 0UL;
  spi_hal->TxISR       = NULL;
  spi_hal->RxISR       = NULL;
}

void MySpi::startSpiTransfer( u16 frame_size ) // u8 const * data,
{
  // Set the transaction information
  spi_hal->State       = HAL_SPI_STATE_BUSY_TX;
  //spi_hal->ErrorCode   = HAL_SPI_ERROR_NONE;
  //spi_hal->pTxBuffPtr  = NULL;//data;
  spi_hal->TxXferSize  = frame_size;
  spi_hal->TxXferCount = frame_size;

  MODIFY_REG( spi_hal->Instance->CR2, SPI_CR2_TSIZE, frame_size );
  __HAL_SPI_ENABLE( spi_hal );
  SET_BIT( spi_hal->Instance->CR1, SPI_CR1_CSTART );
}

void MySpi::startSpiTransfer_rectBlock( u16 w, u16 h )
{
  u16 bytes_count = h * w *
#ifdef USE_18BIT_COLOR
      3
#else
      2
#endif
      ;

  startSpiTransfer( bytes_count );
}


#ifndef USE_SLOW_HAL_SPI
void MySpi::sendCommand( u8 command )
{
  CS;
  setCommandMode();
  startSpiTransfer( 1 );

  //WAIT_AND_TRANSMIT_BYTE
  fastTransmitByte_noBusyWait( command );
  //WAIT_BSY

  finishSpiTransfer();
  CR;
}

void MySpi::sendDataByte( u8 data )
{
  CS;
  setDataMode();
  startSpiTransfer( 1 );

  //WAIT_AND_TRANSMIT_BYTE
  fastTransmitByte_noBusyWait( data );
  //WAIT_BSY

  finishSpiTransfer();
  CR;
}

void MySpi::sendDataWord( u16 data )
{
  CS;
  setDataMode();
  startSpiTransfer( 2 );

  fastTransmitWord_noBusyWait( data );
  //WAIT_BSY

  finishSpiTransfer();
  CR;
}

void MySpi::finishSpiTransfer()
{
  WAIT_BSY

  //delayMicro( 1 );
  waitEotGuard();
  closeTransferH7();

  spi_hal->State = HAL_SPI_STATE_READY;
}

void MySpi::closeTransferH7()
{
  SPI_HandleTypeDef * hspi = spi_hal;

  __HAL_SPI_CLEAR_EOTFLAG(hspi);
  __HAL_SPI_CLEAR_TXTFFLAG(hspi);

  // Disable SPI peripheral
  __HAL_SPI_DISABLE(hspi);

  // Disable ITs
  __HAL_SPI_DISABLE_IT(hspi, (SPI_IT_EOT | SPI_IT_TXP | SPI_IT_RXP | SPI_IT_DXP | SPI_IT_UDR | SPI_IT_OVR | \
                              SPI_IT_FRE | SPI_IT_MODF));

  // Disable Tx DMA Request
  CLEAR_BIT(hspi->Instance->CFG1, SPI_CFG1_TXDMAEN | SPI_CFG1_RXDMAEN);
/*
  uint32_t itflag = hspi->Instance->SR;

  // Report UnderRun error for non RX Only communication
  if (hspi->State != HAL_SPI_STATE_BUSY_RX)
  {
    if ((itflag & SPI_FLAG_UDR) != 0UL)
    {
      SET_BIT(hspi->ErrorCode, HAL_SPI_ERROR_UDR);
      __HAL_SPI_CLEAR_UDRFLAG(hspi);
    }
  }

  // Report OverRun error for non TX Only communication
  if (hspi->State != HAL_SPI_STATE_BUSY_TX)
  {
    if ((itflag & SPI_FLAG_OVR) != 0UL)
    {
      SET_BIT(hspi->ErrorCode, HAL_SPI_ERROR_OVR);
      __HAL_SPI_CLEAR_OVRFLAG(hspi);
    }

#if (USE_SPI_CRC != 0UL)
    // Check if CRC error occurred
    if (hspi->Init.CRCCalculation == SPI_CRCCALCULATION_ENABLE)
    {
      if ((itflag & SPI_FLAG_CRCERR) != 0UL)
      {
        SET_BIT(hspi->ErrorCode, HAL_SPI_ERROR_CRC);
        __HAL_SPI_CLEAR_CRCERRFLAG(hspi);
      }
    }
#endif // USE_SPI_CRC
  }

  // SPI Mode Fault error interrupt occurred
  if ((itflag & SPI_FLAG_MODF) != 0UL)
  {
    SET_BIT(hspi->ErrorCode, HAL_SPI_ERROR_MODF);
    __HAL_SPI_CLEAR_MODFFLAG(hspi);
  }

  // SPI Frame error interrupt occurred
  if ((itflag & SPI_FLAG_FRE) != 0UL)
  {
    SET_BIT(hspi->ErrorCode, HAL_SPI_ERROR_FRE);
    __HAL_SPI_CLEAR_FREFLAG(hspi);
  }
*/
  hspi->TxXferCount = (uint16_t)0UL;
  hspi->RxXferCount = (uint16_t)0UL;
}


void MySpi::fastTransmitWordsArray( u16 * data, u32 size ) // NOT used yet. TODO: implement for H7_SPI_SUPPORT
{
  CS;
  // TODO
  CR;
}

void MySpi::fastTransmitOneWordAsArray( u16 data, u32 data_sz )
{
  const u32 MAX_DATA_SZ = 0x7fffUL;

  while ( data_sz > 0UL )
  {
    u32 sz_truncated = data_sz;
    applyMax( sz_truncated, MAX_DATA_SZ );

    u16 frame_size = (u16)(sz_truncated << 1);

    data_sz -= sz_truncated;

    fastTransmitOneWordAsArray_frameHelperH7( data, frame_size );
  }
}

void MySpi::fastTransmitOneWordAsArray_frameHelperH7( u16 data, u16 frame_size )
{
  CS;
  setDataMode();

#ifdef USE_SPI_16BIT // TODO
  while ( data_sz-- )
  {
    WAIT_TXE
    TRANSMIT_WORD( data );
  }
#else

  startSpiTransfer( frame_size ); // (u8*)&data,

  while ( spi_hal->TxXferCount >= 2 )
  {
    WAIT_AND_TRANSMIT_WORD_AS_2_BYTES( data );
    spi_hal->TxXferCount -= 2;
  }

  finishSpiTransfer();

#endif // USE_SPI_16BIT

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

//#ifdef USE_SLOW_HAL_SPI
#if true // TODO!!!
  const u8 data[2] = { data1, data2 };
  HAL_SPI_Transmit( spi_hal, data, 2, __SPI_MAX_DELAY__ );
#else
  // TODO: check in 16-bit mode
  WAIT_AND_TRANSMIT_BYTE( data1 );
  WAIT_AND_TRANSMIT_BYTE( data2 );
  WAIT_BSY
#endif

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

//#ifdef USE_SLOW_HAL_SPI
#if true // TODO!!!
  const u8 data[4] = { data1, data2, data3, data4 };
  HAL_SPI_Transmit( spi_hal, data, 4, __SPI_MAX_DELAY__ );
#else
  // TODO: check in 16-bit mode
  WAIT_AND_TRANSMIT_BYTE( data1 );
  WAIT_AND_TRANSMIT_BYTE( data2 );
  WAIT_AND_TRANSMIT_BYTE( data3 );
  WAIT_AND_TRANSMIT_BYTE( data4 );
  WAIT_BSY
#endif // USE_SLOW_HAL_SPI

  CR;
}

void MySpi::sendDataArray(
    u16 data_sz,
    u8 data[]
    )
{
  CS;
  setDataMode();
  startSpiTransfer( data_sz );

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

  finishSpiTransfer();
  CR;
}

#endif // USE_SLOW_HAL_SPI


#endif // H7_SPI_SUPPORT
#endif // USE_SPI
