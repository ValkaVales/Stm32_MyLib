#pragma once

#include "main.h"
#include "Config/the_lib_config.hpp"

//!!#ifdef USE_GIM6010

#define USE_MY_CAN
#include <Connection/MyCan/my_can.h>
#include "gim6010_enums.h"

const u32 DEFAULT_GIM6010_WAIT_FOR_STATE_TIMEOUT = 10000;


class Gim6010
{
private:
  MyCan & can;
  u8 node_id;

  // How the logs call this drive: "CAN0 #3" until setName() gives it a leg and a joint - "Front Left knee (CAN0 #3)".
  // The node ids repeat on the two buses, so a bare "node_id 3" did not say which of two drives it was.
  char tag_str[40];

public:
  // The node id of a drive that does not exist (a leg switched off in the wiring): never addressed, has no slot in motors[].
  static const u8 NO_NODE_ID = 255;

private:

  float max_velocity_deg_s;
  //float safety_velocity_margin;
  float max_output_torque_Nm;

  float gear_ratio;
  float angle_addon_deg;

  //bool  has_angle_limits;
  //float min_angle_deg;
  //float max_angle_deg;

  bool is_inverted;
  u32 encoder_max_dt;
  u32 heartbeat_max_dt;

  Gim6010_ControlMode mode;
  Gim6010_InputMode input_mode;

  float target_angle_deg;
  float target_velocity_deg_s;
  bool  has_target_angle;
  bool  has_target_velocity;
  u32   last_position_tx_ms;

  // A position target the CAN layer could not queue (see streamAngleDeg()): the cache above already holds it,
  // and the next position command sends it whatever the "identical command" rate limit says.
  bool  position_tx_pending;
  u32   position_tx_fail_since_ms;
  u32   last_tx_delay_log_ms;

  // Feed-forwards that went out with the last position target: refreshPositionTarget() resends them,
  // and the packed values decide whether a new command is "identical" (see setAngleDeg()).
  float target_velocity_ff_deg_s;
  float target_torque_ff_nm;
  i16   target_vel_ff_int;
  i16   target_torque_ff_int;

public:
  Gim6010(
      MyCan & can,
      u8 node_id,
      float max_velocity_deg_s,
      float max_output_torque_Nm,
      float gear_ratio,
      float angle_addon_deg,
      bool is_inverted = false,
      u32 encoder_max_dt = 150,
      u32 heartbeat_max_dt = 350
      );
  ~Gim6010();

  inline u8 motorId() const { return motorSlot( can.busIndex(), node_id ); }
  inline u8 nodeId  () const { return node_id; }
  inline u8 busIndex() const { return can.busIndex(); }

  // A name for the logs (see tag_str), e.g. setName( "Front Left", "knee" ).
  void setName( char const* owner_name, char const* joint_name );
  char const* tag() const { return tag_str; }

  bool reset();
  bool homeToHardStop( HomingConfig const & cfg );

  // Gently pushes the joint to the mechanical stop in the 'dir' direction (+1/-1 in JOINT SPACE) at the low current limit push_current_A and returns the joint angle (deg) measured at the stop.
  // Does not change angle_addon_deg — the current zero/reference frame is preserved.
  // At the output, the motor is stopped (velocity mode, 0), and the standard limits are restored.
  bool findJointStopDeg( HomingConfig const & cfg, float dir, float & out_stop_angle_deg );


  bool setLimitsDeg( float traj_velocity_deg_s, float safety_velocity_deg_s, float current_limit_A );
  bool setLimitsDegSimple( float traj_velocity_deg_s, float current_limit_A );

  //
  bool waitForIdle( u32 timeout_ms = DEFAULT_GIM6010_WAIT_FOR_STATE_TIMEOUT );
  bool waitForState( Gim6010_AxisState const & needed_state, u32 timeout_ms = DEFAULT_GIM6010_WAIT_FOR_STATE_TIMEOUT );
  bool waitForTargetAngle( float pos_tolerance_deg = 1.5f, float velocity_tolerance_deg_s = 5.0f, u32 timeout_ms = DEFAULT_GIM6010_WAIT_FOR_STATE_TIMEOUT );

  // --------------------------------------- Requests
  void requestBusVoltageCurrent();
  void requestIq();

  // Read-only requests for the fault loop's DRIVE DATA table (RTR frames, nothing is changed in the drive): bus voltage and current, and
  // the drive's own error registers - 0.6.x (GIM): Get_Error;  0.5.x (ODESC, odrive_05): motor error, encoder error, raw encoder counts.
  // The answers land in motors[] (Src/main.c) and logDiagnostics() prints them.
  void requestDiagnostics( bool odrive_05 );

  // --------------------------------------- States
  bool setStateIdle();       // blocking: sends IDLE and waits for the heartbeat to confirm it
  bool requestStateIdle( bool quiet = false ); // fire-and-forget: for the fault path, where waiting is the wrong trade; quiet = no log line (periodic retries)

  // A fresh heartbeat that says IDLE - read from the snapshot the CALLER has taken (takeAllMotorsSnapshot()), no new one here.
  bool isIdleInSnapshot( u32 now ) const;
  bool setStateClosedLoop(); // motor enable (blocking)
  bool requestStateClosedLoop(); // nonblocking: use shared robot-wide wait

  bool calibrateMotor();
  bool calibrateEncoder();
  bool calibrateEncoderIndex(); //bool wait_for_idle = true
  bool requestEncoderIndexSearch(); // not waiting for IDLE, use shared robot-wide wait

  // --------------------------------------- Modes
  bool setModeVelocity();
  bool setModePosition( bool use_trap_traj = false );

  //
  bool setAngleDeg( float angle_deg, float velocity_ff_deg_s = 0.0f, float output_torque_ff_nm  = 0.0f ); // setPosition
  bool setAngleRad( float angle_rad, float velocity_ff_rad_s = 0.0f, float output_torque_ff_nm  = 0.0f ); // setPosition
  bool refreshPositionTarget(); // periodic keepalive for static position, no update when unchanged too recently

  // The same command for a PERIODIC stream (the control loop and its keepalive), where the next call comes within milliseconds.
  // A frame the CAN layer could not queue (TX FIFO full for a moment) is not an error yet: the target is remembered and goes out with
  // the next call - the same target again or a newer one. Returns false only when nothing could be sent for longer than tx_tolerance_ms,
  // or for a real error (wrong mode, non-finite command). setAngleDeg() keeps the strict behaviour: one failed frame = false.
  bool streamAngleDeg( float angle_deg, float velocity_ff_deg_s, float output_torque_ff_nm, u32 tx_tolerance_ms );
  bool streamAngleRad( float angle_rad, float velocity_ff_rad_s, float output_torque_ff_nm, u32 tx_tolerance_ms );

  // The last stream target has not left yet: the CAN layer refused the frame, the next call will try again.
  bool hasUndeliveredTarget() const { return position_tx_pending; }
  bool setVelocityDeg( float velocity_deg_s, float output_torque_ff_nm = 0.0f );
  bool setVelocityRad( float velocity_rad_s, float output_torque_ff_nm = 0.0f );
  bool setOutputTorque( float output_torque_nm );

  bool stopVelocity();

  //
  float curPosDeg( bool take_snapshot ) const;
  float curPosRad( bool take_snapshot ) const;

  float curVelocityDegPerSec( bool take_snapshot ) const;
  float curVelocityRadPerSec( bool take_snapshot ) const;

  float targetAngleDeg  () const { return target_angle_deg; }
  float targetTorqueFfNm() const { return target_torque_ff_nm; } // output torque feed-forward of the last position target
  bool  hasTargetAngle  () const { return has_target_angle; }

  //
  float motorTurnsToJointRad( float motor_turns ) const;

  //!!float positionDegFromState( MotorState const& state ) const;
  //!!float velocityDegFromState( MotorState const& state ) const;

  //
  bool isModePosition() const { return mode == Gim6010_ControlMode::POSITION_CONTROL; }
  bool isModeVelocity() const { return mode == Gim6010_ControlMode::VELOCITY_CONTROL; }

  bool checkIsAlive ( u32 timeout_ms = 300 );
  bool checkIsOnline( u32 timeout_ms = 300 );
  bool checkHasFault();
  u32  getAxisError();

  //
  float angleAddonDeg() const { return angle_addon_deg; }

  // For the log (UART only): what the drive reads right now - its position in motor turns as it reports it, its own angle at the output
  // with the sign applied but BEFORE the addon, the addon (robot_wiring.cpp, as unwrapped at the start-up) and the joint angle the robot
  // uses (= own - addon). `when` starts the line.
  void logAngle( char const* when ) const;
  bool hasEncoderData() const; // anything received at all since the power-up

  // The angles right now, deg: own = the drive's angle at the output with its sign, before the addon; joint = own - addon.
  // false = nothing received from it yet (or it is not wired: no node).
  bool readAnglesDeg( float& own_deg, float& joint_deg ) const;

  // What the last Get_Encoder_Estimates frame carried, as it is: motor turns, turns/s, and its age. false = nothing received yet.
  bool readRawEstimates( float& pos_turns, float& vel_turns_s, u32& age_ms ) const;

  // UART: one line - the raw encoder frame (pos, vel, also as hex bits), the heartbeat (state, error, bytes 5..7), the bus voltage and
  // the drive's error registers decoded (answers to requestDiagnostics(); "--" = no answer). `note` is appended at the end.
  void logDiagnostics( bool odrive_05, char const* note ) const;

  // Shifts zero by delta_joint_deg in JOINT degrees: after the call, the angle that was previously read as delta is read as 0.
  void  shiftZeroDeg( float delta_joint_deg );

  // Unwraps the boot-time reading into the window where the joint can physically be.
  // Call ONCE after fresh encoder feedback is available and BEFORE the first motion command.
  // It is preferable to call it while the axis is still IDLE.
  // Angles are in DRIVE coordinates -- for the knee that is a2 = q1 + q2, NOT q2.
  // tolerance_deg widens the plausibility check: software limits sit INSIDE the mechanical ones, so at power-on the joint may legitimately be a bit outside them.
  bool alignZeroToJointRange( float min_joint_deg, float max_joint_deg, float tolerance_deg = 10.0f, float ambiguity_period_motor_turns = 0.0f );

  //
  void logMotorState();
  //void readAllData();

private:
  bool isInClosedLoop();

  // General soft stop detection engine, used by both homeToHardStop() and findJointStopDeg().
  // Drives in the direction of the joint 'dir', detects the stop, and returns the encoder position (motor RPM) at the moment of contact.
  // The input must be a closed loop. The output is the motor in velocity mode, command 0.
  // Restoring limits/mode is the responsibility of the caller.
  bool driveToHardStop( HomingConfig const & cfg, float dir, float & out_stop_pos_turns );

  //float angleDegToMotorTurns( float angle_deg ) const;
  float jointAngleDegToMotorTurns( float angle_deg ) const;
  float motorTurnsToJointAngleDeg( float motor_turns ) const;

  float jointVelocityDegToMotorTurnsPerSec( float velocity_deg_s ) const;
  float motorTurnsPerSecToJointVelocityDeg( float motor_turns_s ) const;

  float outputTorqueToMotorTorque( float output_torque_nm ) const;

  float clampJointVelocityDeg( float velocity_deg_s ) const;
  float clampOutputTorque( float output_torque_nm ) const;

  float curPosTurns( bool take_snapshot ) const;

  void invalidateTargetCache();

  // setAngleDeg() and streamAngleDeg(): tx_tolerance_ms == 0 is the strict one-shot command.
  bool sendPositionTarget( float angle_deg, float velocity_ff_deg_s, float output_torque_ff_nm, u32 tx_tolerance_ms );

  //bool readAxisState_fromHeartBeat( Gim6010_AxisState & axis_state );
  //bool readPos( float & pos );

  //bool readOneFrame_checkAxisState( Gim6010_AxisState & axis_state );
  //bool readOneFramePos( float & pos, float & vel );

  //void readOneFrame_andLog();

  static i16 packFloat_to_Milli_I16( float value );
};

//!!#endif // USE_GIM6010
