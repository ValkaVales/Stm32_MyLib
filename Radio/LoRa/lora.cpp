#include "lora.h"
#include "lora_consts.h"
#include "MyMath/Common/base.h"
#include "Common/common.h"
#include "Timer/cur_time.h"
#include "Dbg/dbg.h"


#ifdef USE_LORA

LoRa::MyBuf::MyBuf()
  : buf ( NULL )
  , len ( 0u )
  , is_important ( false )
{
}

void LoRa::MyBuf::reset()
{
  //buf = NULL;
  len = 0u;
  //is_important = false;
}


LoRa::LoRa(
    SPI_HandleTypeDef * spi_hal,
    SpiPorts & spi_ports
    )

  : spi ( spi_hal, spi_ports )

  , is_valid    ( false )
  , state       ( State::Idle )
  , state_flags ( StateFlags::None )

  , buf_receive ( NULL )

  , frequency ( 434 )

  , current_mode    ( LoraMode            ::SLEEP_MODE  )
  , spreading_factor( LoraSpreadingFactor ::SF_7        )
  , bandwidth       ( LoraBandwidth       ::BW_125KHz   )
  , coding_rate     ( LoraCodingRate      ::CR_4_5      )
  , out_power       ( LoraOutPower        ::POWER_11db  )

  , is_implicit             ( false )
  , received_payload_length ( 0 )

  , preamble                ( 8 )
  , over_current_protection ( 100 )

  , rx_base_addr          ( 0 )
  , tx_base_addr          ( 0 )
  , rx_packet_start_addr  ( 0 )

  //, t_valid_header            ( 0ul )
  //, t_first_byte_first_check  ( 0ul )
{
  buf_receive = new u8[LORA_BUF_SIZE];
}

LoRa::~LoRa()
{
  delete [] buf_receive;
}

LoraStatus LoRa::init(
      u16                 frequency
    , LoraSpreadingFactor spreading_factor
    , LoraBandwidth       bandwidth
    , LoraCodingRate      coding_rate
    , LoraOutPower        out_power

    , u16                 preamble
    , u8                  over_current_protection

    , bool                has_header
    , bool                reset_lora
    )
{
  this->frequency        = frequency       ;
  this->spreading_factor = spreading_factor;
  this->bandwidth        = bandwidth       ;
  this->coding_rate      = coding_rate     ;
  this->out_power        = out_power       ;

  this->preamble                = preamble;
  this->over_current_protection = over_current_protection;

  this->is_implicit = !has_header;

  spi.chipRelease();

  if ( reset_lora )
  {
    reset();

    // start SPI
    spi.enableSPI_ifNotEnabled();
  }

  spi.chipSelect();

  // check version
  //u8 version = readByte( LoraRegisters::Version );
  //logg( "version %u", version );
  //if ( version != 0x12 )
  //  return LoraStatus::NOT_FOUND;

  is_valid = true;

  // go to sleep mode
  setMode( LoraMode::SLEEP_MODE );
  delayMicro( 1000 ); // for DEBUG

  if ( reset_lora )
  {
    // first, read the OpMode register
    u8 op_mode = readByte( LoraRegisters::OpMode );

    // Set LoRa mode
    op_mode |= 0x80;

    writeByte( LoraRegisters::OpMode, op_mode );
    HAL_Delay( 1 );

    //op_mode &= ~0x40; // clear AccessSharedReg bit
    //writeByte( LoraRegisters::OpMode, op_mode );
  }

  //
  applyFrequency();
  applyPowerGain();
  applyOverCurrentProtection();
  applyLnaGain();

  //
  applySpreadingFactor_enableCRC_timeoutMSB( !is_implicit ); // disable payload CRC in implicit mode

  if ( reset_lora )
  {
    // set Receiver Timeout Lsb
    writeByte( LoraRegisters::SymbTimeoutLsb, 0xff ); // max timeout - only for RX_SINGLE mode

    // set Max payload length
    writeByte( LoraRegisters::MaxPayloadLength, LORA_VALID_DATA_LEN );
  }

  // set bandwidth, coding rate and explicit mode
  applyBandWidth_CodingRate_HeaderType();

  // set preamble
  writeByte( LoraRegisters::PreambleMsb, preamble >> 8 );
  writeByte( LoraRegisters::PreambleLsb, preamble >> 0 );

  //
  initDioInterrupts( true );

  if ( reset_lora )
  {
    rx_base_addr = readByte( LoraRegisters::FiFoRxBaseAddr );
    tx_base_addr = readByte( LoraRegisters::FiFoTxBaseAddr );
  }

  writeByte( LoraRegisters::IrqFlags, 0xff ); // Clear all IRQs

  state       = State::Idle;
  state_flags = StateFlags::None;

  initDioInterrupts();

  // goto standby mode
  setMode( LoraMode::STANDBY_MODE );

  //
  u8 version = readByte( LoraRegisters::Version );

  logg( "version %u", version );

  spi.chipRelease();

  if ( version == 0x12 )
  {
    is_valid = true;
    return LoraStatus::OK;
  }

  is_valid = false;
  return LoraStatus::NOT_FOUND;
}

void LoRa::initDioInterrupts( bool disable_all )
{
  // DIO mapping:
  // - Dio0: TxDone       (01),
  // - Dio1: nothing      (11),
  // - Dio2: nothing      (11),
  // - Dio3: ValidHeader  (01)
  //u8 data = readByte( LoraRegisters::DioMapping1 );
  u8 data = disable_all
      ? 0b11111111
      : 0b01111101;

  //if ( !is_implicit )
  //  data |= 0b11; // ValidHeader is not needed for explicit mode (with standard header)

  writeByte( LoraRegisters::DioMapping1, data );
}

void LoRa::reset()
{
  spi.resetOn();
  delayMicro( 200 ); // may be 100 us

  spi.resetOff();
  HAL_Delay( 10 ); // may be 5
}

void LoRa::setMode( LoraMode mode )
{
  u8 op_mode = readByte( LoraRegisters::OpMode );
  u8 data1 = op_mode & 0xF8;

  //logg( "LoRa::setMode( mode %d )   op_mode %d   data1 %d   this->op_mode %d", mode, op_mode, data1, this->op_mode );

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

  //
  writeByte( LoraRegisters::FrMsb, (u8)(freq >> 16) );
  writeByte( LoraRegisters::FrMid, (u8)(freq >>  8) );
  writeByte( LoraRegisters::FrLsb, (u8) freq        );
}
/*
void LoRa::setSpreadingFactor( LoraSpreadingFactor spreading_factor )
{
  this->spreading_factor = spreading_factor;
  applySpreadingFactor();
}
*/
void LoRa::applySpreadingFactor_enableCRC_timeoutMSB( bool enable_payload_crc )
{
  u8 sf = (u8)spreading_factor;
  
  u8 data =
      (sf << 4)
    | (enable_payload_crc ? 0x04 : 0x00)
    | 0x03; // Max timeout MSB (used for RX_SINGLE mode only)

  writeByte( LoraRegisters::ModemConfig2, data );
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
}

void LoRa::applyLnaGain()
{
  u8 data = 0x20; // !!! 0x20; // highest gain
  writeByte( LoraRegisters::Lna, data );
}

//void LoRa::setSyncWord( u8 syncword )
//{
//  writeByte( LoraRegisters::SyncWord, syncword );
//}

i16 LoRa::getLastPacketRSSI() // Received Signal Strength Indicator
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
