#include "pid.h"
#include "MyMath/Common/base.h"
#include <memory.h>

/*
const PidType COEFF = 1;//30;


Pid::Pid( PidType kp, PidType ki, PidType kd )
  : kp ( kp )
  , ki ( ki )
  , kd ( kd )

  //, err_sum ( 0 )
  //, last_error ( 0.0 )

  , idx ( 0 )
  , last_time ( 0U )
{
  memset( last_errors, 0, sizeof( last_errors ) );
}

PidType Pid::compute( PidType input, PidType setpoint )
{
  //u32 now = getCurCycleNumberLong();
  //!!PidType dt = 1;//!! (PidType)(PidType)(now - last_time);

  //
  PidType error = setpoint - input;
  //PidType ave_error = setpoint - ave_input;
  //err_sum += (ave_error * dt);
  //PidType delta_err = (ave_error - last_error) / dt;

  //
  PidType output = COEFF * kp * error;// + ki * curIntegral() + kd * curDerivative();

  //
  last_errors[idx] = error;
  incIndex( idx, LAST_COUNT );

  //last_error = ave_error;
  //!! last_time = now;

  return output / (kp + ki + kd);
}

PidType Pid::curIntegral() const
{
  PidType res = 0;
  for ( u16 i = 0; i < LAST_COUNT; ++i )
    res += last_errors[i];
  return (COEFF * res) / LAST_COUNT; // TODO:  << POWER_OF_TWO
}

PidType Pid::curDerivative() const
{
  //PidType res = 0;

  PidType s1 = 0;
  PidType s2 = 0;

  u16 i = 0;
  u16 j = idx;
  for ( ; i < COUNT_2; ++i )
  {
    s1 += last_errors[j];
    incIndex( j, LAST_COUNT );
  }

  for ( ; i < LAST_COUNT; ++i )
  {
    s2 += last_errors[j];
    incIndex( j, LAST_COUNT );
  }

  //s1 /= COUNT_2;
  //s2 /= COUNT_2;
  PidType diff = s2 - s1;

  return (COEFF * diff) / COUNT_2; // TODO:  << POWER_OF_TWO
}
*/
/*
void Pid::setTunings( PidType Kp, PidType Ki, PidType Kd )
{
  kp = Kp;
  ki = Ki;
  kd = Kd;
}
*/


PidController::PidController( float param_p, float param_v, float param_a, float param_i, float max_error, float max_delta_error, float max_i_sum )
  : param_p ( param_p )
  , param_v ( param_v )
  , param_a ( param_a )
  , param_i ( param_i )

  , max_error       ( max_error )
  , max_delta_error ( max_delta_error )
  , max_i_sum       ( max_i_sum )

  , integral_sum  ( 0.0 )
  , x1 ( 0.0 )
  , x2 ( 0.0 )

  , iterations_left_to_init ( 2 )
{
}

PidController::~PidController()
{
}

float PidController::calc( float cur_value, float desired_value, float dt )
{
  float x = cur_value - desired_value;
  //toRange( x, -max_error, max_error );

  float v = x - x1;
  float a = (x - 2*x1 + x2);

  if ( iterations_left_to_init > 0 )
  {
    --iterations_left_to_init;
    v = 0.0;
    a = 0.0;
  } else
  {
    //toRange( v, -max_delta_error, max_delta_error );
  }

  x2 = x1;
  x1 = x;

  integral_sum += x;
  //toRange( integral_sum, -max_i_sum, max_i_sum );

  return
    - param_p * x
    - param_v * v / dt
    - param_a * a / (dt * dt)
    - param_i * integral_sum
    ;
}

