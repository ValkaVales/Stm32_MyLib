#include "gim6010.h"
#include "gim6010_consts.h"
#include <Dbg/dbg.h>
#include <Common/common.h>
#include <MyMath/Common/base.h>
#include <memory.h> // for memcpy


//!!#ifdef USE_GIM6010

//#include <MotorState/motor_state.h>

i16 Gim6010::packFloat_to_Milli_I16( float value )
{
  toRange( value, -32.768f, 32.767f );
  return static_cast<i16>( roundf(value * 1000.0f) );
}

/*
float Gim6010::angleDegToMotorTurns( float angle_deg ) const
{
  if ( is_inverted )
    angle_deg = -angle_deg;

  angle_deg += angle_addon;
  return angle_deg * (gear_ratio / 360.0f);
}
*/
float Gim6010::jointAngleDegToMotorTurns( float angle_deg ) const
{
  if ( is_inverted )
    angle_deg = -angle_deg;

  angle_deg += angle_addon_deg;
  return angle_deg * gear_ratio / 360.0f;
}

float Gim6010::motorTurnsToJointAngleDeg( float motor_turns ) const
{
  float angle_deg = motor_turns * 360.0f / gear_ratio;
  angle_deg -= angle_addon_deg;

  return is_inverted
    ? -angle_deg
    :  angle_deg;
}

float Gim6010::motorTurnsToJointRad( float motor_turns ) const
{
  return DEG2RAD( motorTurnsToJointAngleDeg( motor_turns ) );
}

float Gim6010::jointVelocityDegToMotorTurnsPerSec( float velocity_deg_s ) const
{
  if ( is_inverted )
    velocity_deg_s = -velocity_deg_s;

  return velocity_deg_s * gear_ratio / 360.0f;
}

float Gim6010::motorTurnsPerSecToJointVelocityDeg( float motor_turns_s ) const
{
  float velocity_deg_s = motor_turns_s * 360.0f / gear_ratio;

  return is_inverted
    ? -velocity_deg_s
    :  velocity_deg_s;
}

float Gim6010::outputTorqueToMotorTorque( float output_torque_nm ) const
{
  const float GEAR_EFFICIENCY = 0.85f;

  if ( is_inverted )
    output_torque_nm = -output_torque_nm;

  return output_torque_nm / (gear_ratio * GEAR_EFFICIENCY);
}

//!!#endif // USE_GIM6010
