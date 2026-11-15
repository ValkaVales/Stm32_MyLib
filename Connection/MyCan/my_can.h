#pragma once

#include "main.h"
#include "Config/the_lib_config.hpp"

//!!#ifdef USE_MY_CAN

#include <zygo/core/types.h>
#include "main.h"

using namespace zygo;


class MyCan
{
private:
  FDCAN_HandleTypeDef & hfdcan;
  uchar bus_index;

  u32 tx_ok;
  u32 tx_bad_params;
  u32 tx_fail;
  u32 tx_fifo_full;

  // Never reset (the four above restart at every checkCanHealth()): for periodic reports that must not lose events.
  u32 tx_dropped_total;      // frames refused: TX FIFO full or the HAL call failed
  u32 bus_off_recoveries;
  u32 last_bus_off_recovery_ms;
  u32 last_bus_off_log_ms;

public:
  MyCan( FDCAN_HandleTypeDef & hfdcan, uchar bus_index );
  ~MyCan();

  inline FDCAN_HandleTypeDef * getHandle() { return &hfdcan; }
  inline uchar busIndex() const { return bus_index; }

  bool start_acceptAll(); // Accept-all filter for Standard IDs into FIFO0
  void checkCanHealth( u32 max_delay_ms = 200, u8 motor_id_to_log = 255 );

  // After bus-off the controller sets CCCR.INIT by itself and stays off the bus until software clears that bit - nothing did,
  // so one bus-off was final: no command (and no IDLE request after the fault that follows) reached that bus again.
  // Call it periodically; it costs one register read. Returns true when a recovery has just been started
  // (the controller rejoins after 129 x 11 recessive bits, about 1.5 ms at 1 Mbit/s).
  bool recoverFromBusOff();

  u32 txDroppedTotal()    const { return tx_dropped_total; }
  u32 busOffRecoveries()  const { return bus_off_recoveries; }

  void delayWithCANlogs( u32 duration_ms, u32 time_between_health_checks = 1000 );

  HAL_StatusTypeDef sendStd( u8 node_id, u8 command, u8 const * data, u8 len, bool is_remote_frame = false );

  HAL_StatusTypeDef sendTwoU32( u8 node_id, u8 command, u32 d1, u32 d2 );
  HAL_StatusTypeDef sendU32   ( u8 node_id, u8 command, u32 d );

  HAL_StatusTypeDef sendTwoFloats( u8 node_id, u8 command, float f1, float f2 );
  HAL_StatusTypeDef sendFloat    ( u8 node_id, u8 command, float f );

  static void packLE_u32( u8 *dst, u32 v );
  static void packLE_u16( u8 *dst, u16 v );
  static void packLE_i16( u8 *dst, i16 v );
  static void packLE_f32( u8 *dst, float f );

private:
  static inline u16 calcID( u8 id, u8 cmd_id )
  {
    return (((u16)id) << 5) | (u16)(cmd_id & 0x1F);
  }

  void activateNotification();
  void logAfterStart();
};

//!!#endif // USE_MY_CAN
