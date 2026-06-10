#pragma once


enum class Gim6010_AxisState : u8
{
  IDLE                       = 1,
  STARTUP_SEQUENCE           = 2,
  FULL_CALIBRATION_SEQUENCE  = 3,
  MOTOR_CALIBRATION          = 4,
  ENCODER_INDEX_SEARCH       = 6,
  ENCODER_OFFSET_CALIBRATION = 7,
  CLOSED_LOOP_CONTROL        = 8,
};

enum class Gim6010_Command : u8
{
  HEARTBEAT               = 0x01,
  GET_ENCODER_ESTIMATES   = 0x09,
  GET_BUS_VOLTAGE_CURRENT = 0x17,

  STOP                  = 0x02,
  SET_AXIS_STATE        = 0x07,
  SET_CONTROLLER_MODE   = 0x0B,

  SET_INPUT_POS         = 0x0C,
  SET_INPUT_VEL         = 0x0D,
  SET_INPUT_TORQUE      = 0x0E,
  SET_LIMITS            = 0x0F,

  CLEAR_ERRORS          = 0x18,
  //SAVE_CONFIGURATION    = 0x1F,
};


enum class Gim6010_ControlMode : u8
{
  VELOCITY_CONTROL = 2,
  POSITION_CONTROL = 3,
};

enum class Gim6010_InputMode : u8
{
  PASSTHROUGH  = 1,
  VEL_RAMP     = 2,
  POS_FILTER   = 3,
};

