#pragma once

#include "Config/the_lib_config.hpp" // second include... TODO
#include "../Common/vl53lx_base.h"

#ifdef USE_VL53L0

#include "vl53l0_enums_and_structs.h"


class Vl53l0 : public Vl53lx_Base
{
private:
  u8 stopVariable = 0;

  u32 measurementTimingBudgetUs;
  u32 timeoutStartMs;
  u32 timeoutValueMs;

  VL53L0_MeasurementSteps measSteps;

public:
  Vl53l0( I2C_HandleTypeDef * i2c_hal );
  ~Vl53l0();

  void init();
  void update();

  i32 getDistance();

  bool  setSignalRateLimit( float limit_Mcps );
  float getSignalRateLimit();

  bool  performSingleRefCalibration( u8 vhv_init_byte );

  void  getSequenceStepEnables  ( VL53L0_SequenceStepEnables * enables );
  void  getSequenceStepTimeouts ( VL53L0_SequenceStepEnables const * enables, VL53L0_SequenceStepTimeouts * timeouts );

  bool  setMeasurementTimingBudget( u32 budget_us );
  u32   getMeasurementTimingBudget();

  u8    getVcselPulsePeriod( VL53L0_VcselPeriodType type );
  bool  setVcselPulsePeriod( VL53L0_VcselPeriodType type, u8 period_pclks );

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
