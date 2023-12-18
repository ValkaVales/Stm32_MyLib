#pragma once


#include "vl53l1_enums_and_structs.h"


class Vl53l1_RangeFinder
{
private:
  uint8_t _I2CBuffer[256];

  int32_t lastMeasurementCm = RANGEFINDER_OUT_OF_RANGE;
  bool lastMeasurementIsNew = false;
  bool isInitialized = false;
  bool isResponding = true;

public:
  Vl53l1_RangeFinder();
  ~Vl53l1_RangeFinder();

private:
  bool deviceDetect();
  static void vl53l1x_Init(rangefinderDev_t * rangefinder)

  static ErrType VL53L1X_ClearInterrupt(busDevice_t * dev)
  static ErrType VL53L1X_GetInterruptPolarity(busDevice_t * dev, uint8_t *pInterruptPolarity)
  static ErrType VL53L1X_StartRanging(busDevice_t * dev)
  static ErrType VL53L1X_StopRanging(busDevice_t * dev)
  static ErrType VL53L1X_CheckForDataReady(busDevice_t * dev, uint8_t *isDataReady)
  static ErrType VL53L1X_SetTimingBudgetInMs(busDevice_t * dev, uint16_t TimingBudgetInMs)
  ErrType VL53L1X_GetTimingBudgetInMs(busDevice_t * dev, uint16_t *pTimingBudget)
  static ErrType VL53L1X_SetDistanceMode(busDevice_t * dev, uint16_t DM)
  static ErrType VL53L1X_GetDistanceMode(busDevice_t * dev, uint16_t *DM)
  static ErrType VL53L1X_SetInterMeasurementInMs(busDevice_t * dev, uint32_t InterMeasMs)
  static ErrType VL53L1X_GetDistance(busDevice_t * dev, uint16_t *distance)
  // static ErrType VL53L1X_GetSignalRate(busDevice_t * dev, uint16_t *signal)
  // static ErrType VL53L1X_GetSpadNb(busDevice_t * dev, uint16_t *spNb)
};

