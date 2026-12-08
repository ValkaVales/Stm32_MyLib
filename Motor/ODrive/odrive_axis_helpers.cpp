#include "odrive_axis.h"
#include <Dbg/dbg.h>
#include <zygo/math/common/scalar.h>
#include <memory.h> // for memcpy


//!!#ifdef USE_ODRIVE

#include <Motor/ODrive/motor_state.h>


i16 ODriveAxis::packFloat_to_Milli_I16( float value )
{
  toRange( value, -32.768f, 32.767f );
  return static_cast<i16>( roundf(value * 1000.0f) );
}

float ODriveAxis::jointAngleDegToMotorTurns( float angle_deg ) const
{
  angle_deg += angle_addon_deg;

  if ( is_inverted )
    angle_deg = -angle_deg;

return angle_deg * gear_ratio / 360.0f;
}

float ODriveAxis::motorTurnsToJointAngleDeg( float motor_turns ) const
{
  float angle_deg = motor_turns * 360.0f / gear_ratio;

  float res = is_inverted
    ? -angle_deg
    :  angle_deg;

  return res - angle_addon_deg;
}

float ODriveAxis::motorTurnsToJointRad( float motor_turns ) const
{
  return DEG2RAD( motorTurnsToJointAngleDeg( motor_turns ) );
}

float ODriveAxis::jointVelocityDegToMotorTurnsPerSec( float velocity_deg_s ) const
{
  if ( is_inverted )
    velocity_deg_s = -velocity_deg_s;

  return velocity_deg_s * gear_ratio / 360.0f;
}

float ODriveAxis::motorTurnsPerSecToJointVelocityDeg( float motor_turns_s ) const
{
  float velocity_deg_s = motor_turns_s * 360.0f / gear_ratio;

  return is_inverted
    ? -velocity_deg_s
    :  velocity_deg_s;
}

float ODriveAxis::outputTorqueToMotorTorque( float output_torque_nm ) const
{
  const float GEAR_EFFICIENCY = 0.85f;

  if ( is_inverted )
    output_torque_nm = -output_torque_nm;

  return output_torque_nm / (gear_ratio * GEAR_EFFICIENCY);
}


void ODriveAxis::logMotorState()
{
  if ( node_id == NO_NODE_ID )
  {
    logg( "%s: no drive (not wired)", tag() );
    return;
  }

  u8 motor_id = motorId();

  takeOneMotorSnapshot( motor_id );
  MotorState const & motor = motors_snapshot[motor_id];

  u32 err = motor.heartbeat.axis_error;
  ODriveAxisState state = (ODriveAxisState)motor.heartbeat.axis_state;
  float pos = motor.encoder.pos;
  float vel = motor.encoder.vel;

  logg( "%s (slot %d)   err %lu  state %d   pos %0.4f   vel %0.4f", tag(), motor_id, err, state, pos, vel );
}

//!!#endif // USE_ODRIVE
