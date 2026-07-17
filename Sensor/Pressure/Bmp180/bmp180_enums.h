#pragma once

#include <zygo/core/types.h>

using namespace zygo;


#ifdef USE_BMP180

enum class Bmp180_OversamplingSetting : u8
{
  Single  = 0,
  Mult_2,
  Mult_4,
  Mult_8
};

enum class Bmp180_Register : u8
{
  Calibration0    = 0xaa,

  ChipId          = 0xd0,
  SoftReset       = 0xe0,
  MeasurementCtrl = 0xf4, // 7-6 - OversamplingSetting,  5 - ConversionStart,  4-0 - MeasurementControl

  OutMsb          = 0xf6,
  OutLsb          = 0xf7,
  OutXlsb         = 0xf8,
};

#endif // USE_BMP180
