#pragma once


enum class Gim6010_AxisState : u8
{
  IDLE                       = 1,
  STARTUP_SEQUENCE           = 2,
  FULL_CALIBRATION_SEQUENCE  = 3,
  MOTOR_CALIBRATION          = 4,
  ENCODER_INDEX_SEARCH       = 6,
  ENCODER_OFFSET_CALIBRATION = 7,
  CLOSED_LOOP_CONTROL        = 8,
};

enum class Gim6010_Command : u8
{
  HEARTBEAT               = 0x01,
  GET_ENCODER_ESTIMATES   = 0x09,
  GET_IQ                  = 0x14,
  GET_BUS_VOLTAGE_CURRENT = 0x17,

  STOP                  = 0x02,
  SET_AXIS_STATE        = 0x07,
  SET_CONTROLLER_MODE   = 0x0B,

  SET_INPUT_POS         = 0x0C,
  SET_INPUT_VEL         = 0x0D,
  SET_INPUT_TORQUE      = 0x0E,
  SET_LIMITS            = 0x0F,
  SET_TRAJ_VEL_LIMIT    = 0x11,

  CLEAR_ERRORS          = 0x18,
  //SAVE_CONFIGURATION    = 0x1F,
};


enum class Gim6010_ControlMode : u8
{
  UNKNOWN          = 0,
  VELOCITY_CONTROL = 2,
  POSITION_CONTROL = 3,
};

enum class Gim6010_InputMode : u8
{
  NONE          = 0,
  PASSTHROUGH   = 1,
  VEL_RAMP      = 2,
  POS_FILTER    = 3,
  TRAP_TRAJ     = 5,
};


enum class HomingDetect
{
  VELOCITY,
  CURRENT,
  BOTH
};


struct HomingConfig
{
  HomingDetect detect             = HomingDetect::BOTH;
  float stop_angle_deg            = 0.0f;   // known angle of the JOINT at the Stopper position (from mechanics)
  float homing_dir                = +1.0f;  // +1 / -1 — Which way should I go to the Stopper
  float homing_velocity_deg_s     = 15.0f;  // Output shaft velocity, slow
  float push_current_A            = 0.5f;   // LOW stop current (soft contact)
  float run_current_A             = 6.0f;   // normal current after homing

  float run_velocity_limit_deg_s        = 120.0f;   // normal vel_limit after (output shaft velocity)
  float post_home_velocity_limit_deg_s  =  50.0f;
  float stall_velocity_deg_s            =   4.0f;   // threshold "STOP" (output shaft velocity)
  float stall_current_A           = 0.4f;   // should be ~80% from push_current_A
  u32   stall_dwell_ms            = 200;    // How long should I hold my STOP to recognize the Stopper?
  u32   startup_ms                = 300;    // grace period for acceleration at the beginning

  float min_travel_deg            =   10.0f;
  float max_travel_deg            = 1200.0f;  // Protection: the motor spun so much without stopping -> abort
  float index_phase_motor_turns   = 0.0f;   // index phase (should be calibrated once)
  u32   timeout                   = 45000;
};

/*
struct HardStopProbeConfig
{
  HomingDetect detect = HomingDetect::BOTH;

  // Direction is specified in JOINT coordinates, after taking is_inverted into account.
  // -1 searches for the lower angle limit, +1 searches for the upper angle limit.
  float direction = +1.0f;

  float search_velocity_deg_s = 5.0f;
  float search_current_A       = 0.5f;

  float normal_velocity_limit_deg_s = 120.0f;
  float normal_current_A             = 10.0f;

  float stall_velocity_deg_s = 1.0f;
  float stall_current_A      = 0.35f;
  u32   stall_dwell_ms       = 250;
  u32   startup_ms           = 300;

  // Before searching, move slightly away from the expected stop. This makes
  // the procedure work even when it starts with the joint already touching it.
  float pre_release_deg        = 2.0f;
  float release_after_stop_deg = 5.0f;
  float release_velocity_deg_s = 5.0f;
  float release_current_A      = 0.5f;
  u32   release_timeout_ms     = 5000;

  float min_search_travel_deg = 1.0f;
  float max_search_travel_deg = 220.0f;
  u32   timeout_ms            = 60000;
};


struct HardStopProbeResult
{
  float stop_motor_turns    = 0.0f;
  float stop_joint_angle_deg = 0.0f;
  float search_travel_deg    = 0.0f;
  float measured_current_A   = 0.0f;
};
*/

