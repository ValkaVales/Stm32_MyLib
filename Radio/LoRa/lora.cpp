#include "lora.h"
#include "MyMath/Common/base.h"
#include "Common/common.h"
#include "Dbg/dbg.h"


#ifdef USE_LORA

LoRa::LoRa(
    SPI_HandleTypeDef * spi_hal,
    SpiPorts & spi_ports
    )

  : spi ( spi_hal, spi_ports )

  , is_valid ( false )

  , current_mode    ( LoraMode            ::SLEEP_MODE  )
  , frequency       ( LoraFrequency       ::FREQ_433    )
  , spreading_factor( LoraSpreadingFactor ::SF_7        )
  , bandwidth       ( LoraBandwidth       ::BW_125KHz   )
  , coding_rate     ( LoraCodingRate      ::CR_4_5      )
  , power           ( LoraPowerGain       ::POWER_20db  )

  , preamble                ( 8 )  // may be 10
  , over_current_protection ( 100 ) // in mA; may be 120
{
}

LoRa::~LoRa()
{
}

LoraStatus LoRa::init(
      LoraFrequency       frequency
    , LoraSpreadingFactor spreading_factor
    , LoraBandwidth       bandwidth
    , LoraCodingRate      coding_rate
    , LoraPowerGain       power

    , u16                 preamble
    , u8                  over_current_protection
    )
{
  this->frequency        = frequency       ;
  this->spreading_factor = spreading_factor;
  this->bandwidth        = bandwidth       ;
  this->coding_rate      = coding_rate     ;
  this->power            = power           ;

  this->preamble                = preamble;
  this->over_current_protection = over_current_protection;

  reset();

  // start SPI
  spi.enableSPI_ifNotEnabled();

  // check version
  //u8 version = readByte( LoraRegisters::Version );
  //logg( "version %u", version );
  //if ( version != 0x12 )
  //  return LoraStatus::NOT_FOUND;

  is_valid = true;

  // go to sleep mode
  setMode( LoraMode::SLEEP_MODE );
  HAL_Delay( 10 );

  // turn on
  u8 data = readByte( LoraRegisters::OpMode );
  HAL_Delay( 10 );

  data |= 0x80;

  writeByte( LoraRegisters::OpMode, data );
  HAL_Delay( 100 );

  //
  applyFrequency();
  applyPowerGain();
  applyOverCurrentProtection();

  // set LNA gain:
  writeByte( LoraRegisters::Lna, 0x23 );

  // enable CodingRate, and Timeout Msb:
  setTimeOutMSB_enableCodingRate();

  //
  applySpreadingFactor();

  // set Timeout Lsb:
  writeByte( LoraRegisters::SymbTimeoutL, 0xff );

  // set bandwidth, coding rate and explicit mode:
  applyBandWidthAndCodingRate();

  // set preamble
  writeByte( LoraRegisters::PreambleMsb, preamble >> 8 );
  writeByte( LoraRegisters::PreambleLsb, preamble >> 0 );

  // DIO mapping:   --> DIO: RxDone
  data = readByte( LoraRegisters::DioMapping1 );
  data |= 0x3f;
  writeByte( LoraRegisters::DioMapping1, data );

  // goto standby mode
  setMode( LoraMode::STANDBY_MODE );
  HAL_Delay( 10 );

  //
  data = readByte( LoraRegisters::Version );

  logg( "version %u", data );

  if ( data == 0x12 )
  {
    is_valid = true;
    return LoraStatus::OK;
  }

  is_valid = false;
  return LoraStatus::NOT_FOUND;
}

void LoRa::reset()
{
  spi.resetOn();
  HAL_Delay( 10 );

  spi.resetOff();
  HAL_Delay( 100 ); // TODO: 10
}

void LoRa::setMode( LoraMode mode )
{
  u8 data = readByte( LoraRegisters::OpMode );
  u8 data1 = data & 0xF8;

  //logg( "LoRa::setMode( mode %d )   data was: %d   data new: %d", mode, data, data1 );

  current_mode = mode;

  switch ( mode )
  {
  case LoraMode::SLEEP_MODE   :   data = data1 | 0x00;  break;
  case LoraMode::STANDBY_MODE :   data = data1 | 0x01;  break;
  case LoraMode::TRANSMIT_MODE:   data = data1 | 0x03;  break;
  case LoraMode::RXCONTIN_MODE:   data = data1 | 0x05;  break;
  case LoraMode::RXSINGLE_MODE:   data = data1 | 0x06;  break;
  }

  writeByte( LoraRegisters::OpMode, data );
  //HAL_Delay( 10 );
}

void LoRa::setFrequency( LoraFrequency frequency )
{
  this->frequency = frequency;
  applyFrequency();
}

void LoRa::applyFrequency()
{
  u32 freq = (u32)frequency;
  freq = (freq * 524288) >> 5;

  // write Msb
  u8 data = freq >> 16;
  writeByte( LoraRegisters::FrMsb, data );
  HAL_Delay( 5 );

  // write Mid
  data = freq >> 8;
  writeByte( LoraRegisters::FrMid, data );
  HAL_Delay( 5 );

  // write Lsb
  data = freq;
  writeByte( LoraRegisters::FrLsb, data );
  HAL_Delay( 5 );
}

void LoRa::setSpreadingFactor( LoraSpreadingFactor spreading_factor )
{
  this->spreading_factor = spreading_factor;
  applySpreadingFactor();
}

void LoRa::applySpreadingFactor()
{
  u8 data = readByte( LoraRegisters::ModemConfig2 );
  HAL_Delay( 10 );

  u16 sf = (u16)spreading_factor;
  data = (sf << 4) + (data & 0x0F);

  writeByte( LoraRegisters::ModemConfig2, data );
  HAL_Delay( 10 );
}

void LoRa::setBandWidth( LoraBandwidth bandwidth )
{
  this->bandwidth = bandwidth;
  applyBandWidthAndCodingRate();
}

void LoRa::applyBandWidthAndCodingRate()
{
  // set bandwidth, coding rate and explicit mode:
  // 8 bit RegModemConfig --> | X | X | X | X | X | X | X | X |
  //       bits represent --> |   BandWidth   | CodingRate|I/E|    // LSB - Implicit/Explicit
  u8 data = (((u8)bandwidth) << 4) + (((u8)coding_rate) << 1);
  writeByte( LoraRegisters::ModemConfig1, data );
}

void LoRa::setCodingRate( LoraCodingRate coding_rate )
{
  this->coding_rate = coding_rate;
  applyBandWidthAndCodingRate();
}

void LoRa::setPowerGain( LoraPowerGain power )
{
  this->power = power;
  applyPowerGain();
}

void LoRa::applyPowerGain()
{
  writeByte( LoraRegisters::PaConfig, (u8)power );
  HAL_Delay( 10 );
}

void LoRa::setOverCurrentProtection( u8 over_current_protection )
{
  this->over_current_protection = over_current_protection;
  applyOverCurrentProtection();
}

const u8 MIN_OVERCURRENT_PROTECTION = 45;
const u8 AVE_OVERCURRENT_PROTECTION = 120;
const u8 MAX_OVERCURRENT_PROTECTION = 240;

void LoRa::applyOverCurrentProtection()
{
  toRange( over_current_protection, MIN_OVERCURRENT_PROTECTION, MAX_OVERCURRENT_PROTECTION );

  u8 ocp_trim;
  if ( over_current_protection <= AVE_OVERCURRENT_PROTECTION )
    ocp_trim = (over_current_protection - 45)/5;
  else
    ocp_trim = (over_current_protection + 30)/10;

  ocp_trim = ocp_trim + (1 << 5);

  writeByte( LoraRegisters::Ocp, ocp_trim );
  HAL_Delay( 10 );
}

void LoRa::setTimeOutMSB_enableCodingRate()
{
  u8 data = readByte( LoraRegisters::ModemConfig2 );

  data = data | 0x07;

  writeByte( LoraRegisters::ModemConfig2, data );
  HAL_Delay( 10 );
}

void LoRa::setSyncWord( u8 syncword )
{
  writeByte( LoraRegisters::SyncWord, syncword );
  HAL_Delay( 10 );
}

u8 LoRa::transmit( u8* data, u8 len, u32 timeout )
{
  if ( !is_valid )
    return 0;

  LoraMode was_mode = current_mode;
  setMode( LoraMode::STANDBY_MODE );

  u8 byte = readByte( LoraRegisters::FiFoTxBaseAddr );

  writeByte( LoraRegisters::FiFoAddPtr, byte );
  writeByte( LoraRegisters::PayloadLength, len );

  writeBytes( LoraRegisters::FiFo, data, len );

  setMode( LoraMode::TRANSMIT_MODE );

  while ( true )
  {
    byte = readByte( LoraRegisters::IrqFlags );
    //logg( "LoRa::transmit( len %u )   byte read: %u", len, byte );

    if ( (byte & 0x08) != 0 )
    {
      writeByte( LoraRegisters::IrqFlags, 0xff );
      setMode( was_mode );
      return 1; // OK
    }

    if ( --timeout == 0 )
    {
      setMode( was_mode );
      return 0; // TIMEOUT
    }

    HAL_Delay( 1 );
  }
}

void LoRa::startReceiving()
{
  setMode( LoraMode::RXCONTIN_MODE );
}

u8 LoRa::receive( u8* data, u8 len )
{
  for ( u8 i = 0; i < len; ++i )
    data[i] = 0;

  if ( !is_valid )
    return 0;

  setMode( LoraMode::STANDBY_MODE );
  u8 k = readByte( LoraRegisters::IrqFlags );

  if ( (k & 0x40) == 0 )
  {
    setMode( LoraMode::RXCONTIN_MODE );
    return 0;
  }

  writeByte( LoraRegisters::IrqFlags, 0xff );

  u8 bytes_available = readByte( LoraRegisters::RxNbBytes );

  k = readByte( LoraRegisters::FiFoRxCurrentAddr );
  writeByte( LoraRegisters::FiFoAddPtr, k );

  u8 sz = min2( len, bytes_available );

  for ( u8 i = 0; i < sz; ++i )
    data[i] = readByte( LoraRegisters::FiFo );

  setMode( LoraMode::RXCONTIN_MODE );
  return sz;
}

i16 LoRa::getRSSI()
{
  u8 data = readByte( LoraRegisters::PktRssiValue );
  return -164 + data;
}


// -------------------------------------------------------------------------------------------------
u8 LoRa::readByte( LoraRegisters reg )
{
  u8 addr = (u8)reg;
  addr &= 0x7F;
  return spi.readByteFromReg( addr );
}

void LoRa::writeByte( LoraRegisters reg, u8 data )
{
  u8 addr = (u8)reg;
  addr |= 0x80;

  spi.writeByteToReg( addr, data );
}

void LoRa::writeBytes( LoraRegisters reg, u8 *buf, u8 len )
{
  u8 addr = (u8)reg;
  addr |= 0x80;

  spi.writeBytesToReg( addr, buf, len );
}

#endif // USE_LORA
