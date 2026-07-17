#pragma once

#include <zygo/core/types.h>

using namespace zygo;


#ifdef USE_BMP280

enum class Bmp280_Mode : u8
{
  Sleep   = 0,
  Forced  = 1, // Measurement is initiated by user (like in Bmp180)
  Normal  = 3  // Perpetual periodic measurement
};

enum class Bmp280_Filter : u8
{
  Filter_Off = 0,
  Filter_2   = 1,
  Filter_4   = 2,
  Filter_8   = 3,
  Filter_16  = 4
};

// Pressure oversampling settings
enum class Bmp280_Oversampling : u8
{
  NoMeasurement = 0, // no measurement
  Single        = 1, // oversampling  x1
  Mult_2        = 2, // oversampling  x2
  Mult_4        = 3, // oversampling  x4
  Mult_8        = 4, // oversampling  x8
  Mult_16       = 5  // oversampling x16
};

// Standby time between measurements in normal mode
enum class Bmp280_StandbyTime : u8
{
  Time_05   = 0,  // 0.5ms
  Time_62   = 1,  // 62.5ms
  Time_125  = 2,  // 125ms
  Time_250  = 3,  // 250ms
  Time_500  = 4,  // 500ms
  Time_1000 = 5,  // 1s
  Time_2000 = 6,  // 2s BMP280, 10ms BME280
  Time_4000 = 7,  // 4s BMP280, 20ms BME280
};

// Device state (status)
enum class Bmp280_DeviceState : u8
{
  NvmUpdating = 0x01,   // [0] NVM data being copied to image registers
  Measuring   = 0x08,   // [3] conversion is running
};

enum class Bmp280_Register : u8
{
  Calibration0          = 0x88,
  CalibrationHumidity   = 0xA1,

  ChipId          = 0xd0,
  SoftReset       = 0xe0,

  HumidityCtrl    = 0xf2, // BME280 only!   2-0 - Humidity OversamplingSetting
  Status          = 0xf3, // 3-1 - Measuring, 0 - NVM updating (Non-Volatile Memory)

  MeasurementCtrl = 0xf4, // 7-5 - Temperature OversamplingSetting,   4-2 - Pressure OversamplingSetting,   1-0 - Mode
  Config          = 0xf5, // 7-5 - Temperature StandbyTime,           4-2 - Time constant for IIR Filter,     0 - 3-wire SPI enable

  PressureMsb     = 0xf7,
  TemperatureMsb  = 0xfa,
  HumidityMsb     = 0xfd,
};

#endif // USE_BMP280
