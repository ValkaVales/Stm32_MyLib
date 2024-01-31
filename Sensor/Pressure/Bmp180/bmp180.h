#pragma once

#include "main.h"
#include "Connection/MyI2c/my_i2c.h"
#include "Config/the_lib_config.hpp"
#include "bmp180_enums.h"


class Bmp180
{
private:
  MyI2c i2c;
  u8 device_address;

  bool is_valid;

  // Defines according to the datsheet
  i16 AC1 = 0;
  i16 AC2 = 0;
  i16 AC3 = 0;

  u16 AC4 = 0;
  u16 AC5 = 0;
  u16 AC6 = 0;

  i16 B1 = 0;
  i16 B2 = 0;

  i16 MB = 0;
  i16 MC = 0;
  i16 MD = 0;

  //
  i32 temperature_raw;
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
  void init();

  float readTemperature();
  u32   readPressure( OversamplingSetting oversampling_setting );

  float calculateAltitude( u32 pressure );

private:
  void readCalibrationData();

  u16 readTemperatureUncompensated();
  u32 readPressureUncompensated( OversamplingSetting oversampling_setting );
};
