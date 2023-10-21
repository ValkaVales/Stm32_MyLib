#include "my_spi.h"
//#include "Dbg/dbg.h"


#ifdef USE_SPI

#define __SPI_MAX_DELAY__         HAL_MAX_DELAY

//#define USE_SPI1

#ifdef USE_SPI1
# define MY_SPI SPI1
#else
# define MY_SPI spi_hal->Instance
#endif


MySpi::MySpi(
    SPI_HandleTypeDef * spi_hal,
    SpiPorts & spi_ports
    )

  : spi_hal   ( spi_hal )
  , spi_ports ( spi_ports )
  , is_8bit_mode ( spi_hal->Init.DataSize == SPI_DATASIZE_8BIT )
{
}

MySpi::~MySpi()
{
}

void MySpi::setSpeedFast()
{
  // TODO: based on STM32G4, which is clocked at 164MHz. support other chips.
  MODIFY_REG( MY_SPI->CR1, SPI_CR1_BR, SPI_BAUDRATEPRESCALER_4 ); // 8 or 4
}
void MySpi::setSpeedSlow()
{
  // TODO: based on STM32G4, which is clocked at 164..170MHz. support other chips.
  MODIFY_REG( MY_SPI->CR1, SPI_CR1_BR, SPI_BAUDRATEPRESCALER_128 );
}

void MySpi::waitForDMAtransmit()
{
  // TODO: do not use HAL
  while ( HAL_DMA_STATE_BUSY == HAL_DMA_GetState( spi_hal->hdmatx ) )
    ;
}

void MySpi::slowTransmitByte( u8 data ) // Just for DEBUG
{
  HAL_SPI_Transmit( spi_hal, &data, 1, __SPI_MAX_DELAY__ );
}

void MySpi::slowTransmitWord( u16 data ) // Just for DEBUG
{
  HAL_SPI_Transmit( spi_hal, (u8*)&data, 2, __SPI_MAX_DELAY__ );
}


#define WAIT_TXE  while ( !((MY_SPI->SR) & SPI_FLAG_TXE) ) {}
#define WAIT_BSY  while (   (MY_SPI->SR) & SPI_FLAG_BSY  ) {}

#define TRANSMIT_BYTE1(data) *((__IO u8 *)&MY_SPI->DR) = (u8)(data & 0xff)
#define TRANSMIT_BYTE2(data) *((__IO u8 *)&MY_SPI->DR) = (u8)(data >> 8)

#define TRANSMIT_WORD_AS_2_BYTES(data) \
    WAIT_TXE \
    TRANSMIT_BYTE1( data ); \
    WAIT_TXE \
    TRANSMIT_BYTE2( data )


void MySpi::enableSPI_ifNotEnabled()
{
  // Check if the SPI is already enabled (TODO: move somewhere)
  if ((MY_SPI->CR1 & SPI_CR1_SPE) != SPI_CR1_SPE)
  {
    // Enable SPI peripheral
    MY_SPI->CR1 |= SPI_CR1_SPE;
  }
}

void MySpi::fastTransmitByte( u8 data )
{
  // TODO: check in 16-bit mode
  WAIT_TXE
  *((__IO u8 *)&MY_SPI->DR) = data;
  WAIT_BSY
}

void MySpi::fastTransmitWord( u16 data )
{
  if ( is_8bit_mode )
  {
    TRANSMIT_WORD_AS_2_BYTES( data );
  } else
  {
    WAIT_TXE
    MY_SPI->DR = data;
  }

  WAIT_BSY
}

void MySpi::fastTransmit2Words( u16 data1, u16 data2 )
{
  if ( is_8bit_mode )
  {
    TRANSMIT_WORD_AS_2_BYTES( data1 );
    TRANSMIT_WORD_AS_2_BYTES( data2 );
  } else
  {
    WAIT_TXE
    MY_SPI->DR = data1;

    WAIT_TXE
    MY_SPI->DR = data2;
  }

  WAIT_BSY
}

void MySpi::fastTransmitWordsArray( u16 * data, u16 size )
{
  if ( is_8bit_mode )
  {
    while ( size-- )
    {
      register u16 k = *data++;
      TRANSMIT_WORD_AS_2_BYTES( k );
    }
  } else
  {
    while ( size-- )
    {
      WAIT_TXE
      MY_SPI->DR = *data++;
    }
  }

  WAIT_BSY
}

void MySpi::fastTransmitOneWordAsArray( u16 data, u16 size )
{
  if ( is_8bit_mode )
  {
    while ( size-- )
    {
      TRANSMIT_WORD_AS_2_BYTES( data );
    }
  } else
  {
    while ( size-- )
    {
      WAIT_TXE
      MY_SPI->DR = data;
    }
  }

  WAIT_BSY
}


void MySpi::sendCommand( u8 command )
{
  setCommandMode();
  fastTransmitByte( command );
}

void MySpi::sendDataByte( u8 data )
{
  setCommandMode();
  fastTransmitByte( data );
}

void MySpi::sendDataArray(
    u16 data_sz,
    u8 data[]
    )
{
  setDataMode();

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
      *((__IO u8 *)&MY_SPI->DR) = *p++;
    }
    WAIT_BSY

    //HAL_SPI_Transmit( spi_hal, data, data_sz, __SPI_MAX_DELAY__ );
    break;
  }
}

void MySpi::sendData2Words(
    u16 data1,
    u16 data2
    )
{
  setDataMode();
  fastTransmit2Words( data1, data2 );
}

void MySpi::sendAndReceive(
    u16 data_sz,
    u8 tx_data[],
    u8 rx_data[]
    )
{
  HAL_SPI_TransmitReceive( spi_hal, tx_data, rx_data, data_sz, __SPI_MAX_DELAY__ );
}

void MySpi::sendCommandAnd2WordsOfData(
    u8 command,
    u16 data1,
    u16 data2
    )
{
  sendCommand( command );
  sendData2Words( data1, data2 );
}

#endif // USE_SPI

