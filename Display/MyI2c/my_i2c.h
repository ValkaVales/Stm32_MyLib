#pragma once

#include "i2c_ports.h"


#ifdef USE_I2C

class MyI2c
{
private:
  I2C_HandleTypeDef * i2c_hal;
  I2cPorts & i2c_ports;

public:
  MyI2c(
      I2C_HandleTypeDef * i2c_hal,
      I2cPorts & i2c_ports
      );
  ~MyI2c();
};

#endif // USE_I2C
