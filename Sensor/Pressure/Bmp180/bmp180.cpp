#include "bmp180.h"
#include "bmp180_consts.h"
#include "Dbg/dbg.h"
#include <zygo/math/common/scalar.h>
#include <math.h>


#ifdef USE_BMP180

Bmp180::Bmp180( I2C_HandleTypeDef * i2c_hal )
  : i2c ( i2c_hal, BMP180_I2C_DEVICE_ADDRESS )

  , is_valid ( false )

  , ac1 ( 0 )
  , ac2 ( 0 )
  , ac3 ( 0 )

  , ac4 ( 0u )
  , ac5 ( 0u )
  , ac6 ( 0u )

  , b1 ( 0 )
  , b2 ( 0 )

  , mb ( 0 )
  , mc ( 0 )
  , md ( 0 )

  , cur_oversampling_setting ( Bmp180_OversamplingSetting::Single )
  , b5 ( 0L )
{
}

Bmp180::~Bmp180()
{
}

bool Bmp180::detect()
{
  u8 id = 0;
  if ( !i2c.readByte( 0xd0, id ) )
  {
    logg( "Bmp180::detect()   could not read id" );
    return false;
  }

  logg( "Bmp180::detect()   id %u", id );

  is_valid = (id == 0x55);
  return is_valid;
}

bool Bmp180::init()
{
  if ( !is_valid )
    return false;

  return readCalibrationData();
}

bool Bmp180::readCalibrationData()
{
  u8 buf[22] = {0};

  if ( !i2c.readBytes( (u8)Bmp180_Register::Calibration0, buf, 22 ) )
    return false;

  ac1 = (((i16)buf[ 0] << 8) | buf[ 1]);
  ac2 = (((i16)buf[ 2] << 8) | buf[ 3]);
  ac3 = (((i16)buf[ 4] << 8) | buf[ 5]);

  ac4 = (((u16)buf[ 6] << 8) | buf[ 7]);
  ac5 = (((u16)buf[ 8] << 8) | buf[ 9]);
  ac6 = (((u16)buf[10] << 8) | buf[11]);

  b1  = (((i16)buf[12] << 8) | buf[13]);
  b2  = (((i16)buf[14] << 8) | buf[15]);

  mb  = (((i16)buf[16] << 8) | buf[17]);
  mc  = (((i16)buf[18] << 8) | buf[19]);
  md  = (((i16)buf[20] << 8) | buf[21]);

  //logg( "Bmp180::readCalibrationData()" );
  //for ( u8 i = 0; i < 22; ++i )
  //  logg( "   buf[%u]   %u", i, buf[i] );

  //logg( "ac1 %d   ac2 %d   ac3 %d    ac4 %u   ac5 %u   ac6 %u", ac1, ac2, ac3,  ac4, ac5, ac6 );
  //logg( "b1 %d   b2 %d     mb %d   mc %d   md %d", b1, b2,  mb, mc, md );

  return true;
}

/*i32 pow2( u8 power )
{
  return 1l << power;
}*/

u32 Bmp180::startReadingTemperature() // returns required delay in microseconds
{
  i2c.writeByte( (u8)Bmp180_Register::MeasurementCtrl, 0x2e ); // fixed 'Single' Bmp180_OversamplingSetting
  //HAL_Delay( 5 );  // wait 4.5 ms

  return 5000; // 4500
}

u16 Bmp180::readTemperatureUncompensated() // at least 5 ms should pass after startReadingTemperature()
{
  //u16 res = 0u;
  //i2c.readWord( 0xf6, res );
  //return res;

  u8 buf[2];
  i2c.readTwoBytes( (u8)Bmp180_Register::OutMsb, buf );
  return ((u16)buf[0] << 8) | buf[1];

  //u8 Temp_RAW[2] = {0};
  //HAL_I2C_Mem_Write(BMP180_I2C, BMP180_ADDRESS, 0xF4, 1, &data, 1, 1000);
  //HAL_I2C_Mem_Read(BMP180_I2C, BMP180_ADDRESS, 0xF6, 1, Temp_RAW, 2, 1000);
  //return ((Temp_RAW[0]<<8) + Temp_RAW[1]);
}

u32 Bmp180::startReadingPressure( Bmp180_OversamplingSetting oversampling_setting ) // returns required delay in microseconds
{
  cur_oversampling_setting = oversampling_setting;

  u8 data = 0x34 + (((u16)oversampling_setting) << 6);

  //HAL_I2C_Mem_Write(BMP180_I2C, BMP180_ADDRESS, 0xF4, 1, &data, 1, 1000);
  i2c.writeByte( (u8)Bmp180_Register::MeasurementCtrl, data );

  u32 delay = 0;
  switch ( cur_oversampling_setting )
  {
  case Bmp180_OversamplingSetting::Single:   delay =  5000;  break; // 4500
  case Bmp180_OversamplingSetting::Mult_2:   delay =  8000;  break; // 7500
  case Bmp180_OversamplingSetting::Mult_4:   delay = 14000;  break; // 13500
  case Bmp180_OversamplingSetting::Mult_8:   delay = 26000;  break; // 25500
  }
  //HAL_Delay( delay );

  return delay;
}

u32 Bmp180::readPressureUncompensated()
{
  u8 buf[3] = {0};
  i2c.readBytes( (u8)Bmp180_Register::OutMsb, buf, 3 );
  //HAL_I2C_Mem_Read( BMP180_I2C, BMP180_ADDRESS, 0xF6, 1, buf, 3, 1000 );

  u32 res =
        ((u32)buf[0] << 16)
      | ((u32)buf[1] << 8)
      |  buf[2];

  return res >> (8 - (u8)cur_oversampling_setting);
}


float Bmp180::calcCompensatedTemperature( i32 temperature_uncompensated )
{
  // calc temperature
  i32 x1 = ((temperature_uncompensated - ac6) * ac5) >> 15;
  i32 x2 = ((i32)mc << 11) / (x1 + md);
  b5 = x1 + x2;

  i32 res = (b5 + 8) >> 4;
  //logg( "Bmp180::calcCompensatedValues()   x1 %ld   x2 %ld   b5 %ld   res %ld", x1, x2, b5, res );
  return (float)res * 0.1f;
}

u32 Bmp180::calcCompensatedPressure( u32 pressure_uncompensated )
{
  u8 oss = (u8)cur_oversampling_setting;

  // calc pressure
  i32 b6 = b5 - 4000;
  i32 b6s = sqr( b6 ) >> 12;

  i32 x1 = (b2 * b6s) >> 11;
  i32 x2 = (ac2 * b6) >> 11;
  i32 x3 = x1 + x2;

  i32 b3 = (((ac1 * 4 + x3) << oss) + 2) / 4;

  //logg( "   x1 %ld   x2 %ld   x3 %ld   b3 %ld   b6 %ld   b6s %ld", x1, x2, x3, b3, b6, b6s );

  x1 = ((i32)ac3 * b6) >> 13;
  x2 = ((i32)b1 * b6s) >> 16;

  x3 = ((x1 + x2) + 2) >> 2;

  u32 b4 = (ac4 * (u32)(x3 + 32768)) >> 15;
  u32 b7 = (pressure_uncompensated - b3) * (50000 >> oss);

  //logg( "   x1 %ld   x2 %ld   x3 %ld   b4 %lu   b7 %lu", x1, x2, x3, b4, b7 );

  i32 p = (b7 < 0x80000000)
    ? (b7 * 2) / b4
    : (b7 / b4) * 2;

  x1 = sqr( p >> 8 );
  x1 = (x1 * 3038) >> 16;
  x2 = (-7357 * p) >> 16;

  return p + ((x1 + x2 + 3791) >> 4);

  //logg( "   x1 %ld   x2 %ld   p %ld   res_pressure %lu\n", x1, x2, p, res_pressure );
}


float Bmp180::calculateAltitude( u32 pressure )
{
  if ( !is_valid )
    return -1.0f;

  const float SEA_LEVEL_PRESSURE = 101325.0f; // Pa
  float p = pressure / SEA_LEVEL_PRESSURE;

  return 44330.0f * (1.0f - pow( p, 0.19029495718f ));
}

#endif // USE_BMP180
