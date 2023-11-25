#include <Common/types.h>
#include "my_i2c.h"


#ifdef USE_I2C

#define I2C_LCD_ADDR (0x3C << 1)


MyI2c::MyI2c( I2C_HandleTypeDef * i2c_hal )
  : i2c_hal   ( i2c_hal )
{
}

MyI2c::~MyI2c()
{
}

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

  HAL_I2C_Master_Transmit_DMA( i2c_hal, I2C_LCD_ADDR, data, size );
}
#endif
/*
void MyI2c::fastTransmitWordsArray( u16 * data, u16 size )
{
  sendDataArray( size * 2, (u8*)data );
}

void MyI2c::fastTransmitOneWordAsArray( u16 data, u16 size )
{
  // TODO:
  // (used for filled rects only)
}
*/
// --------------------------------------------------------------------------------- LCD commands
void MyI2c::sendLcdCommand( u8 command )
{
  // laterTODO: use non-blocking mode - HAL_I2C_Mem_Write_IT
  HAL_I2C_Mem_Write( i2c_hal, I2C_LCD_ADDR, 0x00, 1, &command, 1, HAL_MAX_DELAY );
}

void MyI2c::sendDataArrayToLcd( u16 data_sz, u8 data[] )
{
  HAL_I2C_Mem_Write( i2c_hal, I2C_LCD_ADDR, 0x40, 1, data, data_sz, HAL_MAX_DELAY );
}

// --------------------------------------------------------------------------------- Read commands
void MyI2c::readBytes( u8 device_address, u8 mem_address, u8 len, u8 * data )
{
  HAL_I2C_Mem_Read( i2c_hal, device_address, mem_address, 1, data, len, HAL_MAX_DELAY );
}

void MyI2c::readWords( u8 device_address, u8 mem_address, u8 len, u16 * data )
{
  HAL_I2C_Mem_Read( i2c_hal, device_address, mem_address, 1, (u8*)data, 2*len, HAL_MAX_DELAY );
}

u8 MyI2c::readByte( u8 device_address, u8 mem_address )
{
  u8 data;
  HAL_I2C_Mem_Read( i2c_hal, device_address, mem_address, 1, &data, 1, HAL_MAX_DELAY );
  return data;
}

u16 MyI2c::readWord( u8 device_address, u8 mem_address )
{
  u16 data;
  HAL_I2C_Mem_Read( i2c_hal, device_address, mem_address, 1, (u8*)&data, 2, HAL_MAX_DELAY );
  return data;
}

// --------------------------------------------------------------------------------- Write commands
void MyI2c::writeBytes( u8 device_address, u8 mem_address, u8 len, u8 * data )
{
  HAL_I2C_Mem_Write( i2c_hal, device_address, mem_address, 1, data, len, HAL_MAX_DELAY );
}

void MyI2c::writeWords( u8 device_address, u8 mem_address, u8 len, u16 * data )
{
  HAL_I2C_Mem_Write( i2c_hal, device_address, mem_address, 1, (u8*)data, 2*len, HAL_MAX_DELAY );
}

void MyI2c::writeByte( u8 device_address, u8 mem_address, u8 data )
{
  HAL_I2C_Mem_Write( i2c_hal, device_address, mem_address, 1, &data, 1, HAL_MAX_DELAY );
}

void MyI2c::writeWord( u8 device_address, u8 mem_address, u16 data )
{
  HAL_I2C_Mem_Write( i2c_hal, device_address, mem_address, 1, (u8*)&data, 2, HAL_MAX_DELAY );
}

// --------------------------------------------------------------------------------- Bit Read commands
bool MyI2c::readBitFromByte( u8 device_address, u8 mem_address, u8 bit_idx )
{
  u8 data = readByte( device_address, mem_address );
  u8 bit_mask = 1u << bit_idx;
  return (data & bit_mask);
}

bool MyI2c::readBitFromWord( u8 device_address, u8 mem_address, u8 bit_idx )
{
  u16 data = readWord( device_address, mem_address );
  u16 bit_mask = 1u << bit_idx;
  return (data & bit_mask);
}

u8 MyI2c::readBitsFromByte( u8 device_address, u8 mem_address, i8 start_bit_idx, u8 len )
{
  u8 data = readByte( device_address, mem_address );
  u8 mask = ((1 << len) - 1) << (start_bit_idx - len + 1);
  data &= mask;
  data >>= (start_bit_idx - len + 1);
  return data;
}

u16 MyI2c::readBitsFromWord( u8 device_address, u8 mem_address, i8 start_bit_idx, u8 len )
{
  u16 data = readWord( device_address, mem_address );
  u16 mask = ((1 << len) - 1) << (start_bit_idx - len + 1);
  data &= mask;
  data >>= (start_bit_idx - len + 1);
  return data;
}

// --------------------------------------------------------------------------------- Bit Change commands
void MyI2c::writeBitToByte( u8 device_address, u8 mem_address, u8 bit_idx, bool value )
{
  u8 data = readByte( device_address, mem_address );
  u8 mask = 1u << bit_idx;
  if ( value )
    data |= mask;
  else
    data &= ~mask;
  writeByte( device_address, mem_address, data );
}

void MyI2c::writeBitToWord( u8 device_address, u8 mem_address, u8 bit_idx, bool value )
{
  u16 data = readWord( device_address, mem_address );
  u16 mask = 1u << bit_idx;
  if ( value )
    data |= mask;
  else
    data &= ~mask;
  writeWord( device_address, mem_address, data );
}

void MyI2c::writeBitsToByte( u8 device_address, u8 mem_address, i8 start_bit_idx, u8 len, u8 value )
{
  u8 data = readByte( device_address, mem_address );
  u8 mask = ((1 << len) - 1) << (start_bit_idx - len + 1);
  value <<= (start_bit_idx - len + 1);
  value &= mask;
  data &= ~(mask);
  data |= data;
  writeByte( device_address, mem_address, data );
}

void MyI2c::writeBitsToWord( u8 device_address, u8 mem_address, i8 start_bit_idx, u8 len, u16 value )
{
  u16 data = readWord( device_address, mem_address );
  u16 mask = ((1 << len) - 1) << (start_bit_idx - len + 1);
  value <<= (start_bit_idx - len + 1);
  value &= mask;
  data &= ~(mask);
  data |= data;
  writeWord( device_address, mem_address, data );
}

#endif // USE_I2C
