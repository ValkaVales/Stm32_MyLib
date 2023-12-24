#include "lora2.h"
#include "MyMath/Common/base.h"
#include "Dbg/dbg.h"
#include "lora2_consts.h"


#ifdef USE_LORA2

LoRa2 * LoRa2::_instance = NULL;


LoRa2::LoRa2(
    SPI_HandleTypeDef * spi_hal,
    SpiPorts & spi_ports
    )

  : spi ( spi_hal, spi_ports )

  //_spiSettings(8E6, MSBFIRST, SPI_MODE0),

  , _frequency          ( 0 )
  , _packetIndex        ( 0 )
  , _implicitHeaderMode ( 0 )
  , _onReceive          ( NULL )
{
}

LoRa2::~LoRa2()
{
}


i16 LoRa2::begin( i32 frequency )
{
  logg( "LoRa2::begin( frequency %dl )", frequency );
  _instance = this;

  //
  spi.chipRelease();

  // reset
  spi.resetOn();
  HAL_Delay( 10 );
  spi.resetOff();
  HAL_Delay( 10 );

  // start SPI
  spi.enableSPI_ifNotEnabled();

  // check version
  u8 version = readByte( REG_VERSION );
  logg( "version %u", version );
  if ( version != 0x12 )
    return 0;

  // put in sleep mode
  sleep();

  // set frequency
  setFrequency( frequency );

  // set base addresses
  writeByte( REG_FIFO_TX_BASE_ADDR, 0 );
  writeByte( REG_FIFO_RX_BASE_ADDR, 0 );

  // set LNA gain
  u8 byte = readByte( REG_LNA );
  writeByte( REG_LNA, byte | 0x03 );

  // set auto AGC
  writeByte( REG_MODEM_CONFIG_3, 0x04 );

  // set output power to 17 dBm
  setTxPowerPaBoost( 20 );

  // put in standby mode
  idle();

  return 1;
}

void LoRa2::end()
{
  // put in sleep mode
  sleep();
}

i16 LoRa2::beginPacket( i16 implicit_header )
{
  // put in standby mode
  idle();

  if ( implicit_header )
    implicitHeaderMode();
  else
    explicitHeaderMode();

  // reset FIFO address and paload length
  writeByte( REG_FIFO_ADDR_PTR, 0 );
  writeByte( REG_PAYLOAD_LENGTH, 0 );

  return 1;
}

i16 LoRa2::endPacket()
{
  // put in TX mode
  writeByte( REG_OP_MODE, MODE_LONG_RANGE_MODE | MODE_TX );

  // wait for TX done
  while ( (readByte( REG_IRQ_FLAGS ) & IRQ_TX_DONE_MASK) == 0 )
    ;//yield();

  // clear IRQ's
  writeByte( REG_IRQ_FLAGS, IRQ_TX_DONE_MASK );

  return 1;
}

i16 LoRa2::parsePacket( i16 size )
{
  i16 irq_flags = readByte( REG_IRQ_FLAGS );

  if ( size > 0 )
  {
    implicitHeaderMode();
    writeByte( REG_PAYLOAD_LENGTH, size & 0xff );
  } else
  {
    explicitHeaderMode();
  }

  // clear IRQ's
  writeByte( REG_IRQ_FLAGS, irq_flags );

  if ( (irq_flags & IRQ_RX_DONE_MASK) && (irq_flags & IRQ_PAYLOAD_CRC_ERROR_MASK) == 0 )
  {
    // received a packet
    _packetIndex = 0;

    // read packet length
    i16 packet_len = 0;

    if ( _implicitHeaderMode )
      packet_len = readByte( REG_PAYLOAD_LENGTH );
    else
      packet_len = readByte( REG_RX_NB_BYTES );

    // set FIFO address to current RX address
    u8 byte = readByte( REG_FIFO_RX_CURRENT_ADDR );
    writeByte( REG_FIFO_ADDR_PTR, byte );

    // put in standby mode
    idle();

    return packet_len;
  }

  u8 byte = readByte( REG_OP_MODE );
  if ( byte == (MODE_LONG_RANGE_MODE | MODE_RX_SINGLE) )
    return 0;

  // not currently in RX mode

  // reset FIFO address
  writeByte( REG_FIFO_ADDR_PTR, 0 );

  // put in single RX mode
  writeByte( REG_OP_MODE, MODE_LONG_RANGE_MODE | MODE_RX_SINGLE );

  return 0;
}

i16 LoRa2::packetRssi()
{
  u8 byte = readByte( REG_PKT_RSSI_VALUE );
  u8 b2 = _frequency < 868E6
      ? 164
      : 157;

  return byte - b2;
}

float LoRa2::packetSnr()
{
  u8 byte = readByte( REG_PKT_SNR_VALUE );
  return ((i8)byte) * 0.25f;
}

u16 LoRa2::write( u8 byte )
{
  return write( &byte, 1 );
}

u16 LoRa2::write( u8 const *buf, u16 size )
{
  i16 cur_len = readByte( REG_PAYLOAD_LENGTH );

  // check size
  if ( (cur_len + size) > MAX_PKT_LENGTH ) // TODO
    size = MAX_PKT_LENGTH - cur_len;

  // write data
  for ( u16 i = 0; i < size; i++ )
    writeByte( REG_FIFO, buf[i] );

  // update length
  writeByte( REG_PAYLOAD_LENGTH, cur_len + size );

  return size;
}

i16 LoRa2::available()
{
  u8 byte = readByte( REG_RX_NB_BYTES );
  return byte - _packetIndex;
}

i16 LoRa2::read()
{
  if ( !available() )
    return -1;

  _packetIndex++;

  u8 byte = readByte( REG_FIFO );
  return byte;
}

i16 LoRa2::peek()
{
  if ( !available() )
    return -1;

  // store current FIFO address
  i16 current_address = readByte( REG_FIFO_ADDR_PTR );

  // read
  u8 byte = readByte( REG_FIFO );

  // restore FIFO address
  writeByte( REG_FIFO_ADDR_PTR, current_address );

  return byte;
}

void LoRa2::flush()
{
}

void LoRa2::onReceive( void (*callback)(i16) )
{
  _onReceive = callback;

  if ( callback )
  {
    writeByte( REG_DIO_MAPPING_1, 0x00 );
    attachInterrupt( _dio0, LoRa2::onDio0Rise, RISING );
  } else
  {
    detachInterrupt( _dio0 );
  }
}

void LoRa2::receive( i16 size )
{
  if ( size > 0 )
  {
    implicitHeaderMode();
    writeByte( REG_PAYLOAD_LENGTH, size & 0xff );
  } else
  {
    explicitHeaderMode();
  }

  writeByte( REG_OP_MODE, MODE_LONG_RANGE_MODE | MODE_RX_CONTINUOUS );
}

void LoRa2::idle()
{
  writeByte( REG_OP_MODE, MODE_LONG_RANGE_MODE | MODE_STDBY );
}

void LoRa2::sleep()
{
  writeByte( REG_OP_MODE, MODE_LONG_RANGE_MODE | MODE_SLEEP );
}

void LoRa2::setTxPowerRFO( i16 level )//default: PA_OUTPUT_PA_BOOST_PIN
{
  const i16 MIN_RFO_LEVEL = 0;
  const i16 MAX_RFO_LEVEL = 14;

  toRange( level, MIN_RFO_LEVEL, MAX_RFO_LEVEL );

  writeByte( REG_PA_CONFIG, 0x70 | level );
}

void LoRa2::setTxPowerPaBoost( i16 level )
{
  const i16 MIN_PA_BOOST_LEVEL = 2;
  const i16 MAX_PA_BOOST_LEVEL = 17;

  toRange( level, MIN_PA_BOOST_LEVEL, MAX_PA_BOOST_LEVEL );

  writeByte( REG_PA_CONFIG, PA_BOOST | (level - 2) );
}

void LoRa2::setFrequency( i32 frequency )
{
  _frequency = frequency;

  uint64_t frf = ((uint64_t)frequency << 19) / 32000000;

  // TODO: use writeThreeBytes
  writeByte( REG_FRF_MSB, (u8)(frf >> 16) );
  writeByte( REG_FRF_MID, (u8)(frf >>  8) );
  writeByte( REG_FRF_LSB, (u8)(frf      ) );
}

void LoRa2::setSpreadingFactor( i16 spreading_factor )
{
  const i16 MIN_SPREADING_FACTOR = 6;
  const i16 MAX_SPREADING_FACTOR = 12;

  toRange( spreading_factor, MIN_SPREADING_FACTOR, MAX_SPREADING_FACTOR );

  if ( spreading_factor == MIN_SPREADING_FACTOR )
  {
    writeByte( REG_DETECTION_OPTIMIZE , 0xc5 );
    writeByte( REG_DETECTION_THRESHOLD, 0x0c );
  } else
  {
    writeByte( REG_DETECTION_OPTIMIZE , 0xc3 );
    writeByte( REG_DETECTION_THRESHOLD, 0x0a );
  }

  u8 byte = readByte( REG_MODEM_CONFIG_2 );

  writeByte( REG_MODEM_CONFIG_2, (byte & 0x0f) | ((spreading_factor << 4) & 0xf0) );
}

void LoRa2::setSignalBandwidth( i32 band_width )
{
  i16 bw;

  if ( band_width <=  7.8E3  ) bw = 0; else
  if ( band_width <= 10.4E3  ) bw = 1; else
  if ( band_width <= 15.6E3  ) bw = 2; else
  if ( band_width <= 20.8E3  ) bw = 3; else
  if ( band_width <= 31.25E3 ) bw = 4; else
  if ( band_width <= 41.7E3  ) bw = 5; else
  if ( band_width <= 62.5E3  ) bw = 6; else
  if ( band_width <=  125E3  ) bw = 7; else
  if ( band_width <=  250E3  ) bw = 8; else
  /*if ( band_width > 250E3 )*/ bw = 9;

  u8 byte = readByte( REG_MODEM_CONFIG_1 );
  writeByte( REG_MODEM_CONFIG_1, (byte & 0x0f) | (bw << 4) );
}

void LoRa2::setCodingRate4( i16 denominator )
{
  const i16 MIN_DENOMINATOR = 5;
  const i16 MAX_DENOMINATOR = 8;

  toRange( denominator, MIN_DENOMINATOR, MAX_DENOMINATOR );

  i16 coding_rate = denominator - 4;

  u8 byte = readByte( REG_MODEM_CONFIG_1 );
  writeByte( REG_MODEM_CONFIG_1, (byte & 0xf1) | (coding_rate << 1) );
}

void LoRa2::setPreambleLength( i32 length )
{
  // TODO: use writeWord
  writeByte( REG_PREAMBLE_MSB, (u8)(length >> 8) );
  writeByte( REG_PREAMBLE_LSB, (u8)(length     ) );
}

void LoRa2::setSyncWord( i16 sync_word )
{
  writeByte( REG_SYNC_WORD, sync_word );
}

void LoRa2::enableCrc()
{
  u8 byte = readByte( REG_MODEM_CONFIG_2 );
  writeByte( REG_MODEM_CONFIG_2, byte | 0x04 );
}

void LoRa2::disableCrc()
{
  u8 byte = readByte( REG_MODEM_CONFIG_2 );
  writeByte( REG_MODEM_CONFIG_2, byte & 0xfb );
}

u8 LoRa2::random()
{
  return readByte( REG_RSSI_WIDEBAND );
}
/*
void LoRa2::setSPIFrequency( u32 frequency )
{
  _spiSettings = SPISettings( frequency, MSBFIRST, SPI_MODE0 );
}
*/
void LoRa2::logAllRegisters()
{
  logg( "---------------------------------------- All registers:" );

  for ( u8 i = 0; i < 128; i++ )
  {
    u8 byte = readByte( i );

    logg( "%x: %x", i, byte );
  }
}

void LoRa2::explicitHeaderMode()
{
  _implicitHeaderMode = 0;

  u8 byte = readByte( REG_MODEM_CONFIG_1 );
  writeByte( REG_MODEM_CONFIG_1, byte & 0xfe );
}

void LoRa2::implicitHeaderMode()
{
  _implicitHeaderMode = 1;

  u8 byte = readByte( REG_MODEM_CONFIG_1 );
  writeByte( REG_MODEM_CONFIG_1, byte | 0x01 );
}

void LoRa2::handleDio0Rise()
{
  i16 irq_flags = readByte( REG_IRQ_FLAGS );

  // clear IRQ's
  writeByte( REG_IRQ_FLAGS, irq_flags );

  if ( (irq_flags & IRQ_PAYLOAD_CRC_ERROR_MASK) == 0 )
  {
    // received a packet
    _packetIndex = 0;

    // read packet length
    i16 packet_len = _implicitHeaderMode
        ? readByte( REG_PAYLOAD_LENGTH )
        : readByte( REG_RX_NB_BYTES    );

    // set FIFO address to current RX address
    u8 byte = readByte( REG_FIFO_RX_CURRENT_ADDR );
    writeByte( REG_FIFO_ADDR_PTR, byte );

    if ( _onReceive )
      _onReceive( packet_len );

    // reset FIFO address
    writeByte( REG_FIFO_ADDR_PTR, 0 );
  }
}

u8 LoRa2::readByte( u8 address )
{
  u8 addr = (u8)address;
  addr &= 0x7F;
  return spi.readByteFromReg( addr );

  //return singleTransfer( address & 0x7f, 0x00 );
}

void LoRa2::writeByte( u8 address, u8 value )
{
  u8 addr = (u8)address;
  addr |= 0x80;

  spi.writeByteToReg( addr, value );

  //singleTransfer( address | 0x80, value );
}
/*
u8 LoRa2::singleTransfer( u8 address, u8 value )
{
  spi.chipSelect();

  //u8 buf[2];
  //buf[0] = address;
  //buf[1] = value;

  SPI.beginTransaction( _spiSettings );

  SPI.transfer( address );
  u8 response = SPI.transfer( value );

  SPI.endTransaction();

  spi.chipRelease();

  return response;
}
*/

void LoRa2::onDio0Rise()
{
  _instance->handleDio0Rise();
}

#endif // USE_LORA2
