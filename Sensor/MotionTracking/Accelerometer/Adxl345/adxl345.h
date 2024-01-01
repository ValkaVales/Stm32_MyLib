#pragma once

#include "Connection/MyI2c/my_i2c.h"


#ifdef USE_ADXL345

class Adxl345
{
private:
  u8 device_address;

  bool use_fifo_to_filter_data; // This does not work for some reason, always set to false
  u8 samples_count;

  MyI2c i2c;

public:
  Adxl345( I2C_HandleTypeDef * i2c_hal, bool use_fifo_to_filter_data = false );

  bool detect();
  void init();
  bool read( i16 * data );

  inline u8 samplesCount() const { return samples_count; }
};

#endif // USE_ADXL345
