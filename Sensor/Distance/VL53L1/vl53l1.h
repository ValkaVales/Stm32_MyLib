#pragma once

#include "main.h"
#include "Connection/MyI2c/my_i2c.h"
#include "Config/the_lib_config.hpp"

#ifdef USE_VL53L1

#include "vl53l1_enums_and_structs.h"


class Vl53l1
{
private:
  MyI2c i2c;
  u8 device_address;

  u8 _I2CBuffer[256];

  i32 lastMeasurementCm;
  bool lastMeasurementIsNew;
  bool isInitialized;
  bool isResponding;

public:
  Vl53l1( I2C_HandleTypeDef * i2c_hal );
  ~Vl53l1();

private:
  bool deviceDetect();
  i32 getDistance();

  void init();
  void update();
  ErrType sensorInit();

  ErrType clearInterrupt();

  ErrType getInterruptPolarity( u8 *interrupt_polarity );

  ErrType startRanging();
  ErrType stopRanging();

  ErrType checkForDataReady( u8 *is_data_ready );

  ErrType setTimingBudgetInMs( u16 timing_budget_ms );
  ErrType getTimingBudgetInMs( u16 *timing_budget_ms );

  ErrType setDistanceMode( u16 DM );
  ErrType getDistanceMode( u16 *DM );

  ErrType setInterMeasurementInMs( u32 inter_measurement_ms );
  ErrType getDistance( u16 *distance );

  // ErrType getSignalRate( u16 *signal );
  // ErrType getSpadNb( u16 *spNb );

private:
  ErrType writeBytes( u16 index, u8 *data, u32 count );
  ErrType writeByte ( u16 index, u8 data );
  ErrType writeWord ( u16 index, u16 data );
  ErrType writeU32  ( u16 index, u32 data );

  ErrType readBytes ( u16 index, u8 *data, u32 count );
  ErrType readByte  ( u16 index, u8 *data );
  ErrType readWord  ( u16 index, u16 *data );
  ErrType readU32   ( u16 index, u32 *data );

  ErrType updateByte( u16 index, u8 and_data, u8 or_data );
};

#endif // USE_VL53L1
