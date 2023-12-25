#pragma once

#include "stdint.h"


typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;

enum class ErrType : u8
{
  I2C_OK      = 0,
  I2C_ERROR,
  I2C_BUSY,
  I2C_TIMEOUT,
  I2C_BTF_TIMEOUT,
  I2C_ACKNOWLEDGE_FAILED,
  I2C_STOPF_DETECTED,

  //INVALID_PARAMS,
  //CONTROL_INTERFACE // TODO?
};

