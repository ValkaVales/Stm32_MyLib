#pragma once

//!!#ifdef USE_GIM6010

#define USE_MY_CAN
#include "Connection/MyCan/my_can.h"


class Gim6010
{
private:
  MyCan & can;
  u8 node_id;

public:
  Gim6010( MyCan & can, u8 node_id );
  ~Gim6010();

  void init();
  void reset();

  void stop();

  // --------------------------------------- States
  void setStateIdle(); // motor disable
  void setStateClosedLoop(); // motor enable

  // --------------------------------------- Modes
  void setModeVelocity();
  void setModePosition();

  //
  void setAngle   ( float angle, float velocity_ff, float torque_ff ); // setPosition
  void setVelocity( float vel  , float torque_ff );
  void setTorque  ( float torque_nm );

  //
  void readOneData();

private:
};

//!!#endif // USE_GIM6010
