#pragma once

#include "Config/the_lib_config.hpp"
#include "Common/types.h"


#ifdef USE_LORA

enum class LoraMode : u8
{
  SLEEP_MODE      = 0,
  STANDBY_MODE    = 1,
  TRANSMIT_MODE   = 3,
  RXCONTIN_MODE   = 5,
  RXSINGLE_MODE   = 6
};

enum class LoraFrequency : u16
{
  FREQ_433 = 433,
  FREQ_434 = 434
};

enum class LoraSpreadingFactor : u8
{
  SF_7    = 7,
  SF_8    = 8,
  SF_9    = 9,
  SF_10   = 10,
  SF_11   = 11,
  SF_12   = 12
};

enum class LoraBandwidth : u8
{
  BW_7_8KHz     = 0,
  BW_10_4KHz    = 1,
  BW_15_6KHz    = 2,
  BW_20_8KHz    = 3,
  BW_31_25KHz   = 4,
  BW_41_7KHz    = 5,
  BW_62_5KHz    = 6,
  BW_125KHz     = 7,
  BW_250KHz     = 8,
  BW_500KHz     = 9
};

enum class LoraCodingRate : u8
{
  CR_4_5    = 1,
  CR_4_6    = 2,
  CR_4_7    = 3,
  CR_4_8    = 4
};

enum class LoraPowerGain : u8
{
  POWER_11db    = 0xF6,
  POWER_14db    = 0xF9,
  POWER_17db    = 0xFC,
  POWER_20db    = 0xFF
};

enum class LoraRegisters : u8
{
  FiFo               = 0x00,
  OpMode             = 0x01,
  FrMsb              = 0x06,
  FrMid              = 0x07,
  FrLsb              = 0x08,
  PaConfig           = 0x09,
  Ocp                = 0x0B,
  Lna                = 0x0C,
  FiFoAddPtr         = 0x0D,
  FiFoTxBaseAddr     = 0x0E,
  FiFoRxBaseAddr     = 0x0F,
  FiFoRxCurrentAddr  = 0x10,
  IrqFlags           = 0x12,
  RxNbBytes          = 0x13,
  PktRssiValue       = 0x1A,
  ModemConfig1       = 0x1D,
  ModemConfig2       = 0x1E,
  SymbTimeoutL       = 0x1F,
  PreambleMsb        = 0x20,
  PreambleLsb        = 0x21,
  PayloadLength      = 0x22,
  SyncWord           = 0x39,
  DioMapping1        = 0x40,
  DioMapping2        = 0x41,
  Version            = 0x42
};

enum class LoraStatus
{
  OK             = 200,
  NOT_FOUND      = 404,
  LARGE_PAYLOAD  = 413,
  //UNAVAILABLE    = 503
};

#endif // USE_LORA
