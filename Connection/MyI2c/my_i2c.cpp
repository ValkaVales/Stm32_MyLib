#include "my_i2c.h"


#ifdef USE_I2C

#define I2C_ADDR (0x3C << 1)


MyI2c::MyI2c( I2C_HandleTypeDef * i2c_hal )
  : i2c_hal   ( i2c_hal )
{
}

MyI2c::~MyI2c()
{
}

void MyI2c::setSpeedFast() {}
void MyI2c::setSpeedSlow() {}

void MyI2c::waitForDMAtransmit()
{
#ifdef USE_DISPLAY_I2C_DMA
  while ( HAL_DMA_STATE_BUSY == HAL_DMA_GetState( i2c_hal->hdmatx ) )
    ;
#endif
}

#ifdef USE_DISPLAY_I2C_DMA
void MyI2c::flushDataBufferUsingDMA( u8 * data, u16 size )
{
  data[0] = 0x40;

  HAL_I2C_Master_Transmit_DMA( i2c_hal, I2C_ADDR, data, size );
}
#endif

void MyI2c::fastTransmitWordsArray( u16 * data, u16 size )
{
  sendDataArray( size * 2, (u8*)data );
}

void MyI2c::fastTransmitOneWordAsArray( u16 data, u16 size )
{
  // TODO:
  // (used for filled rects only)
}

//
void MyI2c::sendCommand( u8 command )
{
  HAL_I2C_Mem_Write( i2c_hal, I2C_ADDR, 0x00, 1, &command, 1, HAL_MAX_DELAY );
}

void MyI2c::sendDataArray( u16 data_sz, u8 data[] )
{
  HAL_I2C_Mem_Write( i2c_hal, I2C_ADDR, 0x40, 1, data, data_sz, HAL_MAX_DELAY );
}

void MyI2c::sendAndReceive(
    u16 data_sz,
    u8 tx_data[],
    u8 rx_data[]
    )
{
}

void MyI2c::sendDataWord( u16 data )
{
}

void MyI2c::sendData2Words(
    u16 data1,
    u16 data2
    )
{
}

void MyI2c::sendCommandAnd2WordsOfData(
    u8 command,
    u16 data1,
    u16 data2
    )
{
}

#endif // USE_I2C
