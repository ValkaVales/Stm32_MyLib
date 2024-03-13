#include "lora.h"
#include "lora_consts.h"
//#include "MyMath/Common/base.h"
#include "Common/common.h"
#include "Timer/cur_time.h"
#include "Dbg/dbg.h"
#include <memory.h>


#ifdef USE_LORA

void LoRa::doTransmit()
{
  spi.chipSelect();

  //LoraMode was_mode = current_mode;
  setMode( LoraMode::STANDBY_MODE );

  // TODO: check LowBat

  //logg( "LoRa::doTransmit( len %d, buf '%s' )", buf_to_send.len, buf_to_send.buf );

  writeByte( LoraRegisters::FiFoAddrPtr, tx_base_addr );
  writeByte( LoraRegisters::PayloadLength, buf_to_send.len + (is_implicit ? LORA_MY_HEADER_SIZE : 0) );

  if ( is_implicit )
  {
    // write my header (two 'length' bytes)
    u8 len = buf_to_send.len;
    writeByte( LoraRegisters::FiFo,  len );
    writeByte( LoraRegisters::FiFo, ~len );
  }

  writeBytes( LoraRegisters::FiFo, buf_to_send.buf, buf_to_send.len );

  //logg( "LoRa::doTransmit( len %d, buf '%s' )", buf_to_send.len, buf_to_send.buf );

  setMode( LoraMode::TRANSMIT_MODE );
  delayHundredsNano( 1 ); // TODO: maybe remove
/*
  while ( true )
  {
    u8 irq_flags = readByte( LoraRegisters::IrqFlags );
    //logg( "   IrqFlags: %u", irq_flags );

    if ( hasFlag( irq_flags, LoraIrqBits::TxDone ) )
    {
      writeByte( LoraRegisters::IrqFlags, irq_flags ); // Clear all IRQs
      break;
    }

    //delayMicro( 1 );
  }

  setMode( was_mode );
*/
  spi.chipRelease();
}

bool LoRa::readPayload( u8 irq_flags )
{
  memset( buf_receive, 0, LORA_BUF_SIZE );

  //TODO: check ModemStat (ModemStatus bits)

  //
  bool crc_error = hasFlag( irq_flags, LoraIrqBits::PayloadCrcError );
  if ( crc_error )
    return false;

  setMode( LoraMode::STANDBY_MODE );

  if ( !is_implicit )
    received_payload_length = readByte( LoraRegisters::RxNbBytes ); // Only for Explicit mode. In Implicit mode this is NOT known!
  //else
  //{
    //u8 len = readByte( LoraRegisters::PayloadLength );
    //logg( "LoRa::readPayload()   len %d   received_payload_length %d", len, received_payload_length );
  //}

  if ( received_payload_length > LORA_BUF_SIZE )
    return false;

  // TODO: check Frequency Error

  //
  u8 cur_addr = readByte( LoraRegisters::FiFoRxCurrentAddr ); // CurrentAddr points to the LAST packet received
  if ( is_implicit )
    cur_addr += LORA_MY_HEADER_SIZE; // skip my header (two 'length' bytes)

  writeByte( LoraRegisters::FiFoAddrPtr, cur_addr );

  for ( u8 i = 0; i < received_payload_length; ++i )
    buf_receive[i] = readByte( LoraRegisters::FiFo ); // TODO: use readBytes

  //logg( "LoRa::readPayload() FINISHED   received_payload_length %d", received_payload_length );
  return true;
}

ErrType LoRa::getBufReceived( u8 *& buf, u8 & len )
{
  //logg( "LoRa::getBufReceived()   received_payload_length %d   state %d   buf_to_send.len %d", received_payload_length, state, buf_to_send.len );

  if ( !is_valid )
    return ErrType::LORA_INVALID;

  if ( state != State::AllPackedDataReceived )
  {
    logErr( "getBufReceived()  incorrect state %d", state );
    return ErrType::LORA_INCORRECT_STATE;
  }

  buf = buf_receive;
  len = received_payload_length;

  // Check is transmitting queue empty
  if ( buf_to_send.len )
  {
    state = State::Transmitting;
    doTransmit();
    return ErrType::LORA_OK;
  }

  state = State::Receiving;
  return ErrType::LORA_OK;
}

ErrType LoRa::transmitRequest( u8 * data, u8 len, bool is_important )
{
  if ( !is_valid )
    return ErrType::LORA_INVALID;

  //logg( "LoRa::transmitRequest( len %u, is_important %s )   state %d", len, B2STR(is_important), state );
  //logg( "state %d", state );

  if ( len > LORA_VALID_DATA_LEN )
  {
    logErr( "LoRa::transmitRequest( len %u, is_important %s )   len is too big!", len, B2STR(is_important) );
    return ErrType::LORA_INCORRECT_PARAMS;
  }

  buf_to_send.buf = data;
  buf_to_send.len = len;
  buf_to_send.is_important = is_important;

  switch ( state )
  {
  case State::Idle:
  case State::HeaderReceived:
  case State::LengthParsed:
  case State::AllPackedDataReceived:
    // TODO: check if queue not empty
    //logg( "LoRa::transmitRequest()   state %d", state );
    break;

  case State::Transmitting:
    //logg( "LoRa::transmitRequest()   state %d", state );
    return ErrType::LORA_ALREADY_TRANSMITTING;

  case State::Receiving:
    state = State::Transmitting;
    doTransmit();
    break;
  }

  return ErrType::LORA_OK;
}

#endif // USE_LORA
