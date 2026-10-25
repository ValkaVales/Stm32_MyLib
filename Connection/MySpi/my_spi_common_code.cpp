#include "my_spi.h"
#include "my_spi_common_defines.h"

#ifdef USE_SPI


MySpi::MySpi(
    SPI_HandleTypeDef * spi_hal,
    SpiPorts & spi_ports
    )

  : spi_hal   ( spi_hal )
  , spi_ports ( spi_ports )
  , eot_guard_cycles ( 0ul )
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

  initEotGuard();
}

MySpi::~MySpi()
{
}


void MySpi::initEotGuard()
{
  const u32 ker_hz = HAL_RCCEx_GetPeriphCLKFreq( RCC_PERIPHCLK_SPI123 ); // SPI 1, 2, 3
  const u32 mbr    = (spi_hal->Instance->CFG1 & SPI_CFG1_MBR) >> SPI_CFG1_MBR_Pos;
  const u32 sck_hz = ker_hz >> (mbr + 1);                                // divider 2^(MBR+1)
  eot_guard_cycles = 2u * ((SystemCoreClock + sck_hz - 1u) / sck_hz);    // 2 periods of SCK
}

void MySpi::waitEotGuard() const
{
  const u32 t0 = DWT->CYCCNT;
  while ( DWT->CYCCNT - t0 < eot_guard_cycles )
  {}
}

void MySpi::transmitDMA( u8 const * buf, u16 size_in_bytes )
{
  //logg( "MySpi::transmitDMA( size_in_bytes %d )", size_in_bytes );

  //uint32_t a = (uint32_t)buf & ~31u;
  //SCB_CleanDCache_by_Addr((uint32_t*)a, size_in_bytes + ((uint32_t)buf - a));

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

  //!!WAIT_NOT_BSY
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


// ----------------------------------------------------------------------------------------------------
#ifndef USE_SLOW_HAL_SPI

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


#endif // USE_SPI
