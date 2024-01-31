#pragma once

#include "Common/types.h"


enum class OversamplingSetting : u8
{
  Single  = 0,
  Mult_2,
  Mult_4,
  Mult_8
};


enum class Bmp180_Register : u8
{
  Calibration0    = 0xaa,

  MeasurementCtrl = 0xf4, // 7-6 - OversamplingSetting,  5 - ConversionStart,  4-0 - MeasurementControl
  SoftReset       = 0xe0,
  ChipId          = 0xd0,

  OutMsb          = 0xf6,
  OutLsb          = 0xf7,
  OutXlsb         = 0xf8,
};

