#include "odrive_can_rx.h"
#include <string.h>


// Command ids of the frames a drive sends (ODrive CAN protocol: frame id = node_id << 5 | cmd_id).
static const uint8_t CMD_HEARTBEAT             = 0x01;
static const uint8_t CMD_GET_ERROR             = 0x03;   // ODrive 0.5 protocol: Motor_Error (genuine 0.6: Active_Errors, Disarm_Reason) - diagnostics only
static const uint8_t CMD_GET_ENCODER_ERROR     = 0x04;   // ODrive 0.5 protocol: Encoder_Error                                           - diagnostics only
static const uint8_t CMD_GET_ENCODER_ESTIMATES = 0x09;
static const uint8_t CMD_GET_ENCODER_COUNT     = 0x0A;   // ODrive 0.5 protocol: Shadow_Count, Count_in_CPR (i32, i32)                   - diagnostics only
static const uint8_t CMD_GET_IQ                = 0x14;   // Iq_Setpoint, Iq_Measured (f32, f32)
static const uint8_t CMD_BUS_VOLTAGE_CURRENT   = 0x17;


extern "C" {

void odriveCanRxFifo0( FDCAN_HandleTypeDef* hfdcan, uint8_t bus, uint32_t rx_fifo0_its )
{
  if ( bus >= CAN_BUS_COUNT )
    return;

  CanStatistics * stat = &can_statistics[bus];

  ++stat->rx_irq_count;

  // HAL hands the FIFO-level flags to THIS callback (they are part of FDCAN_RX_FIFO0_MASK), never to HAL_FDCAN_ErrorStatusCallback():
  // counted there, "FIFO full" and "message lost" stayed at zero whatever happened.
  if ( rx_fifo0_its & FDCAN_IT_RX_FIFO0_FULL         ) ++stat->it_fifo_full;
  if ( rx_fifo0_its & FDCAN_IT_RX_FIFO0_MESSAGE_LOST ) ++stat->it_msg_lost;

  // No early return when NEW_MESSAGE is not among the flags: after "full" / "message lost" the FIFO has to be emptied all the same.

  FDCAN_RxHeaderTypeDef header;
  uint8_t data[8];

  // The fill level is checked first: HAL_FDCAN_GetRxMessage() on an EMPTY FIFO returns an error AND sets
  // ErrorCode |= HAL_FDCAN_ERROR_FIFO_EMPTY - and with a non-zero ErrorCode HAL calls HAL_FDCAN_ErrorCallback() at the end of every interrupt.
  while ( HAL_FDCAN_GetRxFifoFillLevel( hfdcan, FDCAN_RX_FIFO0 ) > 0
       && HAL_FDCAN_GetRxMessage( hfdcan, FDCAN_RX_FIFO0, &header, data ) == HAL_OK )
  {
    ++rx_frames_by_bus[bus];
    ++stat->rx_frame_count;

    if ( header.IdType      != FDCAN_STANDARD_ID
      || header.RxFrameType != FDCAN_DATA_FRAME )
    {
      ++stat->rx_ignored_count;
      continue;
    }

    if ( header.DataLength != FDCAN_DLC_BYTES_8 )
    {
      ++stat->rx_bad_len_count;
      continue;
    }

    uint8_t cmd_id   = (uint8_t)(header.Identifier & 0x1F);
    uint8_t node_id  = (uint8_t)(header.Identifier >> 5);
    uint8_t motor_id = motorSlot( bus, node_id );

    if ( motor_id >= MOTORS_COUNT )
    {
      ++stat->rx_motor_bad_id;
      continue;
    }

    uint32_t now = HAL_GetTick();
    stat->last_rx_tick = now;

    MotorState * motor = motors + motor_id;

    switch( cmd_id )
    {
    case CMD_HEARTBEAT:
      ++stat->rx_heartbeats_count;
      motor->heartbeat.last_t = now;
      memcpy( &motor->heartbeat.axis_error, &data[0], 4 );
      motor->heartbeat.axis_state = data[4];
      memcpy( motor->heartbeat.extra, &data[5], 3 );
      break;

    case CMD_GET_ENCODER_ESTIMATES:
      ++stat->rx_encoder_estimates_count;
      motor->encoder.last_t = now;
      memcpy( &motor->encoder.pos, &data[0], 4 );
      memcpy( &motor->encoder.vel, &data[4], 4 );
      break;

    case CMD_BUS_VOLTAGE_CURRENT:
      ++stat->rx_volage_current_count;
      motor->bus.last_t = now;
      memcpy( &motor->bus.voltage, &data[0], 4 );
      memcpy( &motor->bus.current, &data[4], 4 );
      break;

    case CMD_GET_IQ:
      ++stat->rx_iq_count;
      motor->iq.last_t = now;
      memcpy( &motor->iq.setpoint, &data[0], 4 );
      memcpy( &motor->iq.measured, &data[4], 4 );
      break;

    // Answers to the read-only diagnostic requests (ODriveAxis::requestDiagnostics()): kept raw, decoded on the C++ side.
    case CMD_GET_ERROR:
    case CMD_GET_ENCODER_ERROR:
    case CMD_GET_ENCODER_COUNT:
      {
        const int r = ( cmd_id == CMD_GET_ERROR )         ? DRIVE_REPLY_GET_ERROR
                    : ( cmd_id == CMD_GET_ENCODER_ERROR ) ? DRIVE_REPLY_GET_ENCODER_ERROR
                    :                                       DRIVE_REPLY_GET_ENCODER_COUNT;
        motor->reply[r].last_t = now;
        memcpy( motor->reply[r].data, data, 8 );
      }
      break;

    default:
      break;
    }
  }
}


// HAL passes only three flags here (FDCAN_ERROR_STATUS_MASK): error warning, error passive, bus-off.
// FIFO full / message lost arrive in HAL_FDCAN_RxFifo0Callback(), the protocol errors - in HAL_FDCAN_ErrorCallback().
void odriveCanErrorStatus( uint8_t bus, uint32_t error_status_its )
{
  if ( bus >= CAN_BUS_COUNT )
    return;

  CanStatistics * stat = &can_statistics[bus];

  if ( error_status_its & FDCAN_IT_ERROR_WARNING ) ++stat->it_error_warning;
  if ( error_status_its & FDCAN_IT_ERROR_PASSIVE ) ++stat->it_error_passive;
  if ( error_status_its & FDCAN_IT_BUS_OFF       ) ++stat->it_bus_off;
}


void odriveCanError( FDCAN_HandleTypeDef* hfdcan, uint8_t bus )
{
  // HAL only ever ORs bits into ErrorCode, and calls this callback for as long as it is non-zero - i.e. on EVERY later interrupt.
  // Take the bits and clear them: one error is then reported once.
  uint32_t err_code = hfdcan->ErrorCode;
  hfdcan->ErrorCode = HAL_FDCAN_ERROR_NONE;

  if ( err_code == HAL_FDCAN_ERROR_NONE || bus >= CAN_BUS_COUNT )
    return;

  CanStatistics * stat = &can_statistics[bus];

  // The protocol errors (PEA / PED) come this way, as bits of ErrorCode.
  if ( err_code & HAL_FDCAN_ERROR_PROTOCOL_ARBT ) ++stat->it_arb_protocol;
  if ( err_code & HAL_FDCAN_ERROR_PROTOCOL_DATA ) ++stat->it_data_protocol;

  for ( uint8_t i = 0; i < HAL_ERROR_CODES_TO_SAVE_COUNT; ++i )
  {
    if ( stat->hal_error_code[i] == 0 )
    {
      stat->hal_error_code[i] = err_code;
      stat->hal_error_code_count[i] = 1;
      return;
    }
    if ( stat->hal_error_code[i] == err_code )
    {
      stat->hal_error_code_count[i]++;
      return;
    }
  }
}

} // extern "C"
