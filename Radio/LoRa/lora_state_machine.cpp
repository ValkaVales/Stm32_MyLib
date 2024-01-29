#include "lora.h"
#include "Dbg/dbg.h"
#include "Common/common.h"
#include "Timer/cur_time.h"


const u8 DEFAULT_MAX_PAYLOAD_LENGTH = 14;//!! 100;


void LoRa::startReceiving()
{
  spi.chipSelect();

  setMode( LoraMode::STANDBY_MODE );
  continueReceiving();

  state = State::Receiving;

  spi.chipRelease();
}

void LoRa::continueReceiving()
{
  writeByte( LoraRegisters::FiFoAddrPtr, rx_base_addr );
  writeByte( LoraRegisters::PayloadLength, is_implicit ? DEFAULT_MAX_PAYLOAD_LENGTH : 0 );

  setMode( LoraMode::RX_CONTINUOUS_MODE );
}

void LoRa::onValidHeader()
{
  //logg( "LoRa::onValidHeader()   state %d", state );

  if ( state != State::Receiving && state != State::ReceivingAck )
  {
    //logErr( "LoRa::onValidHeader()   state is not Receiving or ReceivingAck!" );
    return;
  }

  if ( !is_implicit )
  {
    state = State::LengthParsed;
    return;
  }

  t_valid_header = curMicrosecond();

  // Implicit mode, read the addr of current rx cursor
  spi.chipSelect();

  // remember FifoRxByteAddr
  rx_packet_start_addr = readByte( LoraRegisters::FifoRxByteAddr );

  spi.chipRelease();
  //logg( "   rx_packet_start_addr %d", rx_packet_start_addr );

  state = State::HeaderReceived;
}

void LoRa::onTxDone()
{
  //logg( "LoRa::onTxDone()   state %d", state );

  if ( state != State::Transmitting )
  {
    //logErr( "LoRa::onTxDone()   state is not Transmitting!" );
    return;
  }

  buf_to_send.reset();

  //state = State::AllPacketDataTransmitted;
  spi.chipSelect();
  continueReceiving();
  spi.chipRelease();

  state = buf_to_send.is_important
      ? State::ReceivingAck
      : State::Receiving;
}

bool LoRa::checkCurState()
{
  if ( !is_valid )
    return false;

  switch ( state )
  {
  case State::Idle:
  case State::Receiving:
  case State::ReceivingAck:
    return false;

  case State::HeaderReceived:
    return checkFirstByteReceived();

  case State::LengthParsed:
    return checkRxDone();

  case State::AllPackedDataReceived:
    return false;

  case State::Transmitting:
    checkTxDone();
    return false;

  //case State::AllPacketDataTransmitted:
  //  break;
  }

  return false;
}

bool LoRa::checkFirstByteReceived()
{
  t_first_byte_first_check = curMicrosecond();
  u32 dt = t_first_byte_first_check - t_valid_header;

  spi.chipSelect();

  // compare rx_byte_addr
  u8 cur_rx_addr = readByte( LoraRegisters::FifoRxByteAddr );
  logg( "checkFirstByteReceived()   rx_packet_start_addr %d   cur_rx_addr %d   t_valid_header %lu   t_first_byte_first_check %lu   dt %lu", rx_packet_start_addr, cur_rx_addr, t_valid_header, t_first_byte_first_check, dt );
  if ( cur_rx_addr == rx_packet_start_addr )
  {
    spi.chipRelease();
    return false;
  }

  // read the first received byte
  writeByte( LoraRegisters::FiFoAddrPtr, rx_packet_start_addr );
  received_payload_length = readByte( LoraRegisters::FiFo );
  //!!logg( "   received_payload_length %d", received_payload_length );

  //
  if ( received_payload_length == 0 || received_payload_length > DEFAULT_MAX_PAYLOAD_LENGTH )
  {
    writeByte( LoraRegisters::IrqFlags, 0xff ); // Clear ALL IRQs
    continueReceiving(); // Back to the Receiving state
    spi.chipRelease();
    state = State::Receiving; // TODO: may be also State::ReceivingAck
    return false;
  }

  // write this len to PayloadLength
  //!!writeByte( LoraRegisters::PayloadLength, received_payload_length + 1 );

  spi.chipRelease();

  //
  state = State::LengthParsed;

  // immediately try to check RxDone flag
  return checkRxDone();
}

void LoRa::checkTxDone()
{
  spi.chipSelect();
  u8 irq_flags = readByte( LoraRegisters::IrqFlags );

  if ( !hasFlag( irq_flags, LoraIrqBits::TxDone ) )
  {
    spi.chipRelease();
    return;
  }

  writeByte( LoraRegisters::IrqFlags, irq_flags ); // Clear all IRQs
  //!!logg( "checkTxDone()" );

  onTxDone();
}

bool LoRa::checkRxDone()
{
  spi.chipSelect();
  u8 irq_flags = readByte( LoraRegisters::IrqFlags );

  if ( !hasFlag( irq_flags, LoraIrqBits::RxDone ) ) // There is no received packet
  {
    spi.chipRelease();
    return false;
  }

  writeByte( LoraRegisters::IrqFlags, irq_flags ); // Clear all IRQs

  //!!logg( "checkRxDone()   rx_packet_start_addr %d   received_payload_length %d", rx_packet_start_addr, received_payload_length );

  bool success = readPayload( irq_flags );
  //logg( "LoRa::checkRxDone(), after readPayload()   success %s", B2STR(success) );
  continueReceiving(); // Immediately go to the Receiving state (but remember, that this->state is State::AllPackedDataReceived! And we need to use this data in buf_received as soon as possible)

  spi.chipRelease();

  if ( success )
  {
    //logg( "returning TRUE from checkRxDone()" );
    state = State::AllPackedDataReceived;
    return true;
  }

  state = State::Receiving; // TODO: may be also State::ReceivingAck
  return false;
}

