#include "lora.h"
#include "MyMath/Common/base.h"
#include "Common/common.h"
#include "Timer/cur_time.h"
#include "Dbg/dbg.h"


#ifdef USE_LORA

#define VALID_DATA_LEN  100   // <=104 - with explicit header and with payload CRC. May be bigger with implicit header or withoud payload CRC.


LoRa::LoRa(
    SPI_HandleTypeDef * spi_hal,
    SpiPorts & spi_ports
    )

  : spi ( spi_hal, spi_ports )

  , is_valid ( false )

  , frequency ( 434 )

  , current_mode    ( LoraMode            ::SLEEP_MODE  )
  , spreading_factor( LoraSpreadingFactor ::SF_7        )
  , bandwidth       ( LoraBandwidth       ::BW_125KHz   )
  , coding_rate     ( LoraCodingRate      ::CR_4_5      )
  , out_power       ( LoraOutPower        ::POWER_11db  )

  , is_implicit   ( false )

  , preamble                ( 8 )  // may be 10
  , over_current_protection ( 100 ) // in mA; may be 120

  , rx_base_addr  ( 0 )
  , tx_base_addr  ( 0 )
{
}

LoRa::~LoRa()
{
}

LoraStatus LoRa::init(
      u16                 frequency
    , LoraSpreadingFactor spreading_factor
    , LoraBandwidth       bandwidth
    , LoraCodingRate      coding_rate
    , LoraOutPower        out_power

    , u16                 preamble
    , u8                  over_current_protection
    )
{
  this->frequency        = frequency       ;
  this->spreading_factor = spreading_factor;
  this->bandwidth        = bandwidth       ;
  this->coding_rate      = coding_rate     ;
  this->out_power        = out_power       ;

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
  HAL_Delay( 10 ); // TODO: check

  // first, read the OpMode register
  u8 op_mode = readByte( LoraRegisters::OpMode );
  HAL_Delay( 10 );

  // Set LoRa mode
  op_mode |= 0x80;

  writeByte( LoraRegisters::OpMode, op_mode );
  HAL_Delay( 100 ); // TODO: 10 or 1

  //op_mode &= ~0x40; // clear AccessSharedReg bit
  //writeByte( LoraRegisters::OpMode, op_mode );

  //
  applyFrequency();
  applyPowerGain();
  applyOverCurrentProtection();
  applyLnaGain();

  //
  applySpreadingFactor_enableCRC_timeoutMSB();

  // set Receiver Timeout Lsb
  writeByte( LoraRegisters::SymbTimeoutLsb, 0xff ); // max timeout - only for RX_SINGLE mode

  // set Max payload length
  //!!writeByte( LoraRegisters::MaxPayloadLength, VALID_DATA_LEN );

  // set bandwidth, coding rate and explicit mode
  applyBandWidth_CodingRate_HeaderType();

  // set preamble
  writeByte( LoraRegisters::PreambleMsb, preamble >> 8 );
  writeByte( LoraRegisters::PreambleLsb, preamble >> 0 );

  // DIO mapping:   --> DIO: RxDone
  //u8 data = readByte( LoraRegisters::DioMapping1 );
  //!!!u8 data = 0x3f; // Dio0 - RxDone
  //!!!writeByte( LoraRegisters::DioMapping1, data );

  //
  rx_base_addr = readByte( LoraRegisters::FiFoRxBaseAddr );
  tx_base_addr = readByte( LoraRegisters::FiFoTxBaseAddr );

  // goto standby mode
  setMode( LoraMode::STANDBY_MODE );
  HAL_Delay( 10 ); // TODO: remove

  //
  u8 version = readByte( LoraRegisters::Version );

  logg( "version %u", version );

  if ( version == 0x12 )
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
  //delayMicro( 200 ); // may be 100 us
  HAL_Delay( 10 );

  spi.resetOff();
  //HAL_Delay( 10 ); // may be 5
  HAL_Delay( 100 );  
}

void LoRa::setMode( LoraMode mode )
{
  u8 op_mode = readByte( LoraRegisters::OpMode );
  u8 data1 = op_mode & 0xF8;

  //logg( "LoRa::setMode( mode %d )   data was: %d   data new: %d", mode, data, data1 );

  current_mode = mode;

  switch ( mode )
  {
  case LoraMode::SLEEP_MODE         :   op_mode = data1 | 0x00;  break;
  case LoraMode::STANDBY_MODE       :   op_mode = data1 | 0x01;  break;
  case LoraMode::TRANSMIT_MODE      :   op_mode = data1 | 0x03;  break;
  case LoraMode::RX_CONTINUOUS_MODE :   op_mode = data1 | 0x05;  break;
  case LoraMode::RX_SINGLE_MODE     :   op_mode = data1 | 0x06;  break;
  }

  writeByte( LoraRegisters::OpMode, op_mode );
  //HAL_Delay( 10 ); // TODO!
}
/*
void LoRa::setFrequency( LoraFrequency frequency )
{
  this->frequency = frequency;
  applyFrequency();
}
*/
void LoRa::applyFrequency()
{
  u32 freq = frequency;
  freq = (freq * 0x80000) >> 5; // * 0x4000 // TODO: REMOVE??
  //freq *= 0x4009; // because Frf = Fstep * freq,  where Fstep = 61   (NOTE: maybe the datasheet has a mistake: 2^19 -> 2^18.  Because 2^19 means Fstep = 30, not 61)

  // write Msb
  u8 data = freq >> 16;
  writeByte( LoraRegisters::FrMsb, data );
  HAL_Delay( 5 ); // TODO: remove
  //delayMicro( 1 );

  // write Mid
  data = freq >> 8;
  writeByte( LoraRegisters::FrMid, data );
  HAL_Delay( 5 ); // TODO: remove
  //delayMicro( 1 );

  // write Lsb
  data = freq;
  writeByte( LoraRegisters::FrLsb, data );
  HAL_Delay( 5 ); // TODO: remove
  //delayMicro( 1 );
}
/*
void LoRa::setSpreadingFactor( LoraSpreadingFactor spreading_factor )
{
  this->spreading_factor = spreading_factor;
  applySpreadingFactor();
}
*/
void LoRa::applySpreadingFactor_enableCRC_timeoutMSB()
{
  u8 sf = (u8)spreading_factor;
  
  u8 data =
      (sf << 4)
    | 0x04  // enable payload CRC
    | 0x03; // Max timeout MSB (used for RX_SINGLE mode only)

  writeByte( LoraRegisters::ModemConfig2, data );
  HAL_Delay( 10 ); // TODO: remove
  //delayMicro( 1 );
}

/*
void LoRa::setBandWidth( LoraBandwidth bandwidth )
{
  this->bandwidth = bandwidth;
  applyBandWidthAndCodingRate();
}
*/
void LoRa::applyBandWidth_CodingRate_HeaderType()
{
  // set bandwidth, coding rate and explicit mode:
  // 8 bit RegModemConfig1 --> | X | X | X | X | X | X | X | X |
  //       bits represent --> |   BandWidth   | CodingRate|I/E|    // LSB - Implicit/Explicit
  u8 data =
      (((u8)bandwidth) << 4)
    | (((u8)coding_rate) << 1)
    | (is_implicit ? 1u : 0u);

  writeByte( LoraRegisters::ModemConfig1, data );
}
/*
void LoRa::setCodingRate( LoraCodingRate coding_rate )
{
  this->coding_rate = coding_rate;
  applyBandWidth_CodingRate_HeaderType();
}

void LoRa::setOutPower( LoraOutPower out_power )
{
  this->out_power = out_power;
  applyPowerGain();
}
*/
void LoRa::applyPowerGain()
{
  u8 k1 = 0x00;
  u8 k2 = 0x00;
  bool use_boost = false;

  switch ( out_power )
  {
  case LoraOutPower::POWER_00db:  k1 = 0x00;   k2 = 0x04;  break;
  case LoraOutPower::POWER_04db:  k1 = 0x00;   k2 = 0x08;  break;
  case LoraOutPower::POWER_08db:  k1 = 0x00;   k2 = 0x0c;  break;
  case LoraOutPower::POWER_11db:  k1 = 0x00;   k2 = 0x0f;  break;
  case LoraOutPower::POWER_14db:  k1 = 0x04;   k2 = 0x0f;  break; // Default value
  case LoraOutPower::POWER_15db:  k1 = 0x07;   k2 = 0x0f;  break; // Use with care! PWM should be minimal

  case LoraOutPower::POWER_02db_BOOST:  k2 = 0x00;  use_boost = true;  break;
  case LoraOutPower::POWER_03db_BOOST:  k2 = 0x01;  use_boost = true;  break;
  case LoraOutPower::POWER_04db_BOOST:  k2 = 0x02;  use_boost = true;  break;
  case LoraOutPower::POWER_05db_BOOST:  k2 = 0x03;  use_boost = true;  break;
  case LoraOutPower::POWER_06db_BOOST:  k2 = 0x04;  use_boost = true;  break;
  case LoraOutPower::POWER_07db_BOOST:  k2 = 0x05;  use_boost = true;  break;
  case LoraOutPower::POWER_08db_BOOST:  k2 = 0x06;  use_boost = true;  break;
  case LoraOutPower::POWER_09db_BOOST:  k2 = 0x07;  use_boost = true;  break;
  case LoraOutPower::POWER_10db_BOOST:  k2 = 0x08;  use_boost = true;  break;
  case LoraOutPower::POWER_11db_BOOST:  k2 = 0x09;  use_boost = true;  break;
  case LoraOutPower::POWER_12db_BOOST:  k2 = 0x0a;  use_boost = true;  break;
  case LoraOutPower::POWER_13db_BOOST:  k2 = 0x0b;  use_boost = true;  break;
  case LoraOutPower::POWER_14db_BOOST:  k2 = 0x0c;  use_boost = true;  break;
  case LoraOutPower::POWER_15db_BOOST:  k2 = 0x0d;  use_boost = true;  break;
  case LoraOutPower::POWER_16db_BOOST:  k2 = 0x0e;  use_boost = true;  break;
  case LoraOutPower::POWER_17db_BOOST:  k2 = 0x0f;  use_boost = true;  break;

  case LoraOutPower::POWER_20db_BOOST:  k2 = 0x0f;  use_boost = true;  break; // TODO! use PaDac. NOTE: transmitting with this power - only 1% pwm!!!
  }

  u8 pa_config = (k1 << 4) | k2;

  if ( use_boost )
    pa_config |= 0x80;

  writeByte( LoraRegisters::PaConfig, pa_config );

  HAL_Delay( 10 ); // TODO: remove
  //delayMicro( 1 );
}
/*
void LoRa::setOverCurrentProtection( u8 over_current_protection )
{
  this->over_current_protection = over_current_protection;
  applyOverCurrentProtection();
}
*/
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

  ocp_trim |= 0x20; // enable OverCurrent Protection

  writeByte( LoraRegisters::Ocp, ocp_trim );
  HAL_Delay( 10 ); // TODO: remove
  //delayMicro( 1 );
}

void LoRa::applyLnaGain()
{
  u8 data = 0x20; // !!! 0x20; // highest gain
  writeByte( LoraRegisters::Lna, data );
}

void LoRa::setSyncWord( u8 syncword )
{
  writeByte( LoraRegisters::SyncWord, syncword );
  //HAL_Delay( 10 ); // TODO: remove
  delayMicro( 1 );
}

ErrType LoRa::transmit( u8* data, u8 len, u32 timeout )
{
  if ( !is_valid )
    return ErrType::LORA_INVALID;

  if ( len > VALID_DATA_LEN )
  {
    logErr( "LoRa::transmit( len %u )   len is too big!", len );
    return ErrType::LORA_INCORRECT_PARAMS;
  }

  LoraMode was_mode = current_mode;
  setMode( LoraMode::STANDBY_MODE );

  // TODO: check LowBat

  //logg( "LoRa::transmit( len %d, buf '%s' )", len, data );

  //u8 tx_base_addr = readByte( LoraRegisters::FiFoTxBaseAddr );

  writeByte( LoraRegisters::FiFoAddrPtr, tx_base_addr );
  writeByte( LoraRegisters::PayloadLength, len );

  writeBytes( LoraRegisters::FiFo, data, len );

  setMode( LoraMode::TRANSMIT_MODE );

  while ( true )
  {
    u8 byte = readByte( LoraRegisters::IrqFlags );
    //logg( "   IrqFlags: %u", byte );

    if ( (byte & 0x08) != 0 ) // TxDone
    {
      writeByte( LoraRegisters::IrqFlags, 0xff ); // TODO: write 'byte', not 0xff  // Clear all IRQs
      setMode( was_mode );
      return ErrType::LORA_OK;
    }

    if ( --timeout == 0 )
    {
      setMode( was_mode );
      return ErrType::LORA_TIMEOUT;
    }

    //delayMicro( 1 );
    HAL_Delay( 1 ); // TODO: check!!
  }
}

void LoRa::startReceiving()
{
  setMode( LoraMode::RX_CONTINUOUS_MODE );
}

u8 LoRa::receive( u8* data, u8 len )
{
  for ( u8 i = 0; i < len; ++i )
    data[i] = 0;

  if ( !is_valid )
    return 0;//ErrType::LORA_INVALID;

  setMode( LoraMode::STANDBY_MODE ); // !!!!! maybeTODO: remove
  u8 k = readByte( LoraRegisters::IrqFlags );

  if ( (k & 0x40) == 0 ) // check RxDone. Has a received packet?
  {
    startReceiving(); // !!!!! maybeTODO: remove
    return 0;//ErrType::LORA_BAD_IRQ_FLAG;
  }

  //TODO: check ModemStat (ModemStatus bits)

  //!!!!1setMode( LoraMode::STANDBY_MODE );
  writeByte( LoraRegisters::IrqFlags, 0xff ); // Clear all IRQs

  u8 bytes_available = readByte( LoraRegisters::RxNbBytes ); // Only for Explicit mode. In Implicit mode this is NOT known!

  // in implicit mode: TODO: set PayloadLength

  // TODO: check PayloadCrcError
  // TODO: check Frequency Error
  
  // maybeTODO: BEFORE receiving set pos to RxStartPos !!!

  k = readByte( LoraRegisters::FiFoRxCurrentAddr ); // CurrentAddr points to the LAST packet received
  writeByte( LoraRegisters::FiFoAddrPtr, k );

  u8 sz = min2( len, bytes_available );

  for ( u8 i = 0; i < sz; ++i )
    data[i] = readByte( LoraRegisters::FiFo ); // TODO: use readBytes

  //
  startReceiving();
  return sz;
}

i16 LoRa::getRSSI() // Received Signal Strength Indicator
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

void LoRa::readBytes( LoraRegisters reg, u8 * buf, u8 len )
{
  u8 addr = (u8)reg;
  addr &= 0x7F;
  return spi.readBytesFromReg( addr, buf, len );
}

void LoRa::writeByte( LoraRegisters reg, u8 data )
{
  u8 addr = (u8)reg;
  addr |= 0x80;

  spi.writeByteToReg( addr, data );
}

void LoRa::writeBytes( LoraRegisters reg, u8 const * buf, u8 len )
{
  u8 addr = (u8)reg;
  addr |= 0x80;

  spi.writeBytesToReg( addr, buf, len );
}

#endif // USE_LORA
