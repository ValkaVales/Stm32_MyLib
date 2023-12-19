#pragma once

#include "Common/types.h"
#include "Config/the_lib_config.hpp"

#ifdef USE_VL53L0

#include "vl53l0_enums_and_structs.h"


class Vl53l0
{
private:
  i32 lastMeasurementCm = RANGEFINDER_OUT_OF_RANGE;
  bool lastMeasurementIsNew = false;
  u8 stopVariable = 0;    // StopVariable field of VL53L0X_DevData_t structure in ST's API
  bool isInitialized = false;
  bool isResponding = true;
  u32 measurementTimingBudgetUs;
  u32 timeoutStartMs = 0;
  u32 timeoutValueMs = 0;
  measurementSteps measSteps = MEASUREMENT_START;

public:
  Vl53l0_RangeFinder();
  ~Vl53l0_RangeFinder();

  void init();
  void update();

  i32 getDistance();

  bool  setSignalRateLimit( float limit_Mcps );
  float getSignalRateLimit();

  bool  performSingleRefCalibration( u8 vhv_init_byte );

  void  getSequenceStepEnables  ( sequenceStepEnables * enables );
  void  getSequenceStepTimeouts ( sequenceStepEnables const * enables, sequenceStepTimeouts * timeouts );

  bool  setMeasurementTimingBudget( u32 budget_us );
  u32   getMeasurementTimingBudget();

  u8    getVcselPulsePeriod( vcselPeriodType type );
  bool  setVcselPulsePeriod( vcselPeriodType type, u8 period_pclks );

  bool  getSpadInfo( u8 * count, bool * type_is_aperture );


private:
  bool deviceDetect();

  void update_inSingleMeasurementMode();
  void update_inContinuosMeasurementMode();

  static u32 timeoutMclksToMicroseconds( u32 timeout_period_mclks, u8 vcsel_period_pclks );
  static u32 timeoutMicrosecondsToMclks( u32 timeout_period_us, u8 vcsel_period_pclks );

  static u32 decodeTimeout( u16 reg_val );
  static u16 encodeTimeout( u32 timeout_mclks );

};

#endif // USE_VL53L0
