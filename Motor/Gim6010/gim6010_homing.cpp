#include "gim6010.h"
#include "Dbg/dbg.h"
#include <cmath>

//!!#ifdef USE_GIM6010

#include <MotorState/motor_state.h>


bool Gim6010::driveToHardStop( HomingConfig const & cfg, float dir, float & out_stop_pos_turns )
{
  logg( "Gim6010::driveToHardStop()  node_id %d  dir %+0.0f  mode %d", node_id, dir, mode );

  if ( !isInClosedLoop() )
  {
    logErr( "homing: not in closed loop" );
    return false;
  }

  const u8 motor_id = motorId();

  bool need_current = (cfg.detect != HomingDetect::VELOCITY);

  // Soft contact: low current + high speed mode
  if ( !setLimitsDegSimple( cfg.run_velocity_limit_deg_s, cfg.push_current_A ) )
  {
    logErr( "homing: failed to configure velocity mode (setLimitsDeg)" );
    requestStateIdle();
    return false;
  }
  
  if ( !setModeVelocity() )
  {
    logErr( "homing: failed to configure velocity mode (setModeVelocity)" );
    requestStateIdle();
    return false;
  }

  MotorState const & m = motors_snapshot[motor_id];
  takeOneMotorSnapshot( motor_id );
  float start_pos = m.encoder.pos;

  if ( !setVelocityDeg( dir * cfg.homing_velocity_deg_s ) )
  {
    logErr( "homing: failed to start motion (setVelocityDeg)" );
    requestStateIdle();
    return false;
  }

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

    //logg( "  pos %0.3f  vel %0.3f", pos, vel );

    const float traveled_deg = fabsf(pos - start_pos) * 360.0f / gear_ratio;
    if ( traveled_deg > cfg.max_travel_deg ) // stopper not found
    {
      logErr( "homing: max travel exceeded, stop not found   traveled_deg %0.2f", traveled_deg );
      break;
    }

    const float joint_velocity_deg_s  = fabsf(vel) * 360.0f / gear_ratio;
    if ( joint_velocity_deg_s > cfg.stall_velocity_deg_s )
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
    const bool velocity_stalled = joint_velocity_deg_s <= cfg.stall_velocity_deg_s;
    const bool current_high = iq_is_fresh && (fabsf( m.iq.measured ) >= cfg.stall_current_A);

    bool is_contact;
    switch ( cfg.detect )
    {
    case HomingDetect::VELOCITY: is_contact = velocity_stalled;                 break;
    case HomingDetect::CURRENT:  is_contact = current_high;                     break;
    default:                     is_contact = velocity_stalled && current_high; break;  // BOTH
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
    if ( traveled_deg < cfg.min_travel_deg )
    {
      // This is NOT the stopper: the motor does not move (low current/fault/mechanics)
      logErr( "homing: stalled too close to start (%.2f deg) -- motor not moving", traveled_deg );
      break;
    }

    // the Stopper found!
    out_stop_pos_turns = pos;
    ok = true;
    break;
  }

  bool safely_stopped = stopVelocity();

  takeOneMotorSnapshot( motor_id );
  const float hold_deg = motorTurnsToJointAngleDeg( m.encoder.pos );
  logg( "motor turns %0.3f   hold_deg %0.2f", m.encoder.pos, hold_deg );

  safely_stopped = setModePosition()       && safely_stopped;
  safely_stopped = setAngleDeg( hold_deg ) && safely_stopped; // hold where we stopped

  if ( !safely_stopped )
  {
    logErr( "homing: failed to stop/hold safely; requesting IDLE" );
    requestStateIdle();
    return false;
  }

  return ok;
}


bool Gim6010::homeToHardStop( HomingConfig const & cfg )
{
  logg( "Gim6010::homeToHardStop()  node_id %d  mode %d", node_id, mode );

  float stop_pos = 0.0f;
  if ( !driveToHardStop( cfg, cfg.homing_dir, stop_pos ) )
  {
    if ( !setLimitsDegSimple( cfg.run_velocity_limit_deg_s, cfg.run_current_A ) )
      requestStateIdle();

    logErr( "homing: FAILED" );
    return false;
  }

  // Stopper confirmed, calculating the zero position
  // snap to the nearest index (1 index = 1 motor revolution)
  float snapped = roundf( stop_pos - cfg.index_phase_motor_turns ) + cfg.index_phase_motor_turns;

  // Calculate angle_addon so that setAngle(stop_angle_deg) == snapped.
  // joint = sign * motor_deg - addon  =>  addon = sign * snapped_deg - stop_angle_deg
  float sign  = is_inverted ? -1.0f : 1.0f;
  angle_addon_deg = sign * snapped * (360.0f / gear_ratio) - cfg.stop_angle_deg;

  invalidateTargetCache();

  logg( "homing OK:  stop_pos %0.3f  snapped %0.4f  addon %0.2f", stop_pos, snapped, angle_addon_deg );

  // IMPORTANT: the first move after homing is on LOW vel_limit, not full.
  if ( !setLimitsDegSimple( cfg.post_home_velocity_limit_deg_s, cfg.run_current_A ) )
  {
    logErr( "homing FAILED   (setLimitsDeg)" );
    requestStateIdle();
    return false;
  }

  if ( !setModePosition() )
  {
    logErr( "homing FAILED   (setModePosition)" );
    requestStateIdle();
    return false;
  }

  if ( !setAngleDeg( cfg.stop_angle_deg ) )
  {
    logErr( "homing FAILED   (setAngleDeg)" );
    requestStateIdle();
    return false;
  }

  if ( !waitForTargetAngle() )
    return false;

  return setLimitsDegSimple( cfg.run_velocity_limit_deg_s, cfg.run_current_A ); // normal limits
}


bool Gim6010::findJointStopDeg( HomingConfig const & cfg, float dir, float & out_stop_angle_deg )
{
  logg( "Gim6010::findJointStopDeg()  node_id %d  dir %+0.0f", node_id, dir );

  float stop_pos = 0.0f;
  bool ok = driveToHardStop( cfg, dir, stop_pos );

  // We will restore the standard limits in any case (stubborn/unsuccessful)
  if ( !setLimitsDegSimple( cfg.run_velocity_limit_deg_s, cfg.run_current_A ) )
  {
  	logErr( "setLimitsDeg failed" );
    requestStateIdle();
    return false;
  }

  if ( !ok )
  {
    logErr( "findJointStopDeg: FAILED  node_id %d  dir %+0.0f", node_id, dir );
    return false;
  }

  // DO NOT touch angle_addon_deg: measure the angle in the CURRENT reference frame
  out_stop_angle_deg = motorTurnsToJointAngleDeg( stop_pos );

  logg( "findJointStopDeg OK:  node_id %d  dir %+0.0f  stop_angle %0.2f deg", node_id, dir, out_stop_angle_deg );
  return true;
}

//!!#endif // USE_GIM6010
