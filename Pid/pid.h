#pragma once

#include "Common/types.h"
/*
typedef i32 PidType;


class Pid
{
private:
  static const u16 LAST_COUNT = 32;
  static const u16 COUNT_2 = LAST_COUNT / 2;
  //static const u16 POWER_OF_TWO = 5;

private:
  PidType kp;
  PidType ki;
  PidType kd;

  //PidType err_sum;
  PidType last_errors[LAST_COUNT];
  u16 idx;

  u32 last_time;

public:
  Pid( PidType kp, PidType ki, PidType kd );

  PidType compute( PidType input, PidType setpoint );
  //void setTunings( PidType Kp, PidType Ki, PidType Kd );

private:
  PidType curIntegral() const;
  PidType curDerivative() const;
};
*/

class PidController
{
private:
  float param_p;
  float param_d;
  float param_i;

  float max_error;
  float max_delta_error;
  float max_i_sum;

  float integral_error;
  float prev_error;

  bool first;

public:
  PidController( float param_p, float param_d, float param_i, float max_error, float max_delta_error, float max_i_sum );
  ~PidController();

  float calc( float cur_value, float desired_value );
};

