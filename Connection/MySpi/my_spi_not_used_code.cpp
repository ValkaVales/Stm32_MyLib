#include "my_spi.h"
#include "my_spi_common_defines.h"

#ifdef USE_SPI

/*
void MySpi::setSpeedFast()
{
  // TODO: based on STM32G4, which is clocked at 164MHz. support other chips.
//#ifdef H7_SPI_SUPPORT
//#else
  MODIFY_REG( MY_SPI->CR1, SPI_CR1_BR, SPI_BAUDRATEPRESCALER_4 ); // 8 or 4
//#endif
}
void MySpi::setSpeedSlow() // was used for TouchScreen input (doesn't work with slow SPI)
{
  // TODO: based on STM32G4, which is clocked at 164..170MHz. support other chips.
//#ifdef H7_SPI_SUPPORT
//#else
  MODIFY_REG( MY_SPI->CR1, SPI_CR1_BR, SPI_BAUDRATEPRESCALER_128 );
//#endif
}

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

#endif // USE_SPI
