#pragma once


enum class Ina226_AverageType
{
  AVERAGE_1       = 0x0000,
  AVERAGE_4       = 0x0200,
  AVERAGE_16      = 0x0400,
  AVERAGE_64      = 0x0600,
  AVERAGE_128     = 0x0800,
  AVERAGE_256     = 0x0A00,
  AVERAGE_512     = 0x0C00,
  AVERAGE_1024    = 0x0E00
};

enum class Ina226_ConversionTime  // in microseconds
{
  CONV_TIME_140   = 0b00000000,
  CONV_TIME_204   = 0b00000001,
  CONV_TIME_332   = 0b00000010,
  CONV_TIME_588   = 0b00000011,
  CONV_TIME_1100  = 0b00000100,
  CONV_TIME_2116  = 0b00000101,
  CONV_TIME_4156  = 0b00000110,
  CONV_TIME_8244  = 0b00000111
};

enum class Ina226_MeasureMode
{
  POWER_DOWN      = 0b00000000,
  TRIGGERED       = 0b00000011,
  CONTINUOUS      = 0b00000111
};


enum class Ina226_AlertType
{
  SHUNT_OVER    = 0x8000,
  SHUNT_UNDER   = 0x4000,
  BUS_OVER      = 0x2000,
  BUS_UNDER     = 0x1000,
  POWER_OVER    = 0x0800,
  CURRENT_OVER  = 0xFFFE,
  CURRENT_UNDER = 0xFFFF,
  //CONV_READY      = 0x0400   not implemented! Use enableConvReadyAlert()
};

/*
enum class Ina226_CurrentRange
{ // Deprecated, but left for downward compatibiity
    MA_400,
    MA_800
};
*/

