#include "my_can.h"
#include <Dbg/dbg.h>
#include <zygo/math/common/scalar.h>
#include <string.h>  // for memcpy (TODO)

using namespace zygo;


//#ifdef USE_MY_CAN

#include "MotorState/motor_state.h"

MyCan::MyCan( FDCAN_HandleTypeDef & hfdcan, uchar bus_index )
  : hfdcan        ( hfdcan )
  , bus_index     ( bus_index )

  , tx_ok         ( 0UL )
  , tx_bad_params ( 0UL )
  , tx_fail       ( 0UL )
  , tx_fifo_full  ( 0UL )

  , tx_dropped_total    ( 0UL )
  , bus_off_recoveries  ( 0UL )
  , last_bus_off_recovery_ms ( 0UL )
  , last_bus_off_log_ms ( 0UL )
{
}

MyCan::~MyCan()
{
}


bool MyCan::start_acceptAll() // Accept-all filter for Standard IDs into FIFO0
{
  FDCAN_FilterTypeDef f = {0};
  f.IdType       = FDCAN_STANDARD_ID;
  f.FilterIndex  = 0;
  f.FilterType   = FDCAN_FILTER_MASK;
  f.FilterConfig = FDCAN_FILTER_TO_RXFIFO0;
  f.FilterID1    = 0x000;   // ID
  f.FilterID2    = 0x000;   // MASK 0 => accept all

  if ( HAL_OK != HAL_FDCAN_ConfigFilter( &hfdcan, &f ) )
  {
    logErr( "HAL_FDCAN_ConfigFilter() failed" );
    return false;
  }

  if ( HAL_OK != HAL_FDCAN_ConfigGlobalFilter( &hfdcan,
      FDCAN_REJECT,         // non-matching standard
      FDCAN_REJECT,         // non-matching extended
      FDCAN_REJECT_REMOTE,  // remote standard
      FDCAN_REJECT_REMOTE   // remote extended
      ) )
  {
    logErr( "HAL_FDCAN_ConfigGlobalFilter() failed" );
    return false;
  }

  if ( HAL_OK != HAL_FDCAN_Start( &hfdcan ) )
  {
    logErr( "HAL_FDCAN_ConfigGlobalFilter() failed" );
    return false;
  }

  activateNotification();

  // The "nothing received for too long" check of checkCanHealth() counts from here, not from tick 0.
  setLastRxTick( bus_index, HAL_GetTick() );

  logAfterStart();
  return true;
}

bool MyCan::recoverFromBusOff()
{
  // Started (HAL_FDCAN_Start() leaves the handle in BUSY) and yet in INIT: only a bus-off does that.
  if ( hfdcan.State != HAL_FDCAN_STATE_BUSY )
    return false;

  if ( ( hfdcan.Instance->CCCR & FDCAN_CCCR_INIT ) == 0U )
    return false;

  // The cleared bit takes a moment to read back as 0 (it is synchronised into the CAN clock domain), and the node needs ~1.5 ms
  // to rejoin anyway: a caller that polls in a tight loop gets one attempt per 10 ms, not thousands.
  const u32 now = HAL_GetTick();
  if ( bus_off_recoveries != 0 && now - last_bus_off_recovery_ms < 10 )
    return false;

  CLEAR_BIT( hfdcan.Instance->CCCR, FDCAN_CCCR_INIT );
  ++bus_off_recoveries;
  last_bus_off_recovery_ms = now;

  // A bus that keeps falling off must not flood the log (and the error panel).
  if ( last_bus_off_log_ms == 0 || now - last_bus_off_log_ms >= 2000 )
  {
    last_bus_off_log_ms = now ? now : 1;
    logErr( "FDCAN%d: BUS-OFF - recovery started (%lu so far)", bus_index + 1, bus_off_recoveries );
  }

  return true;
}

void MyCan::activateNotification()
{
  //HAL_FDCAN_ActivateNotification( &hfdcan, FDCAN_IT_RX_FIFO0_NEW_MESSAGE, 0 );

  HAL_FDCAN_ActivateNotification(
    &hfdcan,
    FDCAN_IT_RX_FIFO0_NEW_MESSAGE |
    FDCAN_IT_RX_FIFO0_FULL |
    FDCAN_IT_RX_FIFO0_MESSAGE_LOST |
    FDCAN_IT_ERROR_WARNING |
    FDCAN_IT_ERROR_PASSIVE |
    FDCAN_IT_BUS_OFF |
    FDCAN_IT_ARB_PROTOCOL_ERROR |
    FDCAN_IT_DATA_PROTOCOL_ERROR,
    0
  );
}

void MyCan::logAfterStart()
{
  HAL_Delay( 200 );

  FDCAN_ProtocolStatusTypeDef ps1 = {};
  FDCAN_ErrorCountersTypeDef  ec1 = {};

  HAL_FDCAN_GetProtocolStatus( &hfdcan, &ps1 );
  HAL_FDCAN_GetErrorCounters ( &hfdcan, &ec1 );

  logg( "FDCAN%d: fifo %lu  state %u  err %08lX  IE %08lX  ILE %08lX  IR %08lX  TEC %lu  REC %lu  LEC %lu  ACT %lu  BO %lu",
      bus_index + 1,
      HAL_FDCAN_GetRxFifoFillLevel( &hfdcan, FDCAN_RX_FIFO0 ),
      hfdcan.State,
      hfdcan.ErrorCode,
      hfdcan.Instance->IE,
      hfdcan.Instance->ILE,
      hfdcan.Instance->IR,
      ec1.TxErrorCnt,
      ec1.RxErrorCnt,
      ps1.LastErrorCode,
      ps1.Activity,
      ps1.BusOff
  );
}

void MyCan::delayWithCANlogs( u32 duration_ms, u32 time_between_health_checks )
{
  logg( "-----------------------------------------" );
  logg( "delayWithCANlogs( %d )", duration_ms );

  u32 t0 = HAL_GetTick();

  while ( (HAL_GetTick() - t0) < duration_ms )
  {
    HAL_Delay( time_between_health_checks );
    checkCanHealth( min2( 200ul, time_between_health_checks ) );
  }
}

void MyCan::checkCanHealth( u32 max_delay_ms, u8 motor_id_to_log )
{
  // This bus only: the counters are kept per bus (see motor_state.h).
  takeCanStatisticsSnapshot( bus_index );
  CanStatistics& cs = can_statistics_snapshot[bus_index];

  logg( "checkCanHealth FDCAN%d  irq %lu  frame %lu   tx_ok %lu  hb %lu  enc %lu  vc %lu  iq %lu  (ignored %lu  bad len %lu  mot bad id %lu)"
      , bus_index + 1
      , cs.rx_irq_count
      , cs.rx_frame_count

      , tx_ok
      , cs.rx_heartbeats_count
      , cs.rx_encoder_estimates_count
      , cs.rx_volage_current_count
      , cs.rx_iq_count

      , cs.rx_ignored_count
      , cs.rx_bad_len_count
      , cs.rx_motor_bad_id
      );

  if ( motor_id_to_log < MOTORS_COUNT )
  {
    //takeOneMotorSnapshot( motor_id_to_log );
    MotorState const & motor = motors_snapshot[motor_id_to_log];
    logg( "  motor_id %d  state %u  err %lu  pos %0.3f  vel %0.3f"
        , motor_id_to_log
        , motor.heartbeat.axis_state
        , motor.heartbeat.axis_error
        , motor.encoder.pos
        , motor.encoder.vel
        );
  }

  if ( tx_fail || tx_fifo_full || tx_bad_params )
  {
    logErr( "FDCAN%d TX: fail %lu, full %lu, bad %lu (full = fifo full, bad = bad params, tx_ok %lu)", bus_index + 1, tx_fail, tx_fifo_full, tx_bad_params, tx_ok );
    tx_bad_params = 0UL;
    tx_fail       = 0UL;
    tx_fifo_full  = 0UL;
  }
  tx_ok = 0UL;

  for ( uint8_t i = 0; i < HAL_ERROR_CODES_TO_SAVE_COUNT; ++i )
  {
    if ( cs.hal_error_code[i] )
      logErr( "FDCAN%d: HAL error 0x%lx (count %lu)", bus_index + 1, cs.hal_error_code[i], cs.hal_error_code_count[i] );
  }

  if ( cs.it_fifo_full
    || cs.it_msg_lost
    || cs.it_error_warning
    || cs.it_error_passive
    || cs.it_bus_off
    || cs.it_arb_protocol
    || cs.it_data_protocol
    )
  {
    // The worst first: on the screen only the beginning fits.
    logErr( "FDCAN%d IRQ: off %lu passive %lu warn %lu lost %lu - bus_off / error_passive / error_warning / msg_lost; fifo_full %lu arb_protocol %lu data_protocol %lu"
        , bus_index + 1
        , cs.it_bus_off
        , cs.it_error_passive
        , cs.it_error_warning
        , cs.it_msg_lost
        , cs.it_fifo_full
        , cs.it_arb_protocol
        , cs.it_data_protocol
        );
  }

  FDCAN_ProtocolStatusTypeDef ps;
  HAL_FDCAN_GetProtocolStatus( &hfdcan, &ps );

  u32 cur_t = HAL_GetTick();
  bool is_dead = ps.BusOff
      || (cur_t - cs.last_rx_tick > max_delay_ms);

  if ( is_dead )
  {
    logErr( "FDCAN%d: no RX for %lu ms, BusOff %lu - restarting the bus (limit %lu ms, cur_t %lu, last_rx_tick %lu)", bus_index + 1, cur_t - cs.last_rx_tick, ps.BusOff, max_delay_ms, cur_t, cs.last_rx_tick );

    HAL_FDCAN_Stop ( &hfdcan );
    HAL_FDCAN_Start( &hfdcan );
    activateNotification();

    setLastRxTick( bus_index, HAL_GetTick() );
  }
}

#if 0
HAL_StatusTypeDef MyCan::sendStd( u8 node_id, u8 command, const u8* data, u8 len, bool is_remote_frame )
{
  u16 id = calcID(node_id, command);

  u8 b[8] = {0};

  if ( data && len )
    memcpy( b, data, (len > 8) ? 8 : len );

  FDCAN_TxHeaderTypeDef txh = {0};

  txh.Identifier          = id;
  txh.IdType              = FDCAN_STANDARD_ID;
  txh.TxFrameType         = is_remote_frame ? FDCAN_REMOTE_FRAME : FDCAN_DATA_FRAME;
  txh.FDFormat            = FDCAN_CLASSIC_CAN;
  txh.BitRateSwitch       = FDCAN_BRS_OFF;
  txh.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
  txh.TxEventFifoControl  = FDCAN_NO_TX_EVENTS;
  txh.DataLength          = FDCAN_DLC_BYTES_8;

  return HAL_FDCAN_AddMessageToTxFifoQ( &hfdcan, &txh, b );
}
#else
HAL_StatusTypeDef MyCan::sendStd( u8 node_id, u8 command, u8 const * data, u8 len, bool is_remote_frame )
{
  if ( node_id > 0x3F || command > 0x1F || len > 8 )
  {
    ++tx_bad_params;
    return HAL_ERROR;
  }

  if ( HAL_FDCAN_GetTxFifoFreeLevel( &hfdcan ) == 0 )
  {
    ++tx_fifo_full;
    ++tx_dropped_total;
    return HAL_BUSY;
  }

  u16 id = calcID( node_id, command );

  static u8 empty[8] = {0};
  u8 * payload = data ? (u8*)data : empty;

  FDCAN_TxHeaderTypeDef txh = {0};

  txh.Identifier          = id;
  txh.IdType              = FDCAN_STANDARD_ID;
  txh.TxFrameType         = is_remote_frame ? FDCAN_REMOTE_FRAME : FDCAN_DATA_FRAME;
  txh.FDFormat            = FDCAN_CLASSIC_CAN;
  txh.BitRateSwitch       = FDCAN_BRS_OFF;
  txh.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
  txh.TxEventFifoControl  = FDCAN_NO_TX_EVENTS;

  static const u32 DLC_BY_LENGTH[9] =
  {
    FDCAN_DLC_BYTES_0,
    FDCAN_DLC_BYTES_1,
    FDCAN_DLC_BYTES_2,
    FDCAN_DLC_BYTES_3,
    FDCAN_DLC_BYTES_4,
    FDCAN_DLC_BYTES_5,
    FDCAN_DLC_BYTES_6,
    FDCAN_DLC_BYTES_7,
    FDCAN_DLC_BYTES_8
  };

  txh.DataLength = DLC_BY_LENGTH[len];
  //txh.DataLength = (u32)(FDCAN_DLC_BYTES_0 + len);

  //txh.DataLength = (len == 8) ? FDCAN_DLC_BYTES_8 :
  //                 (len == 4) ? FDCAN_DLC_BYTES_4 :
  //                              FDCAN_DLC_BYTES_0;

  HAL_StatusTypeDef st = HAL_FDCAN_AddMessageToTxFifoQ( &hfdcan, &txh, payload );

  if ( st == HAL_OK )
    ++tx_ok;
  else
  {
    ++tx_fail;
    ++tx_dropped_total;
    logErr( "FDCAN%d: sendStd() FAILED, st %lx", bus_index + 1, st );
  }

  return st;
}
#endif

HAL_StatusTypeDef MyCan::sendTwoU32( u8 node_id, u8 command, u32 d1, u32 d2 )
{
  uint8_t b[8];

  packLE_u32( &b[0], d1 );
  packLE_u32( &b[4], d2 );

  return sendStd( node_id, command, b, 8 );
}

HAL_StatusTypeDef MyCan::sendU32( u8 node_id, u8 command, u32 d )
{
  uint8_t b[4];
  packLE_u32( &b[0], d );

  return sendStd( node_id, command, b, 4 );
}

HAL_StatusTypeDef MyCan::sendTwoFloats( u8 node_id, u8 command, float f1, float f2 )
{
  uint8_t b[8];

  packLE_f32( &b[0], f1 );
  packLE_f32( &b[4], f2 );

  return sendStd( node_id, command, b, 8 );
}

HAL_StatusTypeDef MyCan::sendFloat( u8 node_id, u8 command, float f )
{
  uint8_t b[4];
  packLE_f32( &b[0], f );

  return sendStd( node_id, command, b, 4 );
}

// -----------------------------------------------------------------------------------------------
void MyCan::packLE_u32( u8 *dst, u32 v )
{
  dst[0] = (u8) v;
  dst[1] = (u8)(v>> 8);
  dst[2] = (u8)(v>>16);
  dst[3] = (u8)(v>>24);
}

void MyCan::packLE_u16( u8 *dst, u16 v )
{
  dst[0] = (u8) v;
  dst[1] = (u8)(v>>8);
}

void MyCan::packLE_i16( u8 *dst, i16 v )
{
  dst[0] = (u8) v;
  dst[1] = (u8)(v>>8);
}

void MyCan::packLE_f32( u8 *dst, float f )
{
  memcpy( dst, &f, 4 );
}

//#endif // USE_MY_CAN
