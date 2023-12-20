#pragma once

#include "main.h"
#include "Common/types.h"
#include "Config/the_lib_config.hpp"

#ifdef USE_VL53L1

#include "vl53l1_enums_and_structs.h"


class Vl53l1
{
private:
  u8 _I2CBuffer[256];

  i32 lastMeasurementCm;
  bool lastMeasurementIsNew;
  bool isInitialized;
  bool isResponding;

public:
  Vl53l1();
  ~Vl53l1();

private:
  bool deviceDetect();
  i32 getDistance();

  void init();
  void update();
  ErrType sensorInit();

  ErrType clearInterrupt();

  ErrType getInterruptPolarity( u8 *pInterruptPolarity );

  ErrType startRanging();
  ErrType stopRanging();

  ErrType checkForDataReady( u8 *isDataReady );

  ErrType setTimingBudgetInMs( u16 TimingBudgetInMs );
  ErrType getTimingBudgetInMs( u16 *pTimingBudget );

  ErrType setDistanceMode( u16 DM );
  ErrType getDistanceMode( u16 *DM );

  ErrType setInterMeasurementInMs( u32 InterMeasMs );
  ErrType getDistance( u16 *distance );

  // ErrType getSignalRate( u16 *signal );
  // ErrType getSpadNb( u16 *spNb );

private:
  ErrType writeBytes( u16 index, u8 *pdata, u32 count );
  ErrType writeByte ( u16 index, u8 data );
  ErrType writeWord ( u16 index, u16 data );
  ErrType writeU32  ( u16 index, u32 data );

  ErrType readBytes ( u16 index, u8 *pdata, u32 count );
  ErrType readByte  ( u16 index, u8 *data );
  ErrType readWord  ( u16 index, u16 *data );
  ErrType readU32   ( u16 index, u32 *data );

  ErrType updateByte( u16 index, u8 and_data, u8 or_data );
};

#endif // USE_VL53L1
