#pragma once

#include "main.h"
#include "lora_enums.h"
#include "Connection/MySpi/my_spi.h"


#ifdef USE_LORA

class LoRa
{
private:
  MySpi spi;

  bool is_valid;

  LoraMode            current_mode;
  LoraFrequency       frequency;
  LoraSpreadingFactor spreading_factor;
  LoraBandwidth       bandwidth;
  LoraCodingRate      coding_rate;
  LoraPowerGain       power;

  u16    preamble;
  u8     over_current_protection;

public:
  LoRa(
      SPI_HandleTypeDef * spi_hal,
      SpiPorts & spi_ports
      );
  ~LoRa();

  LoraStatus init(
      LoraFrequency       frequency
    , LoraSpreadingFactor spreading_factor
    , LoraBandwidth       bandwidth
    , LoraCodingRate      coding_rate
    , LoraPowerGain       power
    , u16                 preamble
    , u8                  over_current_protection
    );
  void reset();

  void setFrequency       ( LoraFrequency       frequency         );
  void setSpreadingFactor ( LoraSpreadingFactor spreading_factor  );
  void setBandWidth       ( LoraBandwidth       bandwidth         );
  void setCodingRate      ( LoraCodingRate      coding_rate       );
  void setPowerGain       ( LoraPowerGain       power             );

  void setOverCurrentProtection( u8 over_current_protection );

  u8 transmit( u8 * data, u8 len, u32 timeout );
  u8 receive ( u8 * data, u8 len );

  void startReceiving();
  void receive_IT( u8* data, u8 length );

  i16 getRSSI();

private:
  void setMode( LoraMode mode );

  void applyFrequency();
  void applyPowerGain();
  void applyOverCurrentProtection();
  void applySpreadingFactor();
  void applyBandWidthAndCodingRate();

  void setTimeOutMSB_enableCodingRate();
  void setSyncWord( u8 syncword );

  u8    readByte  ( LoraRegisters reg );
  void  writeByte ( LoraRegisters reg, u8 data );
  void  writeBytes( LoraRegisters reg, u8 *buf, u8 len );
};

#endif // USE_LORA
