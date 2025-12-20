#pragma once

#include "main.h"
#include "lora_enums.h"
#include "Connection/MySpi/my_spi.h"

// DO NOT use this class. Use LoRa2

#ifdef USE_LORA

class LoRa
{
private:
  enum class State : u8
  {
    Idle = 0,

    Receiving,
    HeaderReceived,
    LengthParsed,
    AllPackedDataReceived,

    Transmitting,
  };

  enum class StateFlags : u8
  {
    None                = 0x00,
    TxDoneReceived      = 0x01,
    ValidHeaderReceived = 0x02,
  };

  class MyBuf
  {
  public:
    u8 * buf;
    u8 len;
    bool is_important;

    MyBuf();
    void reset();
  };

private:
  MySpi spi;

  bool is_valid;
  State state;
  StateFlags state_flags;

  u8 * buf_receive;
  MyBuf buf_to_send;

  u16 frequency;   // from 410 to 525 MHz

  LoraMode            current_mode;
  LoraSpreadingFactor spreading_factor;
  LoraBandwidth       bandwidth;
  LoraCodingRate      coding_rate;
  LoraOutPower        out_power;

  bool is_implicit; // explicit -> has header, implicit -> no header
  u8   received_payload_length;

  u16    preamble;
  u8     over_current_protection;

  u8 rx_base_addr;
  u8 tx_base_addr;
  u8 rx_packet_start_addr;

  // DEBUG info
  //u32 t_valid_header;
  //u32 t_first_byte_first_check;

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
    , bool                reset_lora = true
    );

  void startReceiving(); // should be called after init()

  //
  bool checkCurState(); // returns true, if getBufReceived() should be called

  ErrType transmitRequest( u8 * data, u8 len, bool is_important );
  ErrType getBufReceived ( u8 *& buf, u8 & len );

  i16 getLastPacketRSSI();

  // interrupts handlers
  inline void onValidHeader() { setStateFlag( StateFlags::ValidHeaderReceived ); }
  inline void onTxDone     () { setStateFlag( StateFlags::TxDoneReceived      ); }

private:
  void checkStateFlags();
  void onStateFlag_TxDone();
  void onStateFlag_ValidHeader();

  // All registers should be written only in Sleep mode or Standy mode!
  //void setFrequency       ( LoraFrequency       frequency         );
  //void setSpreadingFactor ( LoraSpreadingFactor spreading_factor  );
  //void setBandWidth       ( LoraBandwidth       bandwidth         );
  //void setCodingRate      ( LoraCodingRate      coding_rate       );
  //void setOverCurrentProtection( u8 over_current_protection );

  void reset();
  void continueReceiving();
  void doTransmit();
  bool readPayload( u8 irq_flags );

  bool checkFirstByteReceived();
  bool checkRxDone();
  void checkTxDone();

  void initDioInterrupts( bool disable_all = false );

  inline static bool hasFlag( u8 irq_flags, LoraIrqBits flag ) { return (irq_flags & (u8)flag); }

  //
  void setMode( LoraMode mode );

  void applyFrequency();
  void applyPowerGain();
  void applyOverCurrentProtection();
  void applyLnaGain();
  void applyBandWidth_CodingRate_HeaderType();
  void applySpreadingFactor_enableCRC_timeoutMSB( bool enable_payload_crc );

  //void setSyncWord( u8 syncword ); // Never used

  //
  u8    readByte  ( LoraRegisters reg );
  void  readBytes ( LoraRegisters reg, u8 * buf, u8 len ); // TODO: use it
  void  writeByte ( LoraRegisters reg, u8 data );
  void  writeBytes( LoraRegisters reg, u8 const * buf, u8 len );

  // StateFlags
  static bool hasFlag             ( StateFlags flags, StateFlags flag ) { return (u8)flags & (u8)flag; }
  static bool txDoneReceived      ( StateFlags flags ) { return hasFlag( flags, StateFlags::TxDoneReceived      ); }
  static bool validHeaderReceived ( StateFlags flags ) { return hasFlag( flags, StateFlags::ValidHeaderReceived ); }

  inline void setStateFlag( StateFlags flag ) { (u8&)state_flags |= (u8)flag; }
};

#endif // USE_LORA
