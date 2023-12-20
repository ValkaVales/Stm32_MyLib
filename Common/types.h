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
  OK      = 0,
  ERROR,
  BUSY,
  TIMEOUT,

  INVALID_PARAMS,
  CONTROL_INTERFACE // TODO?
};

