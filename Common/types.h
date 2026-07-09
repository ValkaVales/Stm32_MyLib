#pragma once

#include "stdint.h"

typedef float Real;

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

enum class ErrType : u8
{
  I2C_OK      = 0,
  VL53_OK     = 0,
  LORA_OK     = 0,

  I2C_ERROR,
  I2C_BUSY,
  I2C_TIMEOUT,
  I2C_BTF_TIMEOUT,
  I2C_ACKNOWLEDGE_FAILED,
  I2C_STOPF_DETECTED,

  VL53_ERROR,
  VL53_INVALID_PARAMS,
  VL53_CONTROL_INTERFACE,

  LORA_INVALID,
  LORA_TIMEOUT,
  LORA_INCORRECT_PARAMS,
  LORA_INCORRECT_STATE,
  LORA_ALREADY_TRANSMITTING,
};

