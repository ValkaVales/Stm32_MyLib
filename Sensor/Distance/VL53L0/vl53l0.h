#pragma once


#include "vl53l0_enums_and_structs.h"


class Vl53l0_RangeFinder
{
private:
  int32_t lastMeasurementCm = RANGEFINDER_OUT_OF_RANGE;
  bool lastMeasurementIsNew = false;
  uint8_t stopVariable = 0;    // StopVariable field of VL53L0X_DevData_t structure in ST's API
  bool isInitialized = false;
  bool isResponding = true;
  uint32_t measurementTimingBudgetUs;
  timeMs_t timeoutStartMs = 0;
  timeMs_t timeoutValueMs = 0;
  measurementSteps_e measSteps = MEASUREMENT_START;

public:
  Vl53l0_RangeFinder();
  ~Vl53l0_RangeFinder();


private:
  bool deviceDetect();

};
