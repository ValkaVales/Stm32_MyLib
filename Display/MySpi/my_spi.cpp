#include "my_spi.h"
//#include "Dbg/dbg.h"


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
  while ( HAL_DMA_STATE_BUSY == HAL_DMA_GetState( spi_hal->hdmatx ) )
    ;
}

void MySpi::slowTransmitByte( u8 data )
{
  HAL_SPI_Transmit( spi_hal, &data, 1, __SPI_MAX_DELAY__ );
}

void MySpi::slowTransmitWord( u16 data )
{
  HAL_SPI_Transmit( spi_hal, (u8*)&data, 2, __SPI_MAX_DELAY__ );
}


#define WAIT_TXE  while ( !((MY_SPI->SR) & SPI_FLAG_TXE) ) {}
#define WAIT_BSY  while (   (MY_SPI->SR) & SPI_FLAG_BSY  ) {}

void MySpi::enableSpiIfNotEnabled()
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
  WAIT_TXE
  *((__IO u8 *)&MY_SPI->DR) = data;
  WAIT_BSY
}

void MySpi::fastTransmitWord( u16 data )
{
  WAIT_TXE
  MY_SPI->DR = data;
  WAIT_BSY
}

void MySpi::fastTransmit2Words( u16 data1, u16 data2 )
{
  WAIT_TXE
  MY_SPI->DR = data1;

  WAIT_TXE
  MY_SPI->DR = data2;

  WAIT_BSY
}

void MySpi::fastTransmitWordsArray( u16 * data, u16 size )
{
  while ( size-- )
  {
    WAIT_TXE
    MY_SPI->DR = *data++;
  }

  WAIT_BSY
}

void MySpi::fastTransmitOneWordAsArray( u16 data, u16 size )
{
  while ( size-- )
  {
    WAIT_TXE
    MY_SPI->DR = data;
  }

  WAIT_BSY
}


void MySpi::sendCommand(
    u8 command
    )
{
  setCommandMode();
  fastTransmitByte( command );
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
    HAL_SPI_Transmit( spi_hal, data, data_sz, __SPI_MAX_DELAY__ );
    break;
  }
}

void MySpi::sendData2Words(
    u16 data1,
    u16 data2
    )
{
  setDataMode();
  //!!!fastTransmit2Words( data1, data2 );
  slowTransmitWord( data1 );
  slowTransmitWord( data2 );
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

