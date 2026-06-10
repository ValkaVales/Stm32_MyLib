#pragma once

//!!#ifdef USE_GIM6010

#define USE_MY_CAN
#include "Connection/MyCan/my_can.h"
#include "gim6010_enums.h"

const u32 DEFAULT_GIM6010_WAIT_FOR_STATE_TIMEOUT = 30000;


class Gim6010
{
private:
  MyCan & can;
  u8 node_id;
  float angle_addon;
  bool is_inverted;

public:
  Gim6010( MyCan & can, u8 node_id, float angle_addon = 0.0f, bool is_inverted = false );
  ~Gim6010();

  void reset();

  void stop();

  bool waitForState( Gim6010_AxisState const & needed_state, u32 timeout = DEFAULT_GIM6010_WAIT_FOR_STATE_TIMEOUT );
  bool waitForPos( float needed_pos, u32 timeout = DEFAULT_GIM6010_WAIT_FOR_STATE_TIMEOUT );
  void waitForDuration( u32 duration );

  // --------------------------------------- Requests
  //void requestEncoderEstimates();
  void requestBusVoltageCurrent();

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
  void setAngle   ( float angle, float velocity_ff, float torque_ff ); // setPosition
  void setVelocity( float vel  , float torque_ff );
  void setTorque  ( float torque_nm );

  //
  void logMotorState();
  //void readAllData();

private:
  //bool readAxisState_fromHeartBeat( Gim6010_AxisState & axis_state );
  //bool readPos( float & pos );

  //bool readOneFrame_checkAxisState( Gim6010_AxisState & axis_state );
  //bool readOneFramePos( float & pos, float & vel );

  //void readOneFrame_andLog();
};

//!!#endif // USE_GIM6010
