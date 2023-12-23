#pragma once

#include "Connection/MyI2c/my_i2c.h"
//#include "Config/the_lib_config.hpp"

#if defined(USE_VL53L0) || defined(USE_VL53L1)

class Vl53lx_Base
{
private:
  MyI2c i2c;
  u8 device_address;

protected:
  i32 lastMeasurementCm;
  bool lastMeasurementIsNew;
  bool isInitialized;
  bool isResponding;

public:
  Vl53lx_Base( I2C_HandleTypeDef * i2c_hal, u8 device_address );
  ~Vl53lx_Base();

protected:
  // delegates to MyI2c:
  // read methods
  u8   readByte   ( u8 mem_address );
  u16  readWord   ( u8 mem_address );
  void readBytes  ( u8 mem_address, u8  * data, u8 len );

  // write methods
  void writeByte  ( u8 mem_address, u8   data );
  void writeWord  ( u8 mem_address, u16  data );
  void writeU32   ( u8 mem_address, u32  data );
  void writeBytes ( u8 mem_address, u8  * data, u8 len );
};

#endif // defined(USE_VL53L0) || defined(USE_VL53L1)
