#pragma once


enum BMP280_Mode
{
  BMP280_MODE_SLEEP   = 0,
  BMP280_MODE_FORCED  = 1, // Measurement is initiated by user
  BMP280_MODE_NORMAL  = 3  // Continuous measurement
};

enum BMP280_Filter
{
  BMP280_FILTER_OFF = 0,
  BMP280_FILTER_2   = 1,
  BMP280_FILTER_4   = 2,
  BMP280_FILTER_8   = 3,
  BMP280_FILTER_16  = 4
};

// Pressure oversampling settings
enum BMP280_Oversampling
{
  BMP280_SKIPPED          = 0, // no measurement
  BMP280_ULTRA_LOW_POWER  = 1, // oversampling  x1
  BMP280_LOW_POWER        = 2, // oversampling  x2
  BMP280_STANDARD         = 3, // oversampling  x4
  BMP280_HIGH_RES         = 4, // oversampling  x8
  BMP280_ULTRA_HIGH_RES   = 5  // oversampling x16
};

// Standby time between measurements in normal mode
enum BMP280_StandbyTime
{
  BMP280_STANDBY_05   = 0,  // 0.5ms
  BMP280_STANDBY_62   = 1,  // 62.5ms
  BMP280_STANDBY_125  = 2,  // 125ms
  BMP280_STANDBY_250  = 3,  // 250ms
  BMP280_STANDBY_500  = 4,  // 500ms
  BMP280_STANDBY_1000 = 5,  // 1s
  BMP280_STANDBY_2000 = 6,  // 2s BMP280, 10ms BME280
  BMP280_STANDBY_4000 = 7,  // 4s BMP280, 20ms BME280
};

