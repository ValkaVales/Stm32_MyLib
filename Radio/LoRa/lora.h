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

  u16 frequency;   // from 410 to 525 MHz

  LoraMode            current_mode;
  LoraSpreadingFactor spreading_factor;
  LoraBandwidth       bandwidth;
  LoraCodingRate      coding_rate;
  LoraOutPower        out_power;

  bool is_implicit; // explicit -> has header, implicit -> no header

  u16    preamble;
  u8     over_current_protection;

  u8 rx_base_addr;
  u8 tx_base_addr;

public:
  LoRa(
      SPI_HandleTypeDef * spi_hal,
      SpiPorts & spi_ports
      );
  ~LoRa();

  LoraStatus init(
      u16                 frequency
    , LoraSpreadingFactor spreading_factor
    , LoraBandwidth       bandwidth
    , LoraCodingRate      coding_rate
    , LoraOutPower        out_power
    , u16                 preamble
    , u8                  over_current_protection
    , bool                has_header
    );

  //
  ErrType transmit( u8 * data, u8 len );
  u8      receive ( u8 * data, u8 len ); // Returns number of bytes received

  void startReceiving();
  //void receive_IT( u8* data, u8 length );

  i16 getLastPacketRSSI();

private:
  // All registers should be written only in Sleep mode or Standy mode!
  //void setFrequency       ( LoraFrequency       frequency         );
  //void setSpreadingFactor ( LoraSpreadingFactor spreading_factor  );
  //void setBandWidth       ( LoraBandwidth       bandwidth         );
  //void setCodingRate      ( LoraCodingRate      coding_rate       );
  //void setOverCurrentProtection( u8 over_current_protection );

  void reset();
  void continueReceiving();

  void initDioInterrupts();

  inline static bool hasFlag( u8 irq_flags, LoraIrqBits flag ) { return (irq_flags & (u8)flag); }

  //
  void setMode( LoraMode mode );

  void applyFrequency();
  void applyPowerGain();
  void applyOverCurrentProtection();
  void applyLnaGain();
  void applyBandWidth_CodingRate_HeaderType();
  void applySpreadingFactor_enableCRC_timeoutMSB();

  void setSyncWord( u8 syncword ); // Never used

  //
  u8    readByte  ( LoraRegisters reg );
  void  readBytes ( LoraRegisters reg, u8 * buf, u8 len ); // TODO: use it
  void  writeByte ( LoraRegisters reg, u8 data );
  void  writeBytes( LoraRegisters reg, u8 const * buf, u8 len );
};

#endif // USE_LORA
