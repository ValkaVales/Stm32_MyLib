#include "my_spi.h"
#include "Dbg/dbg.h"
#include "Timer/cur_time.h"


#ifdef USE_SPI

//#define MY_SPI_DEBUG
#define __SPI_MAX_DELAY__         HAL_MAX_DELAY

#define MY_SPI spi_hal->Instance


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
void MySpi::transmitDMA( u32 size, u16 * buf )
{
  HAL_StatusTypeDef res = HAL_SPI_Transmit_DMA( spi_hal, (u8 *)buf, size * 2 );
  if ( res != HAL_OK )
    logg( "transmitDMA()  ERROR res %d", res );

  //HAL_DMA_GetState( spi.getSpiHal()->hdmatx );
}

void MySpi::waitForDMAtransmit()
{
  // TODO: do not use HAL
  while ( HAL_DMA_STATE_BUSY == HAL_DMA_GetState( spi_hal->hdmatx ) )
    ;
}


#ifndef USE_SLOW_HAL_SPI

#ifdef STM32H7
#define WAIT_TXE  while ( !(MY_SPI->SR & SPI_SR_TXP) ) {}
#define WAIT_BSY  while (   MY_SPI->SR & SPI_SR_EOT  ) {}

#define TRANSMIT_BYTE(data)  (MY_SPI->TXDR = (uint8_t)(data))
#define TRANSMIT_BYTE1(data) (MY_SPI->TXDR = (uint8_t)(data))
#define TRANSMIT_BYTE2(data) (MY_SPI->TXDR = (uint8_t)((data) >> 8))

#define TRANSMIT_WORD(data) MY_SPI->TXDR = data

//#define RECEIVE_BYTE() ((uint8_t)MY_SPI->RXDR)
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

void MySpi::sendCommand( u8 command )
{
  setCommandMode();
  HAL_SPI_Transmit( spi_hal, &command, 1, __SPI_MAX_DELAY__ );
  //fastTransmitByte( command );
}

void MySpi::sendDataByte( u8 data )
{
  setDataMode();
  HAL_SPI_Transmit( spi_hal, &data, 1, __SPI_MAX_DELAY__ );
  //fastTransmitByte( data );
}

void MySpi::sendDataWord( u16 data )
{
  setDataMode();
  HAL_SPI_Transmit( spi_hal, (const u8*)&data, 2, __SPI_MAX_DELAY__ );
  //fastTransmitWord( data );
}

#else // USE_SLOW_HAL_SPI

void MySpi::fastTransmitByte( u8 data )
{
  static bool first_time = true;

  if ( first_time )
  {
    // TODO: remove this HACK!
    first_time = false;
    HAL_SPI_Transmit( spi_hal, &data, 1, __SPI_MAX_DELAY__ );
  } else
  {
    // TODO: check in 16-bit mode
    WAIT_AND_TRANSMIT_BYTE( data );
    WAIT_BSY
  }
}

void MySpi::fastTransmitWord( u16 data )
{
  //HAL_SPI_Transmit( spi_hal, (const u8*)&data, 2, __SPI_MAX_DELAY__ );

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
  //???WAIT_BSY // TODO: check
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
void MySpi::fastTransmitWordsArray( u16 * data, u32 size )
{
#ifdef USE_SLOW_HAL_SPI
  HAL_SPI_Transmit( spi_hal, (const u8*)data, size * 2, __SPI_MAX_DELAY__ );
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
#endif // USE_SLOW_HAL_SPI
}

void MySpi::fastTransmitOneWordAsArray( u16 data, u32 size )
{
#ifdef USE_SLOW_HAL_SPI
  while ( size-- )
  {
    HAL_SPI_Transmit( spi_hal, (const u8*)&data, 2, __SPI_MAX_DELAY__ );
  }
#else

#ifdef USE_SPI_16BIT
  while ( size-- )
  {
    WAIT_TXE
    TRANSMIT_WORD( data );
  }
#else
  while ( size-- )
  {
    WAIT_AND_TRANSMIT_WORD_AS_2_BYTES( data );
  }
#endif // USE_SPI_16BIT

  WAIT_BSY
#endif // USE_SLOW_HAL_SPI
}

void MySpi::sendDataArray(
    u16 data_sz,
    u8 data[]
    )
{
  setDataMode();

#ifdef USE_SLOW_HAL_SPI
  HAL_SPI_Transmit( spi_hal, data, data_sz, __SPI_MAX_DELAY__ );
#else

  switch ( data_sz )
  {
  case 1:
    fastTransmitByte( *data );
    break;

  case 2:
    fastTransmitWord( *data );
    break;

  default:
    // TODO: check in 16-bit mode
    register u8 * p = data;
    register u16 i = data_sz;
    while ( i-- )
    {
      WAIT_TXE
      TRANSMIT_BYTE( *p++ );
    }
    WAIT_BSY

    //HAL_SPI_Transmit( spi_hal, data, data_sz, __SPI_MAX_DELAY__ );
    break;
  }
#endif // USE_SLOW_HAL_SPI
}

/*
void MySpi::sendData2Words(
    u16 data1,
    u16 data2
    )
{
  setDataMode();
  fastTransmit2Words( data1, data2 );
}
*/

void MySpi::sendCommandAnd2BytesOfData(
    u8 command,
    u8 data1,
    u8 data2
    )
{
  sendCommand( command );
  setDataMode();

#ifdef USE_SLOW_HAL_SPI
  const u8 data[2] = { data1, data2 };
  HAL_SPI_Transmit( spi_hal, data, 2, __SPI_MAX_DELAY__ );
#else
  // TODO: check in 16-bit mode
  WAIT_AND_TRANSMIT_BYTE( data1 );
  WAIT_AND_TRANSMIT_BYTE( data2 );
  WAIT_BSY
#endif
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
  setDataMode();

#ifdef USE_SLOW_HAL_SPI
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
}

void MySpi::sendAndReceive(
    u16 data_sz,
    u8 tx_data[],
    u8 rx_data[]
    )
{
  HAL_SPI_TransmitReceive( spi_hal, tx_data, rx_data, data_sz, __SPI_MAX_DELAY__ );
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

