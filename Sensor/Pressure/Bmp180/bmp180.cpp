#include "bmp180.h"
#include "bmp180_consts.h"
#include "Dbg/dbg.h"
#include <math.h>


Bmp180::Bmp180( I2C_HandleTypeDef * i2c_hal )
  : i2c ( i2c_hal )
  , device_address ( BMP180_I2C_DEVICE_ADDRESS << 1 )

  , is_valid ( false )
{
}

Bmp180::~Bmp180()
{
}

bool Bmp180::detect()
{
  u8 id = 0;
  if ( !i2c.readByte( device_address, 0xd0, id ) )
  {
    logg( "Bmp180::detect()   could not read id" );
    return false;
  }

  logg( "Bmp180::detect()   id %u", id );

  is_valid = (id == 0x55);
  return is_valid;
}

void Bmp180::init()
{
  if ( !is_valid )
    return;

  readCalibrationData();
}

void Bmp180::readCalibrationData()
{
  u8 buf[22] = {0};

  i2c.readBytes( device_address, (u8)Bmp180_Register::Calibration0, buf, 22 );

  AC1 = ((buf[ 0] << 8) | buf[ 1]);
  AC2 = ((buf[ 2] << 8) | buf[ 3]);
  AC3 = ((buf[ 4] << 8) | buf[ 5]);
  AC4 = ((buf[ 6] << 8) | buf[ 7]);
  AC5 = ((buf[ 8] << 8) | buf[ 9]);
  AC6 = ((buf[10] << 8) | buf[11]);

  B1  = ((buf[12] << 8) | buf[13]);
  B2  = ((buf[14] << 8) | buf[15]);
  MB  = ((buf[16] << 8) | buf[17]);
  MC  = ((buf[18] << 8) | buf[19]);
  MD  = ((buf[20] << 8) | buf[21]);
}

u32 pow2( u8 power )
{
  return 1 << power;
}

u16 Bmp180::readTemperatureUncompensated()
{
  i2c.writeByte( device_address, (u8)Bmp180_Register::MeasurementCtrl, 0x2e ); // fixed single OversamplingSetting
  HAL_Delay( 5 );  // wait 4.5 ms

  //u16 res = 0u;
  //i2c.readWord( device_address, 0xf6, res );
  //return res;

  u8 buf[2];
  i2c.readTwoBytes( device_address, (u8)Bmp180_Register::OutMsb, buf );
  return (buf[0] << 8) | buf[1];

  //u8 Temp_RAW[2] = {0};
  //HAL_I2C_Mem_Write(BMP180_I2C, BMP180_ADDRESS, 0xF4, 1, &data, 1, 1000);
  //HAL_I2C_Mem_Read(BMP180_I2C, BMP180_ADDRESS, 0xF6, 1, Temp_RAW, 2, 1000);
  //return ((Temp_RAW[0]<<8) + Temp_RAW[1]);
}

float Bmp180::readTemperature()
{
  if ( !is_valid )
    return 0.0f;

  temperature_raw = readTemperatureUncompensated();
  i32 X1 = (temperature_raw - AC6) * (AC5 / pow2(15));
  i32 X2 = (MC * pow2(11)) / (X1 + MD);
  i32 B5 = X1 + X2;

  i32 res = (B5 + 8) / pow2(4);
  return (float)res / 10.0f;
}

u32 Bmp180::readPressureUncompensated( OversamplingSetting oversampling_setting )
{
  u8 data = 0x34 + (((u8)oversampling_setting) << 6);

  //HAL_I2C_Mem_Write(BMP180_I2C, BMP180_ADDRESS, 0xF4, 1, &data, 1, 1000);
  i2c.writeByte( device_address, (u8)Bmp180_Register::MeasurementCtrl, data );

  u8 delay = 0;
  switch ( oversampling_setting )
  {
  case OversamplingSetting::Single:   delay =  5;   break;
  case OversamplingSetting::Mult_2:   delay =  8;   break;
  case OversamplingSetting::Mult_4:   delay = 14;   break;
  case OversamplingSetting::Mult_8:   delay = 26;   break;
  }
  HAL_Delay( delay );

  u8 buf[3] = {0};
  i2c.readBytes( device_address, (u8)Bmp180_Register::OutMsb, buf, 3 );
  //HAL_I2C_Mem_Read( BMP180_I2C, BMP180_ADDRESS, 0xF6, 1, buf, 3, 1000 );

  u32 res =
        (buf[0] << 16)
      | (buf[1] << 8)
      |  buf[2];

  return res >> (8 - (u8)oversampling_setting);
}


u32 Bmp180::readPressure( OversamplingSetting oversampling_setting )
{
  if ( !is_valid )
    return 0ul;

  u32 pressure = readPressureUncompensated( oversampling_setting );

  i32 X1 = (temperature_raw - AC6) * (AC5 / pow2(15));
  i32 X2 = (MC * pow2(11)) / (X1 + MD);
  i32 B5 = X1 + X2;
  i32 B6 = B5 - 4000;

  X1 = (B2 * (B6 * B6 / pow2(12))) / pow2(11);
  X2 = AC2 * B6 / pow2(11);
  i32 X3 = X1 + X2;

  i32 B3 = (((AC1 * 4 + X3) << (u8)oversampling_setting) + 2) / 4;

  X1 = AC3 * B6 / pow2(13);
  X2 = (B1 * (B6 * B6 / (pow2(12)))) / pow2(16);

  X3 = ((X1 + X2) + 2) / pow2(2);

  u32 B4 = AC4 * (u32)(X3 + 32768) / pow2(15);
  u32 B7 = (pressure - B3) * (50000 >> (u8)oversampling_setting);

  pressure = (B7 < 0x80000000)
    ? (B7 * 2) / B4
    : (B7 / B4) * 2;

  X1 = (pressure / pow2(8)) * (pressure / pow2(8));
  X1 = (X1 * 3038) / pow2(16);
  X2 = (-7357 * pressure) / pow2(16);

  pressure = pressure + (X1 + X2 + 3791) / pow2(4);

  return pressure;
}


float Bmp180::calculateAltitude( u32 pressure )
{
  if ( !is_valid )
    return -1.0f;

  const float ATM_PRESSURE = 101325.0f; // Pa
  float p = pressure / ATM_PRESSURE;

  return 44330.0f * (1.0f - pow( p, 0.19029495718f ));
}


