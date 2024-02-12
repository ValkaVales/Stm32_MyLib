#pragma once

#include "main.h"
#include "Connection/MyI2c/my_i2c.h"
#include "Config/the_lib_config.hpp"
#include "bmp280_enums.h"
#include "bmp280_consts.h"


#ifdef USE_BMP280

class Bmp280
{
private:
  MyI2c i2c;

  bool is_valid;
  u8 id;

  //
  Bmp280_Mode         mode;
  Bmp280_Filter       filter;
  Bmp280_StandbyTime  standby_time;

  Bmp280_Oversampling oversampling_pressure;
  Bmp280_Oversampling oversampling_temperature;
#ifdef BME280
  Bmp280_Oversampling oversampling_humidity;
#endif

  // Temperature calibration values
  u16 dig_T1;
  i16 dig_T2;
  i16 dig_T3;

  // Pressure calibration values
  u16 dig_P1;
  i16 dig_P2;
  i16 dig_P3;
  i16 dig_P4;
  i16 dig_P5;
  i16 dig_P6;
  i16 dig_P7;
  i16 dig_P8;
  i16 dig_P9;

#ifdef BME280
  // Humidity compensation for BME280
  u8  dig_H1;
  i16 dig_H2;
  u8  dig_H3;
  i16 dig_H4;
  i16 dig_H5;
  i8  dig_H6;
#endif

  //
  i32 fine_temp;

public:
  Bmp280( I2C_HandleTypeDef * i2c_hal );
  ~Bmp280();

  bool detect();
  bool init();

  bool forceMeasurement();
  bool isMeasuring();

#ifdef BME280
  bool readToLong ( i32   &temperature, u32   &pressure, u32   &humidity );
  bool readToFloat( float &temperature, float &pressure, float &humidity );
#else
  bool readToLong ( i32   &temperature, u32   &pressure );
  bool readToFloat( float &temperature, float &pressure );
#endif

  static float calcAltitude     ( float pressure );
  static float waterBoilingPoint( float pressure );

private:
#ifdef BME280
  inline bool useHumidity() const { return (id == BME280_CHIP_ID); }
#endif

  bool readCalibrationData();
#ifdef BME280
  bool readHumidityCalibrationData();
#endif

  i32 compensateTemperature ( i32 adc_temp );
  u32 compensatePressure    ( i32 adc_press );
#ifdef BME280
  u32 compensateHumidity    ( i32 adc_hum );
#endif
};

#endif // USE_BMP280
