#pragma once

#include "main.h"
#include "Connection/MyI2c/my_i2c.h"
#include "Config/the_lib_config.hpp"
#include "bmp280_enums.h"
#include "bmp280_consts.h"


class Bmp280
{
private:
  MyI2c i2c;
  u8 device_address;

  bool is_valid;
  u8 id;

  //
  BMP280_Mode mode;
  BMP280_Filter filter;
  BMP280_StandbyTime standby;

  BMP280_Oversampling oversampling_pressure;
  BMP280_Oversampling oversampling_temperature;
  BMP280_Oversampling oversampling_humidity;

  // Calibration values
  u16 dig_T1;
  i16 dig_T2;
  i16 dig_T3;
  u16 dig_P1;
  i16 dig_P2;
  i16 dig_P3;
  i16 dig_P4;
  i16 dig_P5;
  i16 dig_P6;
  i16 dig_P7;
  i16 dig_P8;
  i16 dig_P9;

  // Humidity compensation for BME280
  u8  dig_H1;
  i16 dig_H2;
  u8  dig_H3;
  i16 dig_H4;
  i16 dig_H5;
  i8  dig_H6;

public:
  Bmp280( I2C_HandleTypeDef * i2c_hal );
  ~Bmp280();

  bool init();

  bool forceMeasurement();
  bool isMeasuring();

  bool readToLong ( i32   &temperature, u32   &pressure, u32   &humidity );
  bool readToFloat( float &temperature, float &pressure, float &humidity );

private:
  inline bool useHumidity() const { return (id == BME280_CHIP_ID); }

  bool readWord ( u8 addr, u16 &data ) { return i2c.readWord ( device_address, addr, data ); }
  bool readI16  ( u8 addr, i16 &data ) { return i2c.readI16  ( device_address, addr, data ); }
  bool readByte ( u8 addr, u8  &data ) { return i2c.readByte ( device_address, addr, data ); }
  bool readI8   ( u8 addr, i8  &data ) { return i2c.readI8   ( device_address, addr, data ); }
  bool writeByte( u8 addr, u8   data ) { return i2c.writeByte( device_address, addr, data ); }
  bool readBytes( u8 addr, u8 * data, u8 len ) { return i2c.readBytes( device_address, addr, data, len ); }

  bool readCalibrationData();
  bool readHumidityCalibrationData();

  i32 compensateTemperature ( i32 adc_temp  , i32 &fine_temp );
  u32 compensatePressure    ( i32 adc_press , i32 fine_temp );
  u32 compensateHumidity    ( i32 adc_hum   , i32 fine_temp );
};

