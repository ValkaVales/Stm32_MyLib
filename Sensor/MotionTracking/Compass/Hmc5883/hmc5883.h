#pragma once

#include "Connection/MyI2c/my_i2c.h"
#include "Config/the_lib_config.hpp"

// Magnetometer (Compass)

#ifdef USE_HMC5883

class Hmc5883
{
private:
  MyI2c i2c;

  u8 device_address;

public:
  Hmc5883( I2C_HandleTypeDef * i2c_hal );
  ~Hmc5883();

  bool detect();
  bool init();
  bool read( i16 * data );
};

#endif // USE_HMC5883
