#pragma once

#include "Connection/MyI2c/my_i2c.h"
//#include "Config/the_lib_config.hpp"

#if defined(USE_VL53L0) || defined(USE_VL53L1)

class Vl53lx_Base
{
private:
  MyI2c i2c;

protected:
  i32 lastMeasurementCm;
  bool lastMeasurementIsNew;
  bool isInitialized;
  bool isResponding;

public:
  Vl53lx_Base( I2C_HandleTypeDef * i2c_hal, u8 device_address );
  ~Vl53lx_Base();
};

#endif // defined(USE_VL53L0) || defined(USE_VL53L1)
