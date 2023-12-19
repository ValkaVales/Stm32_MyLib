#include "lora.h"


#ifdef USE_LORA

LoRa::LoRa(
    SPI_HandleTypeDef * spi_hal,
    SpiPorts & spi_ports
    )

  : spi ( spi_hal, spi_ports )

  , current_mode    ( LoraMode            ::SLEEP_MODE  )
  , frequency       ( LoraFrequencies     ::FREQ_433    )
  , spreading_factor( LoraSpreadingFactor ::SF_7        )
  , bandwidth       ( LoraBandwidth       ::BW_125KHz   )
  , coding_rate     ( LoraCodingRate      ::CR_4_5      )
  , power           ( LoraPowerGain       ::POWER_20db  )

  , preamble                ( 8 )
  , over_current_protection ( 100 )
{
}

LoRa::~LoRa()
{
}

LoraStatus LoRa::init()
{
  // go to sleep mode
  setMode( SLEEP_MODE );
  HAL_Delay( 10 );

  // turn on
  u8 data = read( LoraRegisters::OpMode );
  HAL_Delay( 10 );

  data |= 0x80;

  write( LoraRegisters::OpMode, data );
  HAL_Delay( 100 );

  //
  applyFrequency();
  applyPowerGain();
  applyOverCurrentProtection();

  // set LNA gain:
  write( LoraRegisters::Lna, 0x23 );

  // enable CodingRate, and Timeout Msb:
  setTimeOutMSB_enableCodingRate();

  //
  applySpreadingFactor();

  // set Timeout Lsb:
  write( LoraRegisters::SymbTimeoutL, 0xff );

  // set bandwidth, coding rate and expilicit mode:
  // 8 bit RegModemConfig --> | X | X | X | X | X | X | X | X |
  //       bits represent --> |   bandwidth   |   CR  |I/E|
  data = (((u8)bandwidth) << 4) + (((u8)coding_rate) << 1);
  write( LoraRegisters::ModemConfig1, data );

  // set preamble
  write( LoraRegisters::PreambleMsb, preamble >> 8 );
  write( LoraRegisters::PreambleLsb, preamble >> 0 );

  // DIO mapping:   --> DIO: RxDone
  data = read( LoraRegisters::DioMapping1 );
  data |= 0x3f;
  write( LoraRegisters::DioMapping1, data );

  // goto standby mode
  setMode( STNBY_MODE );
  HAL_Delay( 10 );

  //
  data = read( LoraRegisters::Version );

  if ( data == 0x12 )
    return LoraStatus::OK;

  return LoraStatus::NOT_FOUND;
}

void LoRa::reset()
{
  HAL_GPIO_WritePin( reset_port, reset_pin, GPIO_PIN_RESET );
  HAL_Delay( 1 ); // 10?

  HAL_GPIO_WritePin( reset_port, reset_pin, GPIO_PIN_SET );
  HAL_Delay( 100 );
}

void LoRa::setMode( LoraMode mode )
{
  u8 data = read( LoraRegisters::OpMode );

  current_mode = mode;

  switch ( mode )
  {
  case SLEEP_MODE   :   data = (read & 0xF8) | 0x00;  break;
  case STNBY_MODE   :   data = (read & 0xF8) | 0x01;  break;
  case TRANSMIT_MODE:   data = (read & 0xF8) | 0x03;  break;
  case RXCONTIN_MODE:   data = (read & 0xF8) | 0x05;  break;
  case RXSINGLE_MODE:   data = (read & 0xF8) | 0x06;  break;
  }

  write( LoraRegisters::OpMode, data );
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
  write( LoraRegisters::FrMsb, data );
  HAL_Delay( 5 );

  // write Mid
  data = freq >> 8;
  write( LoraRegisters::FrMid, data );
  HAL_Delay( 5 );

  // write Lsb
  data = freq;
  write( LoraRegisters::FrLsb, data );
  HAL_Delay( 5 );
}

void LoRa::setSpreadingFactor( LoraSpreadingFactor spreading_factor )
{
  this->spreading_factor = spreading_factor;
  applySpreadingFactor();
}

void LoRa::applySpreadingFactor()
{
  u8 data = read( LoraRegisters::ModemConfig2 );
  HAL_Delay( 10 );

  u16 sf = (16)spreading_factor;
  data = (sf << 4) + (data & 0x0F);

  write( LoraRegisters::ModemConfig2, data );
  HAL_Delay( 10 );
}

void LoRa::setPowerGain( LoraPowerGain power )
{
  this->power = power;
  applyPowerGain();
}

void LoRa::applyPowerGain()
{
  write( LoraRegisters::PaConfig, (u8)power );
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

  write( LoraRegisters::Ocp, ocp_trim );
  HAL_Delay( 10 );
}

void LoRa::setTimeOutMSB_enableCodingRate()
{
  u8 data = read( LoraRegisters::ModemConfig2 );

  data = read | 0x07;

  write( LoraRegisters::ModemConfig2, data );
  HAL_Delay( 10 );
}

void LoRa::setSyncWord( u8 syncword )
{
  write( LoraRegisters::SyncWord, syncword );
  HAL_Delay( 10 );
}

u8 LoRa::transmit( u8* data, u8 len, u32 timeout )
{
  LoraMode was_mode = current_mode;
  setMode( STNBY_MODE );

  u8 data = read( LoraRegisters::FiFoTxBaseAddr );

  write( LoraRegisters::FiFoAddPtr, data );
  write( LoraRegisters::PayloadLength, len );

  writeBytes( RegFiFo, data, len );

  setMode( TRANSMIT_MODE );
  while ( true )
  {
    data = read( LoraRegisters::IrqFlags );
    if ( (data & 0x08) != 0 )
    {
      write( LoraRegisters::IrqFlags, 0xff );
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
  setMode( RXCONTIN_MODE );
}

u8 LoRa::receive( u8* data, u8 len )
{
  for ( u8 i = 0; i < len; ++i )
    data[i] = 0;

  setMode( STNBY_MODE );
  u8 k = read( LoraRegisters::IrqFlags );

  if ( (k & 0x40) == 0 )
  {
    setMode( RXCONTIN_MODE );
    return 0;
  }

  write( LoraRegisters::IrqFlags, 0xff );

  u8 bytes_available = read( LoraRegisters::RxNbBytes );

  k = read( LoraRegisters::FiFoRxCurrentAddr );
  write( LoraRegisters::FiFoAddPtr, k );

  u8 sz = min2( len, bytes_available );

  for ( u8 i = 0; i < sz; ++i+ )
    data[i] = read( LoraRegisters::FiFo );

  setMode( RXCONTIN_MODE );
  return sz;
}

i16 getRSSI()
{
  u8 data = read( LoraRegisters::PktRssiValue );
  return -164 + data;
}


// -------------------------------------------------------------------------------------------------
u8 LoRa::read( u8 reg )
{
  u8 addr = reg & 0x7F;
  return spi.readByteFromReg( addr );
}

void LoRa::write( u8 reg, u8 data )
{
  u8 addr = reg | 0x80;
  spi.writeDataToReg( addr, data );
}

void LoRa::writeBytes( u8 reg, u8 *buf, u8 len )
{
  u8 addr = reg | 0x80;
  spi.writeBytesToReg( addr, buf, len );
}

#endif // USE_LORA
