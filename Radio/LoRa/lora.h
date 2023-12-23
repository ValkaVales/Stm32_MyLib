#pragma once

#include "main.h"
#include "lora_enums.h"


#ifdef USE_LORA

class LoRa
{
private:
  MySpi spi;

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

  u16 init();
  void reset();

  void setFrequency       ( LoraFrequency       frequency         );
  void setSpreadingFactor ( LoraSpreadingFactor spreading_factor  );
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

  void setTimeOutMSB_enableCodingRate();
  void setSyncWord( u8 syncword );

  u8    read      ( u8 reg );
  void  write     ( u8 reg, u8 data );
  void  writeBytes( u8 reg, u8 *buf, u8 len );
};

#endif // USE_LORA
