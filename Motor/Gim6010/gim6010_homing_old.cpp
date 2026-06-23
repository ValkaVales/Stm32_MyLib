#include "gim6010.h"
#include "Dbg/dbg.h"

//!!#ifdef USE_GIM6010

#if 0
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
  setLimitsDeg( cfg.run_velocity_limit_deg_s, cfg.push_current_A );
  setModeVelocity();

  MotorState const & m = motors_snapshot[motor_id];
  takeOneMotorSnapshot( motor_id );
  float start_pos = m.encoder.pos;
  float stop_pos = start_pos;

  setVelocityDeg( cfg.homing_dir * cfg.homing_velocity_deg_s );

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
    stop_pos = pos;
    if ( traveled_deg < cfg.min_travel_deg )
    {
      // This is NOT the stopper: the motor does not move (low current/fault/mechanics)
      logErr( "homing: stalled too close to start (%.2f deg) -- motor not moving", traveled_deg );
      break;
    }

    // the Stopper found!
    ok = true;
    break;
  }

  stopVelocity();
  if ( !ok )
  {
    setLimitsDeg( cfg.run_velocity_limit_deg_s, cfg.run_current_A );
    logErr( "homing: FAILED" );
    return false;
  }

  // Stopper confirmed, calculating the zero position
  // snap to the nearest index (1 index = 1 motor revolution)
  float snapped = roundf( stop_pos - cfg.index_phase_motor_turns ) + cfg.index_phase_motor_turns;

  // Calculate angle_addon so that setAngle(stop_angle_deg) == snapped
  float sign  = is_inverted ? -1.0f : 1.0f;
  angle_addon_deg = snapped * (360.0f / gear_ratio) - sign * cfg.stop_angle_deg;

  logg( "homing OK:  stop_pos %0.3f  snapped %0.4f  addon %0.2f  Iq %.2f", stop_pos, snapped, angle_addon_deg, m.iq.measured );

  // ВАЖНО: первый ход после хоуминга — на НИЗКОМ vel_limit, не на полном.
  setLimitsDeg( cfg.post_home_velocity_limit_deg_s, cfg.run_current_A );
  setModePosition();
  setAngleDeg( cfg.stop_angle_deg ); // hold the Stopper position

  waitForTargetAngle();
  setLimitsDeg( cfg.run_velocity_limit_deg_s, cfg.run_current_A ); // normal limits
  return true;
}


bool Gim6010::probeHardStop( HardStopProbeConfig const& cfg, HardStopProbeResult& out_result )
{
  logg( "Gim6010::probeHardStop()" );
  out_result = HardStopProbeResult();

  const float direction = (cfg.direction < 0.0f) ? -1.0f : +1.0f;
  const u8 motor_id = motorId();

  logg(
    "Gim6010::probeHardStop() node_id %d direction %+0.0f",
    node_id,
    direction
  );

  if ( !isInClosedLoop() )
  {
    logErr( "probeHardStop: motor is not in closed loop" );
    return false;
  }

  const bool restore_position_mode = isModePosition();
  const bool restore_velocity_mode = isModeVelocity();

  MotorState const& m = motors_snapshot[motor_id];

  auto encoderIsFresh = [&m]( u32 now )
    {
      return m.encoder.last_t != 0 && (now - m.encoder.last_t) <= 50;
    };

  auto heartbeatIsHealthy = [&m]( u32 now )
    {
      return m.heartbeat.last_t != 0
          && (now - m.heartbeat.last_t) <= 300
          && m.heartbeat.axis_state == (u8)Gim6010_AxisState::CLOSED_LOOP_CONTROL
          && m.heartbeat.axis_error == 0;
    };

  auto stopAndRestoreMode = [&]( bool restore_normal_limits )
    {
      stopVelocity();

      takeOneMotorSnapshot( motor_id );
      const u32 now = HAL_GetTick();
      const bool have_position = encoderIsFresh( now );
      const float hold_angle_deg = have_position
        ? motorTurnsToJointAngleDeg( m.encoder.pos )
        : 0.0f;

      if ( restore_normal_limits )
      {
        setLimitsDeg(
          cfg.normal_velocity_limit_deg_s,
          cfg.normal_current_A
        );
      }

      if ( restore_position_mode || !restore_velocity_mode )
      {
        setModePosition();
        if ( have_position )
          setAngleDeg( hold_angle_deg );
      }
      else
      {
        setModeVelocity();
        setVelocityDeg( 0.0f );
      }
    };

  auto moveRelativeByVelocity = [&]
    (
      float move_direction,
      float distance_deg,
      float velocity_deg_s,
      u32 timeout_ms
    ) -> bool
    {
      if ( distance_deg <= 0.0f )
        return true;

      takeOneMotorSnapshot( motor_id );
      u32 now = HAL_GetTick();
      if ( !encoderIsFresh(now) || !heartbeatIsHealthy(now) )
        return false;

      const float start_motor_turns = m.encoder.pos;

      if ( !setVelocityDeg(move_direction * velocity_deg_s) )
        return false;

      const u32 t0 = HAL_GetTick();
      while ( (HAL_GetTick() - t0) < timeout_ms )
      {
        HAL_Delay( 10 );
        now = HAL_GetTick();
        takeOneMotorSnapshot( motor_id );

        if ( !heartbeatIsHealthy(now) )
        {
          stopVelocity();
          return false;
        }

        if ( !encoderIsFresh(now) )
          continue;

        const float traveled_deg =
          fabsf(m.encoder.pos - start_motor_turns) * 360.0f / gear_ratio;

        if ( traveled_deg >= distance_deg )
        {
          stopVelocity();
          return true;
        }
      }

      stopVelocity();
      return false;
    };

  // Use small velocity/current while touching mechanics.
  // The short pre-release may require slightly more current than probing.
  if ( !setLimitsDeg(cfg.release_velocity_deg_s, cfg.release_current_A) )
    return false;

  if ( !setModeVelocity() )
  {
    setLimitsDeg( cfg.normal_velocity_limit_deg_s, cfg.normal_current_A );
    return false;
  }

  // First get away from the stop that we are about to search for. This also
  // verifies that the joint can actually move with the selected low current.
  if ( cfg.pre_release_deg > 0.0f )
  {
    if ( !moveRelativeByVelocity(
          -direction,
          cfg.pre_release_deg,
          cfg.release_velocity_deg_s,
          cfg.release_timeout_ms
        ) )
    {
      logErr(
        "probeHardStop: cannot pre-release joint; support the link or increase release_current_A slightly"
      );
      stopAndRestoreMode( true );
      return false;
    }
  }

  // Switch back to the softer current used for the actual probing.
  if ( !setLimitsDeg(cfg.search_velocity_deg_s, cfg.search_current_A) )
  {
    stopAndRestoreMode( true );
    return false;
  }

  takeOneMotorSnapshot( motor_id );
  u32 now = HAL_GetTick();
  if ( !encoderIsFresh(now) || !heartbeatIsHealthy(now) )
  {
    stopAndRestoreMode( true );
    return false;
  }

  const float start_motor_turns = m.encoder.pos;

  if ( !setVelocityDeg(direction * cfg.search_velocity_deg_s) )
  {
    stopAndRestoreMode( true );
    return false;
  }

  const bool need_current = cfg.detect != HomingDetect::VELOCITY;

  const u32 t0 = HAL_GetTick();
  u32 last_iq_request_ms = 0;
  u32 contact_since_ms = 0;
  bool contact_timer_started = false;
  bool iq_seen = false;
  bool has_moved = false;
  bool stop_found = false;

  float stop_motor_turns = start_motor_turns;
  float stop_current_A = 0.0f;
  float search_travel_deg = 0.0f;

  while ( (HAL_GetTick() - t0) < cfg.timeout_ms )
  {
    HAL_Delay( 10 );
    now = HAL_GetTick();

    if ( need_current && (now - last_iq_request_ms) >= 10 )
    {
      requestIq();
      last_iq_request_ms = now;
    }

    takeOneMotorSnapshot( motor_id );

    if ( !heartbeatIsHealthy(now) )
    {
      logErr(
        "probeHardStop: axis dropped, state %d err 0x%08lX",
        m.heartbeat.axis_state,
        m.heartbeat.axis_error
      );
      break;
    }

    if ( !encoderIsFresh(now) )
      continue;

    search_travel_deg =
      fabsf(m.encoder.pos - start_motor_turns) * 360.0f / gear_ratio;

    if ( search_travel_deg > cfg.max_search_travel_deg )
    {
      logErr(
        "probeHardStop: maximum travel exceeded (%0.2f deg)",
        search_travel_deg
      );
      break;
    }

    const float joint_velocity_deg_s =
      fabsf(m.encoder.vel) * 360.0f / gear_ratio;

    if ( search_travel_deg >= cfg.min_search_travel_deg )
      has_moved = true;

    const bool iq_is_fresh =
      m.iq.last_t != 0 && (now - m.iq.last_t) <= 50;

    if ( iq_is_fresh )
      iq_seen = true;

    if ( need_current && !iq_seen && (now - t0) > cfg.startup_ms )
    {
      logErr( "probeHardStop: no fresh Iq data" );
      break;
    }

    if ( (now - t0) < cfg.startup_ms )
      continue;

    const bool velocity_stalled =
      joint_velocity_deg_s <= cfg.stall_velocity_deg_s;

    const bool current_high =
      iq_is_fresh && fabsf(m.iq.measured) >= cfg.stall_current_A;

    bool contact = false;
    switch ( cfg.detect )
    {
    case HomingDetect::VELOCITY:
      contact = velocity_stalled;
      break;

    case HomingDetect::CURRENT:
      contact = current_high;
      break;

    default:
      contact = velocity_stalled && current_high;
      break;
    }

    // Do not mistake a motor that never started moving for a hard stop.
    if ( cfg.detect != HomingDetect::CURRENT && !has_moved )
      contact = false;

    if ( !contact )
    {
      contact_timer_started = false;
      continue;
    }

    if ( !contact_timer_started )
    {
      contact_timer_started = true;
      contact_since_ms = now;
    }

    if ( (now - contact_since_ms) < cfg.stall_dwell_ms )
      continue;

    stop_motor_turns = m.encoder.pos;
    stop_current_A = iq_is_fresh ? m.iq.measured : 0.0f;
    stop_found = true;
    break;
  }

  stopVelocity();

  if ( !stop_found )
  {
    logErr( "probeHardStop: stop was not found" );
    stopAndRestoreMode( true );
    return false;
  }

  out_result.stop_motor_turns     = stop_motor_turns;
  out_result.stop_joint_angle_deg = motorTurnsToJointAngleDeg( stop_motor_turns );
  out_result.search_travel_deg    = search_travel_deg;
  out_result.measured_current_A   = stop_current_A;

  logg(
    "probeHardStop OK: joint angle %0.2f deg, motor %0.4f turns, travel %0.2f deg, Iq %0.2f A",
    out_result.stop_joint_angle_deg,
    out_result.stop_motor_turns,
    out_result.search_travel_deg,
    out_result.measured_current_A
  );

  // Never leave the motor pressing against the stopper.
  setLimitsDeg( cfg.release_velocity_deg_s, cfg.release_current_A );

  if ( !moveRelativeByVelocity(
        -direction,
        cfg.release_after_stop_deg,
        cfg.release_velocity_deg_s,
        cfg.release_timeout_ms
      ) )
  {
    logErr( "probeHardStop: stop found, but the joint could not move away from it; disabling motor" );
    stopVelocity();
    setStateIdle();
    return false;
  }

  stopAndRestoreMode( true );
  return true;
}

#endif // if 0

//!!#endif // USE_GIM6010
