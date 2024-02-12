#pragma once

#include "main.h"
#include "Connection/MyI2c/my_i2c.h"
#include "Config/the_lib_config.hpp"
#include "bmp180_enums.h"


#ifdef USE_BMP180

class Bmp180
{
private:
  MyI2c i2c;

  bool is_valid;

  // Calibration values
  i16 ac1;
  i16 ac2;
  i16 ac3;

  u16 ac4;
  u16 ac5;
  u16 ac6;

  i16 b1;
  i16 b2;

  i16 mb;
  i16 mc;
  i16 md;

  // temp values
  Bmp180_OversamplingSetting cur_oversampling_setting;
  i32 b5;

  //
  //i32 UT = 0;
  //i16 oss = 0;
  //i32 UP = 0;
  //i32 X1 = 0;
  //i32 X2 = 0;
  //i32 X3 = 0;
  //i32 B3 = 0;
  //i32 B5 = 0;

  //u32 B4 = 0;
  //i32 B6 = 0;
  //u32 B7 = 0;

public:
  Bmp180( I2C_HandleTypeDef * i2c_hal );
  ~Bmp180();

  bool detect();
  bool init();

  u32 startReadingTemperature(); // returns required delay in microseconds
  u32 startReadingPressure( Bmp180_OversamplingSetting oversampling_setting ); // returns required delay in microseconds

  u16 readTemperatureUncompensated();
  u32 readPressureUncompensated();

  float calcCompensatedTemperature( i32 temperature_uncompensated );
  u32 calcCompensatedPressure( u32 pressure_uncompensated );

  float calculateAltitude( u32 pressure );

private:
  bool readCalibrationData();
};

#endif // USE_BMP180
