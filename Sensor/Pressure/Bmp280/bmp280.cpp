#include "bmp280.h"


Bmp280::Bmp280( I2C_HandleTypeDef * i2c_hal )
  : i2c ( i2c_hal )
  , device_address ( BMP280_I2C_ADDRESS_1 )

  , is_valid ( false )

  , mode    ( BMP280_MODE_NORMAL )
  : filter  ( BMP280_FILTER_OFF )
  : standby ( BMP280_STANDBY_250 )

  : oversampling_pressure     ( BMP280_STANDARD )
  : oversampling_temperature  ( BMP280_STANDARD )
  : oversampling_humidity     ( BMP280_STANDARD )
{
}

Bmp280::~Bmp280()
{
}


void Bmp280::init()
{
}

bool readU16( u8 addr, u16 &value )
{
  u8 rx_buf[2];

  if ( HAL_OK != HAL_I2C_Mem_Read( i2c, device_address, addr, 1, rx_buf, 2, 5000 ) )
    return false;

  value = ((u16)rx_buf[1] << 8) | (u16)rx_buf[0]);
  return true;
}

bool readI16( u8 addr, i16 &value )
{
  return readU16( addr, (u16&)value );
}

bool readByte( u8 addr, u8 &value )
{
  return HAL_OK == HAL_I2C_Mem_Read( i2c, device_address, addr, 1, &value, 1, 5000 )
}

bool readI8( u8 addr, i8 &value )
{
  return readByte( addr, (u8&)value );
}

bool readBytes( u8 addr, u8 &value, u8 len )
{
  return HAL_OK == HAL_I2C_Mem_Read( i2c, device_address, addr, 1, &value, len, 5000 )
}

bool writeByte( u8 addr, u8 value )
{
  return HAL_OK == HAL_I2C_Mem_Write( i2c, device_address, addr, 1, &value, 1, 10000 );
}

bool readCalibrationData()
{
  return readU16( 0x88, dig_T1 )
      && readI16( 0x8a, dig_T2 )
      && readI16( 0x8c, dig_T3 )

      && readU16( 0x8e, dig_P1 )
      && readI16( 0x90, dig_P2 )
      && readI16( 0x92, dig_P3 )
      && readI16( 0x94, dig_P4 )
      && readI16( 0x96, dig_P5 )
      && readI16( 0x98, dig_P6 )
      && readI16( 0x9a, dig_P7 )
      && readI16( 0x9c, dig_P8 )
      && readI16( 0x9e, dig_P9 )
      ;
}

bool readHumidityCalibrationData()
{
  u16 h4, h5;

  if ( !readByte( 0xa1, dig_H1 ) ) return false;
  if ( !readI16 ( 0xe1, dig_H2 ) ) return false;
  if ( !readByte( 0xe3, dig_H3 ) ) return false;
  if ( !readU16 ( 0xe4, h4     ) ) return false;
  if ( !readU16 ( 0xe5, h5     ) ) return false;
  if ( !readI8  ( 0xe7, dig_H6 ) ) return false;

  dig_H4 = (h4 & 0x00ff) << 4 | (h4 & 0x0f00) >> 8;
  dig_H5 = h5 >> 4;

  return true;
}

bool Bmp280::init()
{
  logg( "Bmp280::init()" );
  if ( !readByte( BMP280_REG_ID, id ) )
    return false;

  if ( id != BMP280_CHIP_ID && id != BME280_CHIP_ID )
  {
    logg( "Incorrect chip ID  %d", id );
    return false;
  }

  // Soft reset.
  if ( !writeByte( BMP280_REG_RESET, BMP280_RESET_VALUE) )
  {
    logg( "Reseting error" );
    return false;
  }

  // Wait until finished copying over the NVP data.
  while ( true )
  {
    u8 status = 0;
    if ( !readByte( BMP280_REG_STATUS, status ) )
    {
      logg( "Status reading error" );
      return false;
    }

    if ( (status & 1) == 0 )
      break;
  }

  if ( !readCalibrationData() )
  {
    logg( "Calibration data reading error" );
    return false;
  }

  if ( useHumidity() && !readHumidityCalibrationData() )
  {
    logg( "Humidity calibration data reading error" );
    return false;
  }

  u8 config = (params->standby << 5) | (params->filter << 2);
  if ( !writeByte( BMP280_REG_CONFIG, config ) )
  {
    logg( "Config writing error" );
    return false;
  }

  if (params->mode == BMP280_MODE_FORCED) {
    params->mode = BMP280_MODE_SLEEP;  // initial mode for forced is sleep
  }

  u8 ctrl =
        (params->oversampling_temperature << 5)
      | (params->oversampling_pressure << 2)
      | (params->mode);

  if ( useHumidity() )
  {
    // Write crtl hum reg first, only active after write to BMP280_REG_CTRL.
    u8 ctrl_hum = params->oversampling_humidity;

    if ( !writeByte( BMP280_REG_CTRL_HUM, ctrl_hum ) )
      return false;
  }

  if ( !writeByte( BMP280_REG_CTRL, ctrl ) )
  {
    logg( "Ctrl writing error" );
    return false;
  }

  is_valid = true;
  logg( "Bmp280::init()  SUCCESS" );
  return true;
}

bool Bmp280::forceMeasurement()
{
  u8 ctrl = 0;
  if ( !readByte( BMP280_REG_CTRL, &ctrl ) )
    return false;

  ctrl &= ~0b11;  // clear two lower bits
  ctrl |= BMP280_MODE_FORCED;

  return writeByte( BMP280_REG_CTRL, ctrl );
}

bool Bmp280::isMeasuring()
{
  u8 status = 0;

  if ( !readByte( BMP280_REG_STATUS, status ) )
    return false;

  return (status & (1 << 3));
}

// Returns value in degrees Celsius.
i32 compensateTemperature( i32 adc_temp, i32 &fine_temp )
{
  i32 var1 = ((((adc_temp >> 3) - ((i32) dig_T1 << 1))) * (i32) dig_T2) >> 11;
  i32 var2 = (((((adc_temp >> 4) - (i32) dig_T1)
      * ((adc_temp >> 4) - (i32) dig_T1)) >> 12)
      * (i32) dig_T3) >> 14;

  fine_temp = var1 + var2;
  return (fine_temp * 5 + 128) >> 8;
}

// Returns value in Pa, 24 integer bits and 8 fractional bits.
u32 compensatePressure( i32 adc_press, i32 fine_temp )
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

// Returns value in Pa, 24 integer bits and 8 fractional bits.
u32 compensateHumidity( i32 adc_hum, i32 fine_temp )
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

bool Bmp280::readToLong( i32 &temperature, u32 &pressure, u32 &humidity )
{
  i32 adc_pressure = 0L;
  i32 adc_temp = 0L;
  u8 data[8];

  // Need to read in one sequence to ensure they match
  u8 size = useHumidity() ? 8 : 6;
  if ( !readBytes( 0xf7, data, size ) )
    return false;

  adc_pressure  = data[0] << 12 | data[1] << 4 | data[2] >> 4;
  adc_temp      = data[3] << 12 | data[4] << 4 | data[5] >> 4;

  i32 fine_temp;
  temperature = compensateTemperature( adc_temp, fine_temp );
  pressure = compensatePressure( adc_pressure, fine_temp );

  if ( useHumidity )
  {
    i32 adc_humidity = data[6] << 8 | data[7];
    humidity = compensateHumidity( adc_humidity, fine_temp );
  }

  return true;
}

bool Bmp280::readToFloat( float &temperature, float &pressure, float &humidity )
{
  i32 fixed_temperature = 0L;
  u32 fixed_pressure = 0ul;
  u32 fixed_humidity = 0ul;

  if ( !readFixed( fixed_temperature, fixed_pressure, fixed_humidity ) )
    return false;

  temperature = (float)fixed_temperature / 100.0f;
  pressure    = (float)fixed_pressure / 256.0f;
  humidity    = (float)fixed_humidity / 1024.0f;
  return true;
}

