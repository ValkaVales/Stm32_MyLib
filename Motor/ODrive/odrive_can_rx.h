#pragma once

// The receiving side of the ODrive CAN protocol: what the FDCAN interrupts hand over is decoded into motors[] and
// can_statistics[] (motor_state.h). The HAL callbacks stay in the application (main.c) and only forward here,
// together with the bus index the application gave that FDCAN (the same index as MyCan::busIndex()).
//
//   void HAL_FDCAN_RxFifo0Callback( FDCAN_HandleTypeDef* hfdcan, uint32_t RxFifo0ITs )
//   {
//     odriveCanRxFifo0( hfdcan, busOf( hfdcan ), RxFifo0ITs );
//   }

#include "main.h"
#include "motor_state.h"

#ifdef __cplusplus
extern "C" {
#endif

// Empties RX FIFO 0 and stores every ODrive frame it holds. Called from the interrupt.
void odriveCanRxFifo0( FDCAN_HandleTypeDef* hfdcan, uint8_t bus, uint32_t rx_fifo0_its );

// Error warning / error passive / bus-off: the three flags HAL passes to HAL_FDCAN_ErrorStatusCallback().
void odriveCanErrorStatus( uint8_t bus, uint32_t error_status_its );

// The protocol errors and the rest of hfdcan->ErrorCode (HAL_FDCAN_ErrorCallback()). Clears ErrorCode.
void odriveCanError( FDCAN_HandleTypeDef* hfdcan, uint8_t bus );

#ifdef __cplusplus
} // extern "C"
#endif
