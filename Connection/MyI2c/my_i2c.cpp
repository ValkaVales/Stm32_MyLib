#include <Common/types.h>
#include <Common/common.h>
#include "Dbg/dbg.h"
#include "my_i2c.h"
#include "Display/LcdAndTouch/lcd_common_commands.h" // just for the I2C address


#ifdef USE_I2C

#define MY_I2C i2c_hal->Instance
#define I2C_LCD_ADDR  (SSD1306_I2C_ADDRESS << 1)

//#define DEBUG_MY_I2C
//#define DEBUG_WRITE_BITS_TO_BYTE


const u32 MY_I2C_DELAY = 3000;//HAL_MAX_DELAY;


MyI2c::MyI2c( I2C_HandleTypeDef * i2c_hal )
  : i2c_hal   ( i2c_hal )
{
  enableI2c_ifNotEnabled();
}

MyI2c::~MyI2c()
{
}

void MyI2c::enableI2c_ifNotEnabled()
{
  // Check if the I2C is already enabled
  if ((MY_I2C->CR1 & I2C_CR1_PE) != I2C_CR1_PE)
  {
    // Enable I2C peripheral
    MY_I2C->CR1 |= I2C_CR1_PE;
    HAL_Delay( 100 );
  }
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
  //HAL_StatusTypeDef ret =
  HAL_I2C_Mem_Write( i2c_hal, I2C_LCD_ADDR, 0x00, 1, &command, 1, MY_I2C_DELAY );
  //logg( "MyI2c::sendLcdCommand( command %u )   ret %u", command, ret );
}

void MyI2c::sendDataArrayToLcd( u16 data_sz, u8 data[] )
{
  HAL_I2C_Mem_Write( i2c_hal, I2C_LCD_ADDR, 0x40, 1, data, data_sz, MY_I2C_DELAY );
}

// --------------------------------------------------------------------------------- Read commands
bool MyI2c::readBytes( u8 device_address, u8 mem_address, u8 * data, u8 len )
{
  HAL_StatusTypeDef ret = HAL_I2C_Mem_Read( i2c_hal, device_address, mem_address, 1, data, len, MY_I2C_DELAY );
  //logg( "MyI2c::readBytes( dev %u, mem %u,  len %u )   ret %u   data[0] %u   data[1] %u   data[2] %u   data[3] %u", device_address, mem_address, len,  ret,  data[0], data[1], data[2], data[3] );
  return ret == HAL_OK;
}

bool MyI2c::readWords( u8 device_address, u8 mem_address, u16 * data, u8 len )
{
  HAL_StatusTypeDef ret = HAL_I2C_Mem_Read( i2c_hal, device_address, mem_address, 1, (u8*)data, 2*len, MY_I2C_DELAY );
  return ret == HAL_OK;
}

bool MyI2c::readByte( u8 device_address, u8 mem_address, u8 & data )
{
  HAL_StatusTypeDef ret = HAL_I2C_Mem_Read( i2c_hal, device_address, mem_address, 1, &data, 1, MY_I2C_DELAY );
  return ret == HAL_OK;
}

bool MyI2c::readWord( u8 device_address, u8 mem_address, u16 & data )
{
  //HAL_StatusTypeDef ret = HAL_I2C_Mem_Read( i2c_hal, device_address, mem_address, 1, (u8*)&data, 2, MY_I2C_DELAY );
  return myMemRead( device_address, mem_address, (u8*)&data, 2, MY_I2C_DELAY );
}

bool MyI2c::readTwoBytes( u8 device_address, u8 mem_address, u8 * data )
{
  //HAL_StatusTypeDef ret = HAL_I2C_Mem_Read( i2c_hal, device_address, mem_address, 1, data, 2, MY_I2C_DELAY );
  return myMemRead( device_address, mem_address, data, 2, MY_I2C_DELAY );
  //logg( "MyI2c::readTwoBytes( dev %u, mem %u )   ret %u   data[0] %u   data[1] %u", device_address, mem_address,  ret,  data[0], data[1] );
}

u8 MyI2c::readByteSimple( u8 device_address, u8 mem_address )
{
  u8 data;
#ifdef DEBUG_MY_I2C
  HAL_StatusTypeDef ret =
#endif
  HAL_I2C_Mem_Read( i2c_hal, device_address, mem_address, 1, &data, 1, MY_I2C_DELAY );

#ifdef DEBUG_MY_I2C
  //if ( ret != HAL_OK )
  //  logg( "MyI2c::readByteSimple( device_address %u, mem_address %u )   ret %d", device_address, mem_address, ret );
#endif
  return data;
}

u16 MyI2c::readWordSimple( u8 device_address, u8 mem_address )
{
  u16 data;
  //HAL_StatusTypeDef ret = HAL_I2C_Mem_Read( i2c_hal, device_address, mem_address, 1, (u8*)&data, 2, MY_I2C_DELAY );
  myMemRead( device_address, mem_address, (u8*)&data, 2, MY_I2C_DELAY );

  //logg( "myMemRead( mem_address %u )  ret %d  data %u", mem_address, ret, data );

/*
  HAL_StatusTypeDef ret = HAL_I2C_Master_Transmit( i2c_hal, device_address, &mem_address, 1, MY_I2C_DELAY );
  logg( "HAL_I2C_Master_Transmit()  ret %d", ret );

  ret = HAL_I2C_Master_Receive( i2c_hal, device_address, (u8*)&data, 2, MY_I2C_DELAY );
  logg( "HAL_I2C_Master_Receive()  ret %d", ret );
*/
  return data;
}

/*
TODO
uint16_t readReg16(busDevice_t * busDev, u8 reg)
{
  u8 bytes[2];
  isResponding = busReadBuf(busDev, reg, bytes, 2);
  return ((uint16_t)bytes[0] << 8) |
         ((uint16_t)bytes[1] << 0);
}

void writeReg16(busDevice_t * busDev, u8 reg, uint16_t value)
{
    u8 bytes[2];
    bytes[0] = (value >> 8) & 0xff;
    bytes[1] = (value >> 0) & 0xff;
    isResponding = busWriteBuf(busDev, reg, bytes, 2);
}

*/
// --------------------------------------------------------------------------------- Write commands
bool MyI2c::writeBytes( u8 device_address, u8 mem_address, u8 * data, u8 len )
{
  HAL_StatusTypeDef ret = HAL_I2C_Mem_Write( i2c_hal, device_address, mem_address, 1, data, len, MY_I2C_DELAY );
  //logg( "MyI2c::writeBytes( device_address %u, mem_address %u, len %u )   ret %d", device_address, mem_address, len, ret );
  return ret == HAL_OK;
}

bool MyI2c::writeWords( u8 device_address, u8 mem_address, u16 * data, u8 len )
{
  HAL_StatusTypeDef ret = HAL_I2C_Mem_Write( i2c_hal, device_address, mem_address, 1, (u8*)data, 2*len, MY_I2C_DELAY );
  return ret == HAL_OK;
}

bool MyI2c::writeByte( u8 device_address, u8 mem_address, u8 data )
{
  HAL_StatusTypeDef ret = HAL_I2C_Mem_Write( i2c_hal, device_address, mem_address, 1, &data, 1, MY_I2C_DELAY );
  //if ( ret != HAL_OK )
  //  logg( "MyI2c::writeByte()   ret %d", ret );
  return ret == HAL_OK;
}

bool MyI2c::writeWord( u8 device_address, u8 mem_address, u16 data )
{
  HAL_StatusTypeDef ret = HAL_I2C_Mem_Write( i2c_hal, device_address, mem_address, 1, (u8*)&data, 2, MY_I2C_DELAY );
  return ret == HAL_OK;
}

bool MyI2c::writeTwoBytes( u8 device_address, u8 mem_address, u8 * data )
{
  HAL_StatusTypeDef ret = HAL_I2C_Mem_Write( i2c_hal, device_address, mem_address, 1, data, 2, MY_I2C_DELAY );
  //logg( "MyI2c::writeTwoBytes( dev %u, mem %u,  data[0] %u   data[1] %u )   ret %u", device_address, mem_address,  data[0], data[1],  ret );
  return ret == HAL_OK;
}

bool MyI2c::writeU32( u8 device_address, u8 mem_address, u32 data )
{
  u8 bytes[4];
  bytes[0] = (data >> 24) & 0xff;
  bytes[1] = (data >> 16) & 0xff;
  bytes[2] = (data >>  8) & 0xff;
  bytes[3] = (data >>  0) & 0xff;

  return writeBytes( device_address, mem_address, bytes, 4 );
}

// --------------------------------------------------------------------------------- Bit Read commands
bool MyI2c::readBitFromByte( u8 device_address, u8 mem_address, u8 bit_idx )
{
  u8 data = readByteSimple( device_address, mem_address );
  u8 bit_mask = 1u << bit_idx;
  return (data & bit_mask);
}

bool MyI2c::readBitFromWord( u8 device_address, u8 mem_address, u8 bit_idx )
{
  u16 data = readWordSimple( device_address, mem_address );
  u16 bit_mask = 1u << bit_idx;
  return (data & bit_mask);
}

u8 MyI2c::readBitsFromByte( u8 device_address, u8 mem_address, i8 start_bit_idx, u8 len )
{
  u8 data = readByteSimple( device_address, mem_address );
  u8 mask = ((1 << len) - 1) << (start_bit_idx - len + 1);
  data &= mask;
  data >>= (start_bit_idx - len + 1);

  //logg( "MyI2c::readBitsFromByte( dev %u, mem %u,  %u, %u )   mask %u   data %d", device_address, mem_address, start_bit_idx, len,  mask, data );
  return data;
}

u16 MyI2c::readBitsFromWord( u8 device_address, u8 mem_address, i8 start_bit_idx, u8 len )
{
  u16 data = readWordSimple( device_address, mem_address );
  u16 mask = ((1 << len) - 1) << (start_bit_idx - len + 1);
  data &= mask;
  data >>= (start_bit_idx - len + 1);
  return data;
}

// --------------------------------------------------------------------------------- Bit Change commands
bool MyI2c::writeBitToByte( u8 device_address, u8 mem_address, u8 bit_idx, bool value )
{
  u8 data = readByteSimple( device_address, mem_address );
  u8 mask = 1u << bit_idx;

#ifdef DEBUG_WRITE_BITS_TO_BYTE
  u8 was_data = data;
#endif

  if ( value )
    data |= mask;
  else
    data &= ~mask;

  bool res = writeByte( device_address, mem_address, data );

#ifdef DEBUG_WRITE_BITS_TO_BYTE
  u8 new_data = readByteSimple( device_address, mem_address );

  logg( "MyI2c::writeBitToByte( dev %x, mem %x,  bit %u,  value %s )   was_data %u   mask %u   data %d   new_data %d   res %s",
      device_address, mem_address, bit_idx, B2STR(value), was_data, mask, data, new_data, B2STR(res) );
#endif

  return res;
}

bool MyI2c::writeBitToWord( u8 device_address, u8 mem_address, u8 bit_idx, bool value )
{
  u16 data = readWordSimple( device_address, mem_address );
  u16 mask = 1u << bit_idx;
  if ( value )
    data |= mask;
  else
    data &= ~mask;
  writeWord( device_address, mem_address, data );

  return true; // TODO!
}

bool MyI2c::writeBitsToByte( u8 device_address, u8 mem_address, i8 start_bit_idx, u8 len, u8 value )
{
  u8 data = readByteSimple( device_address, mem_address );
  u8 mask = ((1 << len) - 1) << (start_bit_idx - len + 1);

#ifdef DEBUG_WRITE_BITS_TO_BYTE
  u8 was_data = data;
#endif

  value <<= (start_bit_idx - len + 1);
  value &= mask;
  data &= ~(mask);
  data |= value;

  bool res = writeByte( device_address, mem_address, data );

#ifdef DEBUG_WRITE_BITS_TO_BYTE
  u8 new_data = readByteSimple( device_address, mem_address );

  logg( "MyI2c::writeBitsToByte( dev %x, mem %x,  bits: %u, %u,  value %u )   was_data %u   mask %u   data %d   new_data %d    res %s",
      device_address, mem_address, start_bit_idx, len, value, was_data, mask, data, new_data, B2STR(res) );
#endif

  return res;
}

bool MyI2c::writeBitsToWord( u8 device_address, u8 mem_address, i8 start_bit_idx, u8 len, u16 value )
{
  u16 data = readWordSimple( device_address, mem_address );
  u16 mask = ((1 << len) - 1) << (start_bit_idx - len + 1);
  value <<= (start_bit_idx - len + 1);
  value &= mask;
  data &= ~(mask);
  data |= value;
  writeWord( device_address, mem_address, data );

  return true; // TODO!
}

// --------------------------------------------------------------------------------- Direct commands, without mem_address
bool MyI2c::writeBytes( u8 device_address, u8 * data, u8 len )
{
  HAL_StatusTypeDef ret = HAL_I2C_Master_Transmit( i2c_hal, device_address, data, len, MY_I2C_DELAY );
  //logg( "MyI2c::writeBytes( device_address %u, len %u )   ret %d", device_address, len, ret );
  return ret == HAL_OK;
}

bool MyI2c::readBytes( u8 device_address, u8 * data, u8 len )
{
  HAL_StatusTypeDef ret = HAL_I2C_Master_Receive( i2c_hal, device_address, data, len, MY_I2C_DELAY );
  //logg( "MyI2c::readBytes( device_address %u, len %u )   ret %d", device_address, len, ret );
  return ret == HAL_OK;
}

#endif // USE_I2C
