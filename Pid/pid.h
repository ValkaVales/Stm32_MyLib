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
  Real param_p;
  Real param_v;
  Real param_a;
  Real param_i;

  Real max_error;
  Real max_delta_error;
  Real max_i_sum;

  Real integral_sum;
  Real x1; // prev x
  Real x2; // prev-prev x

  u8 iterations_left_to_init;

public:
  PidController( Real param_p, Real param_v, Real param_a, Real param_i, Real max_error, Real max_delta_error, Real max_i_sum );
  ~PidController();

  Real calc( Real cur_value, Real desired_value, Real dt );
};

