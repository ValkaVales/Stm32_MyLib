#include "adxl345.h"
#include "Dbg/dbg.h"


#ifdef USE_ADXL345

// ADXL345, Alternative address mode 0x53
#define ADXL345_ADDRESS     0x53 << 1

// Registers
#define ADXL345_BW_RATE     0x2C
#define ADXL345_POWER_CTL   0x2D
#define ADXL345_INT_ENABLE  0x2E
#define ADXL345_DATA_FORMAT 0x31
#define ADXL345_DATA_OUT    0x32
#define ADXL345_FIFO_CTL    0x38

// BW_RATE values
#define ADXL345_RATE_50     0x09
#define ADXL345_RATE_100    0x0A
#define ADXL345_RATE_200    0x0B
#define ADXL345_RATE_400    0x0C
#define ADXL345_RATE_800    0x0D
#define ADXL345_RATE_1600   0x0E
#define ADXL345_RATE_3200   0x0F

// various register values
#define ADXL345_POWER_MEAS  0x08
#define ADXL345_FULL_RANGE  0x08
#define ADXL345_RANGE_2G    0x00
#define ADXL345_RANGE_4G    0x01
#define ADXL345_RANGE_8G    0x02
#define ADXL345_RANGE_16G   0x03
#define ADXL345_FIFO_STREAM 0x80


Adxl345::Adxl345( I2C_HandleTypeDef * i2c_hal, bool use_fifo_to_filter_data )
  : use_fifo_to_filter_data ( use_fifo_to_filter_data )
  , samples_count ( 0 )
  , i2c ( i2c_hal )
{
}

bool Adxl345::detect()
{
  u8 sig = i2c.readByteSimple( ADXL345_ADDRESS, 0x00 );
  logg( "Adxl345::detect()   sig %u", sig );
  return sig == 0xE5;
}

void Adxl345::init()
{
  if ( use_fifo_to_filter_data )
  {
    u8 fifo_depth = 16;
    i2c.writeByte( ADXL345_ADDRESS, ADXL345_POWER_CTL   , ADXL345_POWER_MEAS );
    i2c.writeByte( ADXL345_ADDRESS, ADXL345_DATA_FORMAT , ADXL345_FULL_RANGE | ADXL345_RANGE_8G );
    i2c.writeByte( ADXL345_ADDRESS, ADXL345_BW_RATE     , ADXL345_RATE_400 );
    i2c.writeByte( ADXL345_ADDRESS, ADXL345_FIFO_CTL    , (fifo_depth & 0x1F) | ADXL345_FIFO_STREAM );
  } else
  {
    i2c.writeByte( ADXL345_ADDRESS, ADXL345_POWER_CTL   , ADXL345_POWER_MEAS );
    i2c.writeByte( ADXL345_ADDRESS, ADXL345_DATA_FORMAT , ADXL345_FULL_RANGE | ADXL345_RANGE_8G );
    i2c.writeByte( ADXL345_ADDRESS, ADXL345_BW_RATE     , ADXL345_RATE_400 );
  }
}


bool Adxl345::read( i16 * data )
{
  u8 buf[8];

  if ( use_fifo_to_filter_data )
  {
    i32 x = 0;
    i32 y = 0;
    i32 z = 0;

    u8 i = 0;
    u8 samples_remaining;

    const i8 MAX_SAMPLES_COUNT = 32;

    do
    {
      i++;
      if ( i >= MAX_SAMPLES_COUNT )
        break;

      if ( !i2c.readBytes( ADXL345_ADDRESS, ADXL345_DATA_OUT, buf, 8 ) )
        return false;

      x += (u16)buf[0] + ((i16)buf[1] << 8);
      y += (u16)buf[2] + ((i16)buf[3] << 8);
      z += (u16)buf[4] + ((i16)buf[5] << 8);

      samples_remaining = buf[7] & 0x7F;

    } while ( samples_remaining > 0 );

    data[0] = x / i;
    data[1] = y / i;
    data[2] = z / i;

    samples_count = i;
  } else
  {
    if ( !i2c.readBytes( ADXL345_ADDRESS, ADXL345_DATA_OUT, buf, 6 ) )
      return false;

    data[0] = (u16)buf[0] + ((i16)buf[1] << 8);
    data[1] = (u16)buf[2] + ((i16)buf[3] << 8);
    data[2] = (u16)buf[4] + ((i16)buf[5] << 8);
  }

  return true;
}

#endif // USE_ADXL345
