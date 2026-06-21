#pragma once

#include "main.h"
#include "Config/the_lib_config.hpp"

//!!#ifdef USE_GIM6010

#define USE_MY_CAN
#include "Connection/MyCan/my_can.h"
#include "gim6010_enums.h"

const u32 DEFAULT_GIM6010_WAIT_FOR_STATE_TIMEOUT = 10000;


class Gim6010
{
private:
  MyCan & can;
  u8 node_id;

  float max_velocity;
  float max_torque;

  float gear_ratio;
  float angle_addon;

  bool is_inverted;

  Gim6010_ControlMode mode;

  float target_pos_turns = 0.0f; // последняя заданная цель (в оборотах мотора)
  bool  has_target       = false;

public:
  Gim6010( MyCan & can, u8 node_id, float max_velocity, float max_torque, float gear_ratio, float angle_addon, bool is_inverted = false );
  ~Gim6010();

  inline u8 motorId() const { return node_id - 1; }

  void reset();
  bool homeToHardStop( HomingConfig const & cfg );

  void setLimits( float velocity_limit_turns_s, float current_limit_A );

  bool waitForState( Gim6010_AxisState const & needed_state, u32 timeout = DEFAULT_GIM6010_WAIT_FOR_STATE_TIMEOUT );
  bool waitForTargetAngle( float pos_tolerance_deg = 1.0f, float velocity_tolerance = 0.1f, u32 timeout = DEFAULT_GIM6010_WAIT_FOR_STATE_TIMEOUT );
  //bool waitForPos( float needed_pos, u32 timeout = DEFAULT_GIM6010_WAIT_FOR_STATE_TIMEOUT );
  void waitForDuration( u32 duration );

  // --------------------------------------- Requests
  //void requestEncoderEstimates();
  void requestBusVoltageCurrent();
  void requestIq();

  // --------------------------------------- States
  void setStateIdle(); // motor disable
  void setStateClosedLoop(); // motor enable

  void calibrateMotor();
  void calibrateEncoder();
  void calibrateEncoderIndex();

  // --------------------------------------- Modes
  void setModeVelocity();
  void setModePosition();

  //
  void setAngleDeg( float angle_deg, float velocity_ff = 0.0f, float torque_ff = 0.0f ); // setPosition
  void setAngleRad( float angle_rad, float velocity_ff = 0.0f, float torque_ff = 0.0f ); // setPosition
  void setVelocity( float vel      , float torque_ff = 0.0f );
  void setTorque  ( float torque_nm );

  void stopSpeed();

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

  float angleDegToMotorTurns( float angle_deg ) const;

  //bool readAxisState_fromHeartBeat( Gim6010_AxisState & axis_state );
  //bool readPos( float & pos );

  //bool readOneFrame_checkAxisState( Gim6010_AxisState & axis_state );
  //bool readOneFramePos( float & pos, float & vel );

  //void readOneFrame_andLog();
};

//!!#endif // USE_GIM6010
