#include "lora.h"
#include "Dbg/dbg.h"

const u8 DEFAULT_MAX_PAYLOAD_LENGTH = 100;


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
    checkFirstByteReceived();
    return false;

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

void LoRa::checkFirstByteReceived()
{
  spi.chipSelect();

  // compare rx_byte_addr
  u8 cur_rx_addr = readByte( LoraRegisters::FifoRxByteAddr );
  logg( "checkFirstByteReceived()   rx_packet_start_addr %d   cur_rx_addr %d", rx_packet_start_addr, cur_rx_addr );
  if ( cur_rx_addr == rx_packet_start_addr )
  {
    spi.chipRelease();
    return;
  }

  // read the first received byte
  writeByte( LoraRegisters::FiFoAddrPtr, rx_packet_start_addr );
  received_payload_length = readByte( LoraRegisters::FiFo );
  logg( "   received_payload_length %d", received_payload_length );

  // write this len to PayloadLength
  writeByte( LoraRegisters::PayloadLength, received_payload_length );

  spi.chipRelease();

  //
  state = State::LengthParsed;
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
  logg( "checkTxDone()" );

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

  logg( "checkRxDone()   rx_packet_start_addr %d   received_payload_length %d", rx_packet_start_addr, received_payload_length );

  bool success = readPayload( irq_flags );
  continueReceiving(); // Immediately go to the Receiving state (but remember, that this->state is State::AllPackedDataReceived! And we need to use this data in buf_received as soon as possible)

  spi.chipRelease();

  state = success
      ? State::AllPackedDataReceived
      : State::Receiving; // TODO: may be also State::ReceivingAck
  return true;
}

