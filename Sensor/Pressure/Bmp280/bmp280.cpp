#include "bmp280.h"
#include "Common/common.h"
#include "Dbg/dbg.h"
#include <math.h>


#ifdef USE_BMP280

Bmp280::Bmp280( I2C_HandleTypeDef * i2c_hal )
  : i2c ( i2c_hal, BMP280_I2C_ADDRESS_1 )

  , is_valid  ( false )
  , id        ( 0 )

  , mode          ( Bmp280_Mode::Normal )
  , filter        ( Bmp280_Filter::Filter_16 )
  , standby_time  ( Bmp280_StandbyTime::Time_05 )

  , oversampling_pressure     ( Bmp280_Oversampling::Mult_16 )
  , oversampling_temperature  ( Bmp280_Oversampling::Mult_2 )
#ifdef BME280
  , oversampling_humidity     ( Bmp280_Oversampling::Single )
#endif

  , dig_T1 ( 0ul )
  , dig_T2 ( 0L )
  , dig_T3 ( 0L )

  , dig_P1 ( 0ul )
  , dig_P2 ( 0L )
  , dig_P3 ( 0L )
  , dig_P4 ( 0L )
  , dig_P5 ( 0L )
  , dig_P6 ( 0L )
  , dig_P7 ( 0L )
  , dig_P8 ( 0L )
  , dig_P9 ( 0L )

  , fine_temp ( 0L )
  , cur_temperature ( 0.0f )
{
}

Bmp280::~Bmp280()
{
}


bool Bmp280::readCalibrationData()
{
  logg( "Bmp280::readCalibrationData()" );

  u8 buf[24];
  if ( !i2c.readBytes( (u8)Bmp280_Register::Calibration0, buf, 24 ) )
  {
    logg( "buf reading error" );
    return false;
  }

  dig_T1 = (((u16)buf[ 1]) << 8) | buf[ 0];
  dig_T2 = (((i16)buf[ 3]) << 8) | buf[ 2];
  dig_T3 = (((i16)buf[ 5]) << 8) | buf[ 4];

  dig_P1 = (((u16)buf[ 7]) << 8) | buf[ 6];
  dig_P2 = (((i16)buf[ 9]) << 8) | buf[ 8];
  dig_P3 = (((i16)buf[11]) << 8) | buf[10];
  dig_P4 = (((i16)buf[13]) << 8) | buf[12];
  dig_P5 = (((i16)buf[15]) << 8) | buf[14];
  dig_P6 = (((i16)buf[17]) << 8) | buf[16];
  dig_P7 = (((i16)buf[19]) << 8) | buf[18];
  dig_P8 = (((i16)buf[21]) << 8) | buf[20];
  dig_P9 = (((i16)buf[23]) << 8) | buf[22];

  logg( "dig_T1 %u   dig_T2 %d   dig_T3 %d", dig_T1, dig_T2, dig_T3 );
  logg( "dig_P1 %u   dig_P2 %d   dig_P3 %d   dig_P4 %d   dig_P5 %d   dig_P6 %d   dig_P7 %d   dig_P8 %d   dig_P9 %d", dig_P1, dig_P2, dig_P3, dig_P4, dig_P5, dig_P6, dig_P7, dig_P8, dig_P9 );
/*
  if ( !i2c.readWord( 0x88, dig_T1 ) ) { logg( "  01 err" );  return false;  }
  if ( !i2c.readI16 ( 0x8a, dig_T2 ) ) { logg( "  02 err" );  return false;  }
  if ( !i2c.readI16 ( 0x8c, dig_T3 ) ) { logg( "  03 err" );  return false;  }
  if ( !i2c.readWord( 0x8e, dig_P1 ) ) { logg( "  04 err" );  return false;  }
  if ( !i2c.readI16 ( 0x90, dig_P2 ) ) { logg( "  05 err" );  return false;  }
  if ( !i2c.readI16 ( 0x92, dig_P3 ) ) { logg( "  06 err" );  return false;  }
  if ( !i2c.readI16 ( 0x94, dig_P4 ) ) { logg( "  07 err" );  return false;  }
  if ( !i2c.readI16 ( 0x96, dig_P5 ) ) { logg( "  08 err" );  return false;  }
  if ( !i2c.readI16 ( 0x98, dig_P6 ) ) { logg( "  09 err" );  return false;  }
  if ( !i2c.readI16 ( 0x9a, dig_P7 ) ) { logg( "  10 err" );  return false;  }
  if ( !i2c.readI16 ( 0x9c, dig_P8 ) ) { logg( "  11 err" );  return false;  }
  if ( !i2c.readI16 ( 0x9e, dig_P9 ) ) { logg( "  12 err" );  return false;  }
*/
  return true;
}

#ifdef BME280
bool Bmp280::readHumidityCalibrationData()
{
  u16 h4, h5;
/*
  // TODO
  u8 buf[24];
  if ( !i2c.readBytes( 0x88, buf, 24 ) )
  {
    logg( "buf reading error" );
    return false;
  }

  dig_H1 = (((u16)buf[ 1]) << 8) | buf[ 0];
  dig_H2 = (((i16)buf[ 3]) << 8) | buf[ 2];
...
*/
  if ( !i2c.readByte( 0xa1, dig_H1 ) ) return false;
  if ( !i2c.readI16 ( 0xe1, dig_H2 ) ) return false;
  if ( !i2c.readByte( 0xe3, dig_H3 ) ) return false;
  if ( !i2c.readWord( 0xe4, h4     ) ) return false;
  if ( !i2c.readWord( 0xe5, h5     ) ) return false;
  if ( !i2c.readI8  ( 0xe7, dig_H6 ) ) return false;

  dig_H4 = (h4 & 0x00ff) << 4 | (h4 & 0x0f00) >> 8;
  dig_H5 = h5 >> 4;

  return true;
}
#endif

bool Bmp280::detect()
{
  u8 id = 0;
  if ( !i2c.readByte( (u8)Bmp280_Register::ChipId, id ) )
  {
    logg( "Bmp280::detect()   could not read id" );
    return false;
  }

  logg( "Bmp280::detect()   id %u", id );

  is_valid = (id == BMP280_CHIP_ID) || (id == BME280_CHIP_ID);
  return is_valid;
}

bool Bmp280::init()
{
  logg( "Bmp280::init()" );

  if ( !is_valid )
    return false;
/*
  // Soft reset.
  if ( !i2c.writeByte( (u8)Bmp280_Register::SoftReset, BMP280_RESET_VALUE) )
  {
    logg( "Reseting error" );
    return false;
  }
*/
  HAL_Delay( 3 );

  // Wait until finished copying over the NVP data.
  while ( true )
  {
    u8 status = 0;
    if ( !i2c.readByte( (u8)Bmp280_Register::Status, status ) )
    {
      logg( "Status reading error" );
      return false;
    }

    logg( "   bmp280 status %u", status );

    if ( (status & (u8)Bmp280_DeviceState::NvmUpdating) == 0 )
      break;
  }

  if ( !readCalibrationData() )
  {
    logg( "Calibration data reading error" );
    return false;
  }

#ifdef BME280
  if ( useHumidity() && !readHumidityCalibrationData() )
  {
    logg( "Humidity calibration data reading error" );
    return false;
  }
#endif

  u8 config = ((u8)standby_time << 5) | ((u8)filter << 2);
  logg( "   config 0x%x", config );

  if ( !i2c.writeByte( (u8)Bmp280_Register::Config, config ) )
  {
    logg( "Config writing error" );
    return false;
  }

  if ( mode == Bmp280_Mode::Forced )
    mode = Bmp280_Mode::Sleep;  // initial mode for forced is sleep

#ifdef BME280
  if ( useHumidity() )
  {
    // Write crtl hum reg first, only active after write to BMP280_REG_CTRL.
    u8 ctrl_hum = oversampling_humidity;

    if ( !i2c.writeByte( (u8)Bmp280_Register::HumidityCtrl, ctrl_hum ) )
      return false;
  }
#endif

  u8 ctrl =
        ((u8)oversampling_temperature << 5)
      | ((u8)oversampling_pressure << 2)
      | ((u8)mode);

  logg( "   ctrl   0x%x", ctrl );

  if ( !i2c.writeByte( (u8)Bmp280_Register::MeasurementCtrl, ctrl ) )
  {
    logg( "Ctrl writing error" );
    return false;
  }

  is_valid = true;
  logg( "Bmp280::init()  SUCCESS" );

  HAL_Delay( 100 ); // TODO: check
  return true;
}

bool Bmp280::forceMeasurement()
{
  u8 ctrl = 0;
  if ( !i2c.readByte( (u8)Bmp280_Register::MeasurementCtrl, ctrl ) )
    return false;

  ctrl &= ~0b11;  // clear two lower bits
  ctrl |= (u8)Bmp280_Mode::Forced;

  return i2c.writeByte( (u8)Bmp280_Register::MeasurementCtrl, ctrl );
}

bool Bmp280::isMeasuring()
{
  u8 status = 0;

  if ( !i2c.readByte( (u8)Bmp280_Register::Status, status ) )
    return false;

  //logg( "Bmp280::isMeasuring()   status %u", status );
  return (status & (u8)Bmp280_DeviceState::Measuring);
}

// Returns value in degrees Celsius.
i32 Bmp280::compensateTemperature( i32 adc_temp )
{
  i32 var1 = ((((adc_temp >> 3) - ((i32) dig_T1 << 1))) * (i32) dig_T2) >> 11;
  i32 var2 = (((((adc_temp >> 4) - (i32) dig_T1)
      * ((adc_temp >> 4) - (i32) dig_T1)) >> 12)
      * (i32) dig_T3) >> 14;

  fine_temp = var1 + var2;
  //logg( "Bmp280::compensateTemperature( adc_temp %ld )   var1 %ld   var2 %ld   fine_temp %ld", adc_temp, var1, var2, fine_temp );
  return (fine_temp * 5 + 128) >> 8;
}

// Returns value in Pa, 24 integer bits and 8 fractional bits.
u32 Bmp280::compensatePressure( i32 adc_press )
{
  i64 var1 = (i64) fine_temp - 128000;
  i64 var2 = var1 * var1 * (i64) dig_P6;

  var2 = var2 + ((var1 * (i64) dig_P5) << 17);
  var2 = var2 + (((i64) dig_P4) << 35);

  var1 = ((var1 * var1 * (i64) dig_P3) >> 8) + ((var1 * (i64) dig_P2) << 12);
  var1 = (((i64) 1 << 47) + var1) * ((i64) dig_P1) >> 33;

  if ( var1 == 0 )
  {
    logg( "compensatePressure()  var1 is zero!" );
    return 0;  // avoid exception caused by division by zero
  }

  i64 p = 1048576 - adc_press;
  p = (((p << 31) - var2) * 3125) / var1;

  var1 = ((i64) dig_P9 * (p >> 13) * (p >> 13)) >> 25;
  var2 = ((i64) dig_P8 * p) >> 19;

  p = ((p + var1 + var2) >> 8) + ((i64) dig_P7 << 4);
  return p;
}

#ifdef BME280
// Returns value in Pa, 24 integer bits and 8 fractional bits.
u32 Bmp280::compensateHumidity( i32 adc_hum )
{
  i32 v_x1_u32r = fine_temp - (i32) 76800;

  v_x1_u32r = ((((adc_hum << 14) - ((i32) dig_H4 << 20)
      - ((i32) dig_H5 * v_x1_u32r)) + (i32) 16384) >> 15)
      * (((((((v_x1_u32r * (i32) dig_H6) >> 10)
          * (((v_x1_u32r * (i32) dig_H3) >> 11)
              + (i32) 32768)) >> 10) + (i32) 2097152)
          * (i32) dig_H2 + 8192) >> 14);

  v_x1_u32r = v_x1_u32r
      - (((((v_x1_u32r >> 15) * (v_x1_u32r >> 15)) >> 7)
          * (i32) dig_H1) >> 4);

  v_x1_u32r = v_x1_u32r < 0 ? 0 : v_x1_u32r;
  v_x1_u32r = v_x1_u32r > 419430400 ? 419430400 : v_x1_u32r;

  return v_x1_u32r >> 12;
}
#endif

bool Bmp280::readTemperatureToLong( i32 &temperature )
{
  if ( !is_valid )
    return false;

  // Read 3 bytes in one sequence
  u8 data[3];

  // read Temperature
  if ( !i2c.readBytes( (u8)Bmp280_Register::TemperatureMsb, data, 3 ) )
    return false;

  //for ( u8 i = 0; i < 3; ++i )
  //  logg( "  buf[%u]  %u", i, data[i] );

  i32 adc_temp = (((i32)data[0]) << 12) | (((i32)data[1]) << 4) | (data[2] >> 4);

  //logg( "Bmp280::readTemperatureToLong()   adc_temp %ld", adc_temp );

  fine_temp = 0L;
  temperature = compensateTemperature( adc_temp );
  return true;
}

bool Bmp280::readPressureToLong( u32 &pressure )
{
  if ( !is_valid )
    return false;

  // Read 3 bytes in one sequence
  u8 data[3];

  // read Pressure
  if ( !i2c.readBytes( (u8)Bmp280_Register::PressureMsb, data, 3 ) )
    return false;

  //for ( u8 i = 0; i < 3; ++i )
  //  logg( "buf[%u]  %u", i, data[i] );

  i32 adc_pressure = (((i32)data[0]) << 12) | (((i32)data[1]) << 4) | (data[2] >> 4);

  //logg( "                       adc_pressure %ld", adc_pressure );
  //logg( "Bmp280::readToLong()   adc_pressure %ld   adc_temp %ld", adc_pressure, adc_temp );

  //
  pressure = compensatePressure( adc_pressure );
  return true;
}

#ifdef BME280
bool Bmp280::readHumidityToLong( u32 &humidity )
{
  if ( !is_valid )
    return false;

  u8 data[2];

  // read Humidity
  if ( !i2c.readBytes( (u8)Bmp280_Register::HumidityMsb, data, 2 ) )
    return false;

  i32 adc_humidity = data[0] << 8 | data[1];

  humidity = compensateHumidity( adc_humidity );
  return true;
}
#endif

float Bmp280::readTemperature()
{
  //logg( "Bmp280::readTemperature()  is_valid %s", B2STR(is_valid) );
  if ( !is_valid )
    return 0.0f;

  i32 fixed_temperature = 0L;
  if ( !readTemperatureToLong( fixed_temperature ) )
    return cur_temperature;

  cur_temperature = (float)fixed_temperature / 100.0f;
  //logg( "fixed_temperature %ld   cur_temperature %0.4f", fixed_temperature, cur_temperature );
  return cur_temperature;
}

float Bmp280::readPressure()
{
  if ( !is_valid )
    return 0.0f;

  u32 fixed_pressure = 0ul;
  if ( !readPressureToLong( fixed_pressure ) )
    return 0.0f;

  float pressure = (float)fixed_pressure / 256.0f;
  return pressure;
}

#ifdef BME280
float Bmp280::readHumidity()
{
  if ( !is_valid )
    return 0.0f;

  if ( !useHumidity() )
    return 0.0f;

  u32 fixed_humidity = 0ul;
  if ( !readHumidityToLong( fixed_humidity ) )
    return 0.0f;

  float humidity = (float)fixed_humidity / 1024.0f;
  return humidity;
}
#endif

float Bmp280::calcAltitude( float pressure )
{
  const float SEA_LEVEL_PRESSURE = 101325.0f;// / 256.0f; // TODO: check
  float p = pressure / SEA_LEVEL_PRESSURE;

  return 44330.0f * (1.0f - pow( p, 0.19029495718f ));
}

float Bmp280::waterBoilingPoint( float pressure )
{
  float d = log(pressure / 6.1078f);

  // Magnus formula
  return (234.175f * d) / (17.08085f - d);
}

#endif // USE_BMP280
