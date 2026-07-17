#pragma once

#include "Config/the_lib_config.hpp"
#include <zygo/core/types.h>

using namespace zygo;


#ifdef USE_LORA

enum class LoraMode : u8
{
  SLEEP_MODE          = 0,
  STANDBY_MODE        = 1,
  TRANSMIT_MODE       = 3,
  RX_CONTINUOUS_MODE  = 5,
  RX_SINGLE_MODE      = 6
};

enum class LoraSpreadingFactor : u8
{
  SF_6    = 6, // Special case! Implicit mode only. Bit DetectionOptimize of register RegLoRaDetectOptimize -should be equal to "0b101". Write 0x0C in the register RegDetectionThreshold.
  SF_7    = 7,
  SF_8    = 8,
  SF_9    = 9,
  SF_10   = 10,
  SF_11   = 11,
  SF_12   = 12
};

enum class LoraBandwidth : u8
{
  BW_7_8KHz     = 0, // Implicit mode only, RegLoRaDetectOptimize::DetectOptimize = 0b101, RegDetectionThreshold = 0x0C,  (maybe: SpreadFactor: 11 or 12)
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

enum class LoraOutPower : u8
{
  POWER_00db,
  POWER_04db,
  POWER_08db,
  POWER_11db,
  POWER_14db, // Default value
  POWER_15db, // Use with care! PWM should be minimal

  POWER_02db_BOOST,
  POWER_03db_BOOST,
  POWER_04db_BOOST,
  POWER_05db_BOOST,
  POWER_06db_BOOST,
  POWER_07db_BOOST,
  POWER_08db_BOOST,
  POWER_09db_BOOST,
  POWER_10db_BOOST,
  POWER_11db_BOOST,
  POWER_12db_BOOST,
  POWER_13db_BOOST,
  POWER_14db_BOOST,
  POWER_15db_BOOST,
  POWER_16db_BOOST,
  POWER_17db_BOOST,

  POWER_20db_BOOST // Special case! Not implemented yet. Should be only 1% of PWM!!
};

enum class LoraIrqBits : u8
{
  TxDone          = 0x08,
  RxDone          = 0x40,
  PayloadCrcError = 0x20,
};

enum class LoraRegisters : u8
{
  FiFo                = 0x00, // FIFO data input/output
  OpMode              = 0x01, // Operating mode and LoRa/FSK selection

  FrMsb               = 0x06, // Frequency (3 bytes)
  FrMid               = 0x07,
  FrLsb               = 0x08,

  PaConfig            = 0x09, // PA selection and Output Power control
  Ocp                 = 0x0B, // OverCurrent Protection
  Lna                 = 0x0C,

  FiFoAddrPtr         = 0x0D, // FIFO SPI pointer
  FiFoTxBaseAddr      = 0x0E, // Start of Tx data
  FiFoRxBaseAddr      = 0x0F, // Start of Rx data
  FiFoRxCurrentAddr   = 0x10, // Start address of last packet received

  IrqFlagsMask        = 0x11, // TODO
  IrqFlags            = 0x12,

  RxNbBytes           = 0x13, // Number of received bytes

  RxHeaderCntValueMsb = 0x14, // Number of valid headers received (2 bytes)
  RxHeaderCntValueLsb = 0x15,

  RxPacketCntValueMsb = 0x16, // Number of valid packets received (2 bytes)
  RxPacketCntValueLsb = 0x17,

  ModemStat           = 0x18, // Modem Status

  PktRssiValue        = 0x1A, // Last packet RSSI (Received Signal Strength Indicator)   -90 - very low, -70 - good,  -60 - very good
  RssiValue           = 0x1B, // Current RSSI

  ModemConfig1        = 0x1D,
  ModemConfig2        = 0x1E,
  SymbTimeoutLsb      = 0x1F, // Receiver timeout value (Less Significant Byte)

  PreambleMsb         = 0x20, // Size of Preamble
  PreambleLsb         = 0x21,

  PayloadLength       = 0x22,
  MaxPayloadLength    = 0x23,

  HopPeriod           = 0x24, // Symbol periods between frequency hops (0 = disabled)

  FifoRxByteAddr      = 0x25, // Address of last byte written in FIFO

  //ModemConfig3        = 0x26,

  FeiMsb              = 0x28, // Estimated Frequency error (3 bytes)
  FeiMid              = 0x29,
  FeiLsb              = 0x2A,

  RssiWideband        = 0x2C,

  SyncWord            = 0x39, // 0x12 is default value. Value 0x34 is reserved for LoRaWAN networks

  DioMapping1         = 0x40, // Mapping of pins DIO0 to DIO3  (7-6 - Dio0,  5-4 - Dio1,  3-2 - Dio2,  1-0 - Dio3)
  DioMapping2         = 0x41, // Mapping of pins DIO4 to DIO5, ClkOut frequency   (7-6 - Dio4,  5-4 - Dio5)

  Version             = 0x42, // 0x12 is default value

  Tcxo                = 0x4B, // External TCXO or internal XTAL
  PaDac               = 0x4D, // Higher power settings of the PA - TODO! Should be used for 20 dB
};

enum class LoraStatus
{
  OK             = 200,
  NOT_FOUND      = 404,
  LARGE_PAYLOAD  = 413,
  //UNAVAILABLE    = 503
};

#endif // USE_LORA
