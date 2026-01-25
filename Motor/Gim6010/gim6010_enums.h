#pragma once


enum class Gim6010_AxisState
{
  IDLE                = 1,
  CLOSED_LOOP_CONTROL = 8,
};

enum class Gim6010_Command
{
  SET_AXIS_STATE = 0x07,
  SET_CTRL_MODE  = 0x0B,
  SET_INPUT_VEL  = 0x0D,
};

enum class Gim6010_ControlMode
{
  VELOCITY_CONTROL = 2,
};

