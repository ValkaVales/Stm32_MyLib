#include "my_spi.h"
#include "Dbg/dbg.h"
#include "Timer/cur_time.h"
#include "MyMath/Common/base.h"


#ifdef USE_SPI

//#define MY_SPI_DEBUG
#define __SPI_MAX_DELAY__         HAL_MAX_DELAY

#define MY_SPI spi_hal->Instance


// ---------------------------------------------------------------------------------------
#ifndef USE_SLOW_HAL_SPI

#ifdef STM32H7
#define WAIT_TXE  while ( !(MY_SPI->SR & SPI_SR_TXP) ) {}
//while (!__HAL_SPI_GET_FLAG(spi_hal, SPI_FLAG_TXP)) {}

#define WAIT_BSY  while ( !(MY_SPI->SR & SPI_SR_EOT) ) {}
//while ( __HAL_SPI_GET_FLAG( spi_hal, SPI_FLAG_EOT ) ) {} // TODO!!! CHECK this


#define TRANSMIT_BYTE( data) *((__IO u8 *)&MY_SPI->TXDR) = data
#define TRANSMIT_BYTE1(data) *((__IO u8 *)&MY_SPI->TXDR) = (u8) (data)
#define TRANSMIT_BYTE2(data) *((__IO u8 *)&MY_SPI->TXDR) = (u8)((data) >> 8)

#define TRANSMIT_WORD(data) MY_SPI->TXDR = data

//#define RECEIVE_BYTE() ((u8)MY_SPI->RXDR)
#else
#define WAIT_TXE  while ( !(MY_SPI->SR & SPI_FLAG_TXE) ) {}
#define WAIT_BSY  while (   MY_SPI->SR & SPI_FLAG_BSY  ) {}

#define TRANSMIT_BYTE( data) *((__IO u8 *)&MY_SPI->DR) = data
#define TRANSMIT_BYTE1(data) *((__IO u8 *)&MY_SPI->DR) = (u8) (data)
#define TRANSMIT_BYTE2(data) *((__IO u8 *)&MY_SPI->DR) = (u8)((data) >> 8)

#define TRANSMIT_WORD(data) MY_SPI->DR = data
#endif // STM32H7


#define WAIT_AND_TRANSMIT_BYTE(data) \
    WAIT_TXE \
    TRANSMIT_BYTE( data )

#define WAIT_AND_TRANSMIT_WORD_AS_2_BYTES(data) \
    WAIT_TXE \
    TRANSMIT_BYTE1( data ); \
    WAIT_TXE \
    TRANSMIT_BYTE2( data )

#endif // USE_SLOW_HAL_SPI
// ---------------------------------------------------------------------------------------


MySpi::MySpi(
    SPI_HandleTypeDef * spi_hal,
    SpiPorts & spi_ports
    )

  : spi_hal   ( spi_hal )
  , spi_ports ( spi_ports )
{
  logg( "MySpi::MySpi" );
#ifdef DEBUG
  bool is_8bit_mode = spi_hal->Init.DataSize == SPI_DATASIZE_8BIT;
#endif

#ifdef USE_SPI_16BIT
  MyAssert( !is_8bit_mode );
#else
  MyAssert( is_8bit_mode );
#endif
}

MySpi::~MySpi()
{
}
/*
void MySpi::setSpeedFast()
{
  // TODO: based on STM32G4, which is clocked at 164MHz. support other chips.
//#ifdef STM32H7
//#else
  MODIFY_REG( MY_SPI->CR1, SPI_CR1_BR, SPI_BAUDRATEPRESCALER_4 ); // 8 or 4
//#endif
}
void MySpi::setSpeedSlow()
{
  // TODO: based on STM32G4, which is clocked at 164..170MHz. support other chips.
//#ifdef STM32H7
//#else
  MODIFY_REG( MY_SPI->CR1, SPI_CR1_BR, SPI_BAUDRATEPRESCALER_128 );
//#endif
}
*/
void MySpi::transmitDMA( u8 const * buf, u16 size_in_bytes )
{
  //logg( "MySpi::transmitDMA( size_in_bytes %d )", size_in_bytes );

  HAL_StatusTypeDef res = HAL_SPI_Transmit_DMA( spi_hal, buf, size_in_bytes );
  if ( res != HAL_OK )
    logg( "transmitDMA()  ERROR res %d", res );

  //HAL_DMA_GetState( spi.getSpiHal()->hdmatx );
  //logg( "MySpi::transmitDMA() FINISHED" );
}

bool MySpi::isPreviousDmaTransmitted() const
{
  return HAL_DMA_STATE_BUSY != HAL_DMA_GetState( spi_hal->hdmatx );
}

void MySpi::waitForDMAtransmit()
{
  //logg( "MySpi::waitForDMAtransmit()   STARTED" );

  // TODO: do not use HAL
  while ( HAL_DMA_STATE_BUSY == HAL_DMA_GetState( spi_hal->hdmatx ) )
    ;

  //logg( "MySpi::waitForDMAtransmit()   FINISHED" );

  WAIT_BSY
  //while ( __HAL_SPI_GET_FLAG( spi_hal, SPI_FLAG_EOT ) ) {}
}


void MySpi::enableSPI_ifNotEnabled()
{
  // Check if the SPI is already enabled
  if ((MY_SPI->CR1 & SPI_CR1_SPE) != SPI_CR1_SPE)
  {
    // Enable SPI peripheral
    MY_SPI->CR1 |= SPI_CR1_SPE;
  }
}

#ifdef USE_SLOW_HAL_SPI
void MySpi::slowTransmitByte( u8 data )
{
  HAL_SPI_Transmit( spi_hal, &data, 1, __SPI_MAX_DELAY__ );
}

void MySpi::slowTransmitWord( u16 data )
{
  HAL_SPI_Transmit( spi_hal, (const u8*)&data, 2, __SPI_MAX_DELAY__ );
}
#else // USE_SLOW_HAL_SPI

void MySpi::fastTransmitByte_noBusyWait( u8 data )
{
  // TODO!!!
/*
  static bool first_time = true;

  if ( first_time )
  {
    // TODO: remove this HACK!
    first_time = false;
    HAL_SPI_Transmit( spi_hal, &data, 1, __SPI_MAX_DELAY__ );
  } else
*/
  {
    // TODO: check in 16-bit mode
    WAIT_AND_TRANSMIT_BYTE( data );
  }
}

void MySpi::fastTransmitWord_noBusyWait( u16 data )
{
#ifdef USE_SPI_16BIT
  WAIT_TXE
  TRANSMIT_WORD( data );
#else
  WAIT_AND_TRANSMIT_WORD_AS_2_BYTES( data );
#endif
}

void MySpi::fastTransmitByte_withBusyWait( u8 data )
{
  // TODO!!!
/*
  static bool first_time = true;

  if ( first_time )
  {
    // TODO: remove this HACK!
    first_time = false;
    HAL_SPI_Transmit( spi_hal, &data, 1, __SPI_MAX_DELAY__ );
  } else
*/
  {
    // TODO: check in 16-bit mode
    WAIT_AND_TRANSMIT_BYTE( data );
    WAIT_BSY
  }
}

void MySpi::fastTransmitWord_withBusyWait( u16 data )
{
#ifdef USE_SPI_16BIT
  WAIT_TXE
  TRANSMIT_WORD( data );
#else
  WAIT_AND_TRANSMIT_WORD_AS_2_BYTES( data );
#endif
  WAIT_BSY
}

#ifdef USE_18BIT_COLOR
void MySpi::fastTransmitThreeBytes(
    u8 b1,
    u8 b2,
    u8 b3
    )
{
  WAIT_AND_TRANSMIT_BYTE( b1 );
  WAIT_AND_TRANSMIT_BYTE( b2 );
  WAIT_AND_TRANSMIT_BYTE( b3 );
  //???WAIT_BSY // TODO: check !!
}
#endif // USE_18BIT_COLOR
#endif // USE_SLOW_HAL_SPI


#ifdef USE_18BIT_COLOR
void MySpi::transmitThreeBytes(
    u8 b1,
    u8 b2,
    u8 b3
    )
{
#ifdef USE_SLOW_HAL_SPI
  const u8 data[3] = { b1, b2, b3 };
  HAL_SPI_Transmit( spi_hal, data, 3, __SPI_MAX_DELAY__ );
#else
  fastTransmitThreeBytes( b1, b2, b3 );
#endif // USE_SLOW_HAL_SPI
}
#endif // USE_18BIT_COLOR


#ifdef H7_SPI_SUPPORT
#define CS chipSelect()
#define CR chipRelease()
#else
#define CS ((void)0)
#define CR ((void)0)
#endif

#if defined(USE_SLOW_HAL_SPI) || defined(H7_SPI_SUPPORT)

void MySpi::sendCommand( u8 command )
{
  CS;
  setCommandMode();

#ifdef USE_SLOW_HAL_SPI
  HAL_SPI_Transmit( spi_hal, &command, 1, __SPI_MAX_DELAY__ );
#else
  startSpiTransfer( 1 );
  //WAIT_AND_TRANSMIT_BYTE
  fastTransmitByte_noBusyWait( command );
  WAIT_BSY
  finishSpiTransfer();
#endif

  CR;
}

void MySpi::sendDataByte( u8 data )
{
  CS;
  setDataMode();

#ifdef USE_SLOW_HAL_SPI
  HAL_SPI_Transmit( spi_hal, &data, 1, __SPI_MAX_DELAY__ );
#else
  startSpiTransfer( 1 );
  //WAIT_AND_TRANSMIT_BYTE
  fastTransmitByte_noBusyWait( data );
  WAIT_BSY
  finishSpiTransfer();
#endif
  CR;
}

void MySpi::sendDataWord( u16 data )
{
  CS;
  setDataMode();

#ifdef USE_SLOW_HAL_SPI
  HAL_SPI_Transmit( spi_hal, (const u8*)&data, 2, __SPI_MAX_DELAY__ );
#else
  startSpiTransfer( 2 );
  fastTransmitWord_noBusyWait( data );
  WAIT_BSY
  finishSpiTransfer();
#endif

  CR;
}

#endif // defined(USE_SLOW_HAL_SPI) || defined(H7_SPI_SUPPORT)



/*
void MySpi::fastTransmit2Words( u16 data1, u16 data2 )
{
#ifdef USE_SPI_16BIT
  WAIT_TXE
  TRANSMIT_WORD( data1 );

  WAIT_TXE
  TRANSMIT_WORD( data2 );
#else
  WAIT_AND_TRANSMIT_WORD_AS_2_BYTES( data1 );
  WAIT_AND_TRANSMIT_WORD_AS_2_BYTES( data2 );
#endif

  WAIT_BSY
}
*/


#if !defined(USE_SLOW_HAL_SPI) && defined(STM32H7)
static void SPI_CloseTransfer(SPI_HandleTypeDef *hspi)
{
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
#endif // USE_SLOW_HAL_SPI

void MySpi::initSpiTransfers_notUsedFields()
{
#ifdef H7_SPI_SUPPORT
  spi_hal->ErrorCode   = HAL_SPI_ERROR_NONE;
  spi_hal->pTxBuffPtr  = NULL;

  spi_hal->pRxBuffPtr  = NULL;
  spi_hal->RxXferSize  = (uint16_t) 0UL;
  spi_hal->RxXferCount = (uint16_t) 0UL;
  spi_hal->TxISR       = NULL;
  spi_hal->RxISR       = NULL;
#endif
}

void MySpi::startSpiTransfer( u16 frame_size ) // u8 const * data,
{
#ifdef H7_SPI_SUPPORT
  // Set the transaction information
  spi_hal->State       = HAL_SPI_STATE_BUSY_TX;
  //spi_hal->ErrorCode   = HAL_SPI_ERROR_NONE;
  //spi_hal->pTxBuffPtr  = NULL;//data;
  spi_hal->TxXferSize  = frame_size;
  spi_hal->TxXferCount = frame_size;

  MODIFY_REG( spi_hal->Instance->CR2, SPI_CR2_TSIZE, frame_size );
  __HAL_SPI_ENABLE( spi_hal );
  SET_BIT( spi_hal->Instance->CR1, SPI_CR1_CSTART );
#endif // H7_SPI_SUPPORT
}

void MySpi::finishSpiTransfer()
{
  WAIT_BSY

#ifdef H7_SPI_SUPPORT
  SPI_CloseTransfer( spi_hal );

  spi_hal->State = HAL_SPI_STATE_READY;
#endif
}

void MySpi::fastTransmitWordsArray( u16 * data, u32 size ) // NOT used yet. TODO: implement for STM32H7
{
  CS;

#ifdef USE_SLOW_HAL_SPI
//#if true
  HAL_SPI_Transmit( spi_hal, (const u8*)data, size * 2, __SPI_MAX_DELAY__ );
#else

#ifdef STM32H7
  // TODO
#else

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

#endif // STM32H7
#endif // USE_SLOW_HAL_SPI

  CR;
}

#ifndef USE_SLOW_HAL_SPI
void MySpi::fastTransmitOneWordAsArray_frameHelper( u16 data, u16 frame_size )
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
#endif // USE_SLOW_HAL_SPI

void MySpi::fastTransmitOneWordAsArray( u16 data, u32 data_sz )
{
#ifdef USE_SLOW_HAL_SPI
  while ( data_sz-- )
  {
    CS;
    HAL_SPI_Transmit( spi_hal, (const u8*)&data, 2, __SPI_MAX_DELAY__ );
    CR;
  }
#else

#ifdef STM32H7
  const u32 MAX_DATA_SZ = 0x7fffUL;

  while ( data_sz > 0UL )
  {
    u32 sz_truncated = data_sz;
    applyMax( sz_truncated, MAX_DATA_SZ );

    u16 frame_size = (u16)(sz_truncated << 1);

    data_sz -= sz_truncated;

    fastTransmitOneWordAsArray_frameHelper( data, frame_size );
  }
#else

  while ( data_sz-- )
  {
    WAIT_AND_TRANSMIT_WORD_AS_2_BYTES( data );
  }
  WAIT_BSY
#endif

#endif // USE_SLOW_HAL_SPI
}


void MySpi::sendDataArray(
    u16 data_sz,
    u8 data[]
    )
{
  CS;

  setDataMode();

#ifdef USE_SLOW_HAL_SPI
  HAL_SPI_Transmit( spi_hal, data, data_sz, __SPI_MAX_DELAY__ );
#else

  startSpiTransfer( data_sz );

  switch ( data_sz )
  {
  case 1:
    fastTransmitByte_noBusyWait( *data );
    break;

  case 2:
    fastTransmitWord_noBusyWait( *data );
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

    //HAL_SPI_Transmit( spi_hal, data, data_sz, __SPI_MAX_DELAY__ );
    break;
  }

  finishSpiTransfer();

#endif // USE_SLOW_HAL_SPI

  CR;
}

/*
void MySpi::sendData2Words(
    u16 data1,
    u16 data2
    )
{
  setDataMode();
  fastTransmit2Words( data1, data2 );
  WAIT_BSY
}
*/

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
#if true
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
#if true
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

void MySpi::sendAndReceive(
    u16 data_sz,
    u8 tx_data[],
    u8 rx_data[]
    )
{
  CS;
  HAL_SPI_TransmitReceive( spi_hal, tx_data, rx_data, data_sz, __SPI_MAX_DELAY__ );
  CR;
}

u8 MySpi::readByteFromReg( u8 reg )
{
  u8 data;

  chipSelect();

#ifdef MY_SPI_DEBUG
  HAL_StatusTypeDef res1 =
#endif
  HAL_SPI_Transmit( spi_hal,  &reg, 1, __SPI_MAX_DELAY__ );

#ifdef MY_SPI_DEBUG
  HAL_StatusTypeDef res2 =
#endif
  HAL_SPI_Receive ( spi_hal, &data, 1, __SPI_MAX_DELAY__ );

  chipRelease();

#ifdef MY_SPI_DEBUG
  logg( "MySpi::readByteFromReg( reg %x )   res1 %d  res2 %d   data %d", reg, res1, res2, data );
#endif
  return data;
}

void MySpi::readBytesFromReg( u8 reg, u8 * buf, u16 len )
{
  chipSelect();

#ifdef MY_SPI_DEBUG
  HAL_StatusTypeDef res1 =
#endif
  HAL_SPI_Transmit( spi_hal, &reg, 1, __SPI_MAX_DELAY__ );

#ifdef MY_SPI_DEBUG
  HAL_StatusTypeDef res2 =
#endif
  HAL_SPI_Receive( spi_hal, buf, len, __SPI_MAX_DELAY__ );

  chipRelease();

#ifdef MY_SPI_DEBUG
  logg( "MySpi::readBytesFromReg( reg %x, len %d )   res1 %d  res2 %d   buf[0] %d   buf[1] %d", reg, len,  res1, res2,  buf[0], buf[1] );
#endif
}

void MySpi::readBytes( u8 * buf, u16 len )
{
  chipSelect();
  HAL_SPI_Receive( spi_hal, buf, len, __SPI_MAX_DELAY__ );
  chipRelease();
}

void MySpi::writeByteToReg( u8 reg, u8 data )
{
  chipSelect();
  // TODO: speedup
  HAL_SPI_Transmit( spi_hal,  &reg, 1, __SPI_MAX_DELAY__ );
  HAL_SPI_Transmit( spi_hal, &data, 1, __SPI_MAX_DELAY__ );
  chipRelease();
}

void MySpi::writeBytesToReg( u8 reg, u8 const * buf, u16 len )
{
  chipSelect();
  // TODO: speedup
  HAL_SPI_Transmit( spi_hal, &reg,   1, __SPI_MAX_DELAY__ );
  HAL_SPI_Transmit( spi_hal, (const u8*)buf, len, __SPI_MAX_DELAY__ ); // const_cast
  chipRelease();
}


#endif // USE_SPI

