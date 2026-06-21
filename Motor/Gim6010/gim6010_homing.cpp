#include "gim6010.h"
#include "Dbg/dbg.h"

//!!#ifdef USE_GIM6010

#include <MotorState/motor_state.h>


bool Gim6010::homeToHardStop( HomingConfig const & cfg )
{
  logg( "Gim6010::homeToHardStop()  node_id %d  mode %d", node_id, mode );

  u8 motor_id = node_id - 1;

  if ( !isInClosedLoop() )
  {
    logErr( "homing: not in closed loop" );
    return false;
  }

  bool need_current = (cfg.detect != HomingDetect::VELOCITY);

  // Soft contact: low current + high speed mode
  setLimits( cfg.run_vel_limit, cfg.push_current_A );
  setModeVelocity();

  MotorState const & m = motors_snapshot[motor_id];
  takeOneMotorSnapshot( motor_id );
  float start_pos = m.encoder.pos;
  float stop_pos = start_pos;

  setVelocity( cfg.homing_dir * cfg.homing_vel );

  u32  t0          = HAL_GetTick();
  u32  stall_since = 0;    // 0 => not in stop position
  bool has_moved   = false;
  bool iq_seen     = false;
  bool ok          = false;

  u32 last_iq_request_time = 0;

  while ( (HAL_GetTick() - t0) < cfg.timeout )
  {
    HAL_Delay( 10 );
    u32 now = HAL_GetTick();

    if ( need_current && (now - last_iq_request_time) > 10 )
    {
      requestIq();
      last_iq_request_time = now;
    }

    takeOneMotorSnapshot( motor_id );

    if ( now - m.encoder.last_t > 50 ) // no fresh encoder data
      continue;

    // fault during homing?
    if ( m.heartbeat.axis_state != (u8)Gim6010_AxisState::CLOSED_LOOP_CONTROL
      || m.heartbeat.axis_error != 0 )
    {
      logErr( "homing: axis dropped.  state %d  err 0x%08lX", m.heartbeat.axis_state, m.heartbeat.axis_error );
      break;
    }

    float pos = m.encoder.pos;
    float vel = m.encoder.vel;

    logg( "  pos %0.3f  vel %0.3f", pos, vel );

    if ( fabsf( pos - start_pos ) > cfg.max_travel_turns ) // stopper not found
    {
      logErr( "homing: max travel exceeded, stop not found" );
      break;
    }

    if ( fabsf( vel ) > cfg.stall_vel )
      has_moved = true;

    // Current freshness + protection against "current not coming"
    bool iq_is_fresh = (now - m.iq.last_t) <= 50;

    if ( iq_is_fresh )
      iq_seen = true;

    if ( need_current && !iq_seen && (now - t0) > cfg.startup_ms )
    {
      logErr( "homing: no Iq data (enable iq_rate_ms or use VELOCITY detect)" );
      break;
    }

    if ( (now - t0) < cfg.startup_ms )
      continue;

    // signs (evidences) of contact
    bool vel_stalled  = fabsf( vel ) <= cfg.stall_vel;
    bool current_high = iq_is_fresh && (fabsf( m.iq.measured ) >= cfg.stall_current_A);

    bool is_contact;
    switch ( cfg.detect )
    {
    case HomingDetect::VELOCITY: is_contact = vel_stalled;                   break;
    case HomingDetect::CURRENT:  is_contact = current_high;                  break;
    default:                     is_contact = vel_stalled && current_high;   break;  // BOTH
    }

    // For 'speed' methods, we require that the motor actually move first
    if ( cfg.detect != HomingDetect::CURRENT && !has_moved )
      is_contact = false;

    if ( !is_contact )
    {
      stall_since = 0;
      continue;
    }

    if ( stall_since == 0 ) // the STOP began
      stall_since = now;

    if ( now - stall_since < cfg.stall_dwell_ms )
      continue;

    // candidate for Stopper - but lets check that we actually traveled the path
    stop_pos = pos;
    if ( fabsf( stop_pos - start_pos ) < cfg.min_travel_turns )
    {
      // This is NOT the stopper: the motor does not move (low current/fault/mechanics)
      logErr( "homing: stalled too close to start (%.3f turns) -- motor not moving",
              fabsf( stop_pos - start_pos ) );
      break;
    }

    // the Stopper found!
    ok = true;
    break;
  }

  stopSpeed();
  if ( !ok )
  {
    setLimits( cfg.run_vel_limit, cfg.run_current_A );
    logErr( "homing: FAILED" );
    return false;
  }

  // Stopper confirmed, calculating the zero position
  // snap to the nearest index (1 index = 1 motor revolution)
  float snapped = roundf( stop_pos - cfg.index_phase_turns ) + cfg.index_phase_turns;

  // Calculate angle_addon so that setAngle(stop_angle_deg) == snapped
  float sign  = is_inverted ? -1.0f : 1.0f;
  angle_addon = snapped * (360.0f / gear_ratio) - sign * cfg.stop_angle_deg;

  logg( "homing OK:  stop_pos %0.4f  snapped %0.4f  addon %0.3f  Iq %.2f", stop_pos, snapped, angle_addon, m.iq.measured );

  // ВАЖНО: первый ход после хоуминга — на НИЗКОМ vel_limit, не на полном.
  setLimits( cfg.post_home_vel_limit, cfg.run_current_A );
  setModePosition();
  setAngleDeg( cfg.stop_angle_deg ); // hold the Stopper position

  waitForTargetAngle();
  setLimits( cfg.run_vel_limit, cfg.run_current_A ); // normal limits
  return true;
}

//!!#endif // USE_GIM6010
