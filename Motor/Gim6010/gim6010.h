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

  float max_velocity_deg_s;
  float max_output_torque_Nm;

  float gear_ratio;
  float angle_addon_deg;

  //bool  has_angle_limits;
  //float min_angle_deg;
  //float max_angle_deg;

  bool is_inverted;

  Gim6010_ControlMode mode;

  //float target_pos_turns; // последняя заданная цель (в оборотах мотора)
  float target_angle_deg;
  bool  has_target;

public:
  Gim6010( MyCan & can, u8 node_id, float max_velocity_deg_s, float max_output_torque_Nm, float gear_ratio, float angle_addon_deg, bool is_inverted = false );
  ~Gim6010();

  inline u8 motorId() const { return node_id - 1; }

  bool reset();
  bool homeToHardStop( HomingConfig const & cfg );
  //bool probeHardStop( HardStopProbeConfig const& cfg, HardStopProbeResult& out_result );

  // Gently pushes the joint to the mechanical stop in the 'dir' direction (+1/-1 in JOINT SPACE) at the low current limit push_current_A and returns the joint angle (deg) measured at the stop.
  // Does not change angle_addon_deg — the current zero/reference frame is preserved.
  // At the output, the motor is stopped (velocity mode, 0), and the standard limits are restored.
  bool findJointStopDeg( HomingConfig const & cfg, float dir, float & out_stop_angle_deg );


  bool setLimitsDeg( float velocity_limit_deg_s, float current_limit_A );

  // Software position limits in joint coordinates. Position commands are clamped.
  //void setAngleLimitsDeg( float min_angle_deg, float max_angle_deg );
  //void clearAngleLimits();
  //bool hasAngleLimits() const { return has_angle_limits; }

  //
  bool waitForState( Gim6010_AxisState const & needed_state, u32 timeout_ms = DEFAULT_GIM6010_WAIT_FOR_STATE_TIMEOUT );
  bool waitForTargetAngle( float pos_tolerance_deg = 1.0f, float velocity_tolerance_deg_s = 5.0f, u32 timeout_ms = DEFAULT_GIM6010_WAIT_FOR_STATE_TIMEOUT );
  //bool waitForPos( float needed_pos, u32 timeout_ms = DEFAULT_GIM6010_WAIT_FOR_STATE_TIMEOUT );
  //void waitForDuration( u32 duration );

  // --------------------------------------- Requests
  //void requestEncoderEstimates();
  void requestBusVoltageCurrent();
  void requestIq();

  // --------------------------------------- States
  bool setStateIdle(); // motor disable
  bool setStateClosedLoop(); // motor enable

  bool calibrateMotor();
  bool calibrateEncoder();
  bool calibrateEncoderIndex();

  // --------------------------------------- Modes
  bool setModeVelocity();
  bool setModePosition();

  //
  bool setAngleDeg( float angle_deg, float velocity_ff_deg_s = 0.0f, float output_torque_ff_nm  = 0.0f ); // setPosition
  bool setAngleRad( float angle_rad, float velocity_ff_rad_s = 0.0f, float output_torque_ff_nm  = 0.0f ); // setPosition
  bool setVelocityDeg( float velocity_deg_s, float output_torque_ff_nm = 0.0f );
  bool setVelocityRad( float velocity_rad_s, float output_torque_ff_nm = 0.0f );
  bool setOutputTorque( float output_torque_nm );

  bool stopVelocity();

  //
  float curPosDeg() const;
  float curPosRad() const;

  float curVelocityDegPerSec() const;
  float curVelocityRadPerSec() const;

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

  float curPosTurns() const;

  //bool readAxisState_fromHeartBeat( Gim6010_AxisState & axis_state );
  //bool readPos( float & pos );

  //bool readOneFrame_checkAxisState( Gim6010_AxisState & axis_state );
  //bool readOneFramePos( float & pos, float & vel );

  //void readOneFrame_andLog();

  static i16 packFloat_to_Milli_I16( float value );
};

//!!#endif // USE_GIM6010
