#include "lora.h"
#include "lora_consts.h"
#include "Dbg/dbg.h"
#include "Common/common.h"
#include "Timer/cur_time.h"


#ifdef USE_LORA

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
  //setMode( LoraMode::STANDBY_MODE );

  writeByte( LoraRegisters::FiFoAddrPtr, rx_base_addr );
  writeByte( LoraRegisters::PayloadLength, is_implicit ? LORA_DEFAULT_MAX_PAYLOAD_LENGTH : 0 );

  setMode( LoraMode::RX_CONTINUOUS_MODE );
}

void LoRa::checkStateFlags()
{
  u32 prim = __get_PRIMASK(); // Read PRIMASK register, check interrupt status before disable them.
  if ( !prim )      // if interrupts were enabled before...
    __disable_irq(); // ...disable all interrupts

  StateFlags state_flags_copy = state_flags;
  state_flags = StateFlags::None;

  if ( !prim )      // if interrupts were enabled before...
    __enable_irq(); // ...enable interrupts back

  //
  //logg( "Lora::checkStateFlags()   state %d   state_flags %d", state, state_flags_copy );

  if ( txDoneReceived( state_flags_copy) )
    onStateFlag_TxDone();

  if ( validHeaderReceived( state_flags_copy) )
    onStateFlag_ValidHeader();
}

void LoRa::onStateFlag_ValidHeader()
{
  //logg( "LoRa::onStateFlag_ValidHeader()   state %d", state );

  if ( state != State::Receiving )
  {
    //logErr( "LoRa::onStateFlag_ValidHeader()   state is not Receiving!" );
    return;
  }

  if ( !is_implicit )
  {
    state = State::LengthParsed;
    return;
  }

  //t_valid_header = curMicrosecond();

  // Implicit mode, read the addr of current rx cursor
  spi.chipSelect();

  // remember FifoRxByteAddr
  rx_packet_start_addr = readByte( LoraRegisters::FifoRxByteAddr );

  spi.chipRelease();
  //logg( "   rx_packet_start_addr %d", rx_packet_start_addr );

  state = State::HeaderReceived;
}

void LoRa::onStateFlag_TxDone()
{
  //logg( "LoRa::onStateFlag_TxDone()   state %d", state );

  if ( state != State::Transmitting )
  {
    //logErr( "LoRa::onStateFlag_TxDone()   state is not Transmitting!" );
    return;
  }

  buf_to_send.reset();

  spi.chipSelect();
  continueReceiving();
  spi.chipRelease();

  //if ( buf_to_send.is_important ) ...

  state = State::Receiving;
}

bool LoRa::checkCurState()
{
  if ( !is_valid )
    return false;

  //State was_state = state; // for DEBUG only
  //logg( "LoRa::checkCurState()   state %d", state );
  checkStateFlags(); // process TxDone or ValidHeader events
  //logg( "  was_state %d,    after checkStateFlags()   state %d  is_implicit %s", was_state, state, B2STR(is_implicit) );

  switch ( state )
  {
  case State::Idle:
    return false;

  case State::Receiving:
    if ( !is_implicit )
      return checkRxDone();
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
  }

  return false;
}

//#define LORA_AWAIT_FIRST_BYTE

bool LoRa::checkFirstByteReceived() // Used only in Implicit mode
{
  //const u16 N = 250;
  //static u16 dts[N];
  //static u16 idx = 0;

  //t_first_byte_first_check = curMicrosecond();
  //u32 dt = t_first_byte_first_check - t_valid_header;

  spi.chipSelect();

  // compare rx_byte_addr
#ifdef LORA_AWAIT_FIRST_BYTE
  u8 cur_rx_addr = rx_packet_start_addr;
  while ( cur_rx_addr < rx_packet_start_addr + LORA_MY_HEADER_SIZE )
  {
    cur_rx_addr = readByte( LoraRegisters::FifoRxByteAddr );
    //spi.chipRelease();
    //return false;
  }

  u32 t_first_byte_received = curMicrosecond();
  u32 dt2 = t_first_byte_received - t_valid_header;

  //logg( "checkFirstByteReceived()   rx_packet_start_addr %d   cur_rx_addr %d   t_valid_header %lu   t_first_byte_first_check %lu   t_first_byte_received %lu   dt %lu   dt2 %lu",
  //    rx_packet_start_addr, cur_rx_addr, t_valid_header, t_first_byte_first_check, t_first_byte_received, dt, dt2 );
#else
  u8 cur_rx_addr = readByte( LoraRegisters::FifoRxByteAddr );
  /*if ( idx >= N )
  {
    idx = 0;
    logg( "checkFirstByteReceived()   rx_packet_start_addr %d   cur_rx_addr %d   t_valid_header %lu   t_first_byte_first_check %lu   dt %lu", rx_packet_start_addr, cur_rx_addr, t_valid_header, t_first_byte_first_check, dt );
    for ( u16 i = 0; i < N; ++i )
      logg( "   i %u   dt[i] %lu", i, dts[i] );
  } else
  {
    dts[idx++] = dt;
  }*/

  if ( cur_rx_addr < rx_packet_start_addr + LORA_MY_HEADER_SIZE )
  {
    spi.chipRelease();
    return false;
  }
#endif

  //logg( "checkFirstByteReceived()" );

  // read the first received byte
  writeByte( LoraRegisters::FiFoAddrPtr, rx_packet_start_addr );
  received_payload_length = readByte( LoraRegisters::FiFo );
  u8 second_length        = readByte( LoraRegisters::FiFo );

  second_length = ~second_length;
  logg( "   received_payload_length %d", received_payload_length );

  //
  if ( received_payload_length == 0
    || received_payload_length > LORA_DEFAULT_MAX_PAYLOAD_LENGTH
    || received_payload_length != second_length )
  {
    writeByte( LoraRegisters::IrqFlags, 0xff ); // Clear ALL IRQs
    continueReceiving(); // Back to the Receiving state
    spi.chipRelease();
    state = State::Receiving;
    return false;
  }

  // write this len to PayloadLength (to limit receiving bytes)
  u8 packet_len = LORA_MY_HEADER_SIZE + received_payload_length;
  logg( "checkFirstByteReceived() packet_len %u", packet_len );

  //if ( cur_rx_addr < LORA_DEFAULT_MAX_PAYLOAD_LENGTH )
    writeByte( LoraRegisters::PayloadLength, packet_len );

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

  writeByte( LoraRegisters::IrqFlags, 0xff );//irq_flags ); // Clear all IRQs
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

  writeByte( LoraRegisters::IrqFlags, 0xff );//irq_flags ); // Clear all IRQs

  logg( "checkRxDone()   rx_packet_start_addr %d   received_payload_length %d", rx_packet_start_addr, received_payload_length );

  bool success = readPayload( irq_flags );
  //logg( "LoRa::checkRxDone(), after readPayload()   success %s", B2STR(success) );
  continueReceiving(); // Immediately go to the Receiving state (but remember, that this->state is State::AllPackedDataReceived! And we need to use this data in buf_received as soon as possible)

  spi.chipRelease();

  if ( success )
  {
    //logg( "returning TRUE from checkRxDone()" );
    state = State::AllPackedDataReceived; // This means that we should use data in buf_received as soon as possible
    return true;
  }

  state = State::Receiving;
  return false;
}

#endif // USE_LORA

