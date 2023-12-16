#pragma once

#include "Connection/MyI2c/my_i2c.h"


//#ifdef USE_INA226

class Ina226
{
private:
  MyI2c i2c;

  u8 device_address;

public:
  Ina226( I2C_HandleTypeDef * i2c_hal );
  ~Ina226();

  float voltage();
  float current();
  float power();

  void setConfig( u16 data );
  u16 getConfig();

  u16 getShuntVoltage();
  u16 getVoltage();
  u16 getPower();
  u16 getCurrent();

  u16 getManufactoryID();
  u16 getDieID();

  void setCalibration( u16 data );
  u16 getCalibration();

  void setMaskEnable( u16 data );
  u16 getMaskEnable();

  void setAlertLimit( u16 data );
  u16 getAlertLimit();
};

