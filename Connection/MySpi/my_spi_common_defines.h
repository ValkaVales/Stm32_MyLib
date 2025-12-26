#pragma once


//#define MY_SPI_DEBUG
#define __SPI_MAX_DELAY__         HAL_MAX_DELAY

#define MY_SPI spi_hal->Instance


#ifdef H7_SPI_SUPPORT
#define CS chipSelect()
#define CR chipRelease()
#else
#define CS ((void)0)
#define CR ((void)0)
#endif


// ---------------------------------------------------------------------------------------
#ifndef USE_SLOW_HAL_SPI

#ifdef H7_SPI_SUPPORT
#define WAIT_TXE  while ( !(MY_SPI->SR & SPI_SR_TXP) ) {}
//while (!__HAL_SPI_GET_FLAG(spi_hal, SPI_FLAG_TXP)) {}

#define WAIT_BSY  while ( !(MY_SPI->SR & SPI_SR_EOT) ) {}
//while ( __HAL_SPI_GET_FLAG( spi_hal, SPI_FLAG_EOT ) ) {} // TODO!!! CHECK this

#define TRANSMIT_BYTE( data) *((__IO u8 *)&MY_SPI->TXDR) = data
#define TRANSMIT_BYTE1(data) *((__IO u8 *)&MY_SPI->TXDR) = (u8) (data)
#define TRANSMIT_BYTE2(data) *((__IO u8 *)&MY_SPI->TXDR) = (u8)((data) >> 8)

#define TRANSMIT_WORD(data) MY_SPI->TXDR = data

//#define RECEIVE_BYTE() ((u8)MY_SPI->RXDR)
#else // H7_SPI_SUPPORT
#define WAIT_TXE  while ( !(MY_SPI->SR & SPI_FLAG_TXE) ) {}
#define WAIT_BSY  while (   MY_SPI->SR & SPI_FLAG_BSY  ) {}

#define TRANSMIT_BYTE( data) *((__IO u8 *)&MY_SPI->DR) = data
#define TRANSMIT_BYTE1(data) *((__IO u8 *)&MY_SPI->DR) = (u8) (data)
#define TRANSMIT_BYTE2(data) *((__IO u8 *)&MY_SPI->DR) = (u8)((data) >> 8)

#define TRANSMIT_WORD(data) MY_SPI->DR = data
#endif // H7_SPI_SUPPORT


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

