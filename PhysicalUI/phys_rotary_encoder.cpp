#include "phys_rotary_encoder.h"


PhysRotaryEncoder::PhysRotaryEncoder( TIM_TypeDef * tim, bool is_inverted )
  : tim ( tim )
  , was_value ( 0 )
  , is_inverted ( is_inverted )
{
  was_value = readValue();
}

PhysRotaryEncoder::~PhysRotaryEncoder()
{
}

i16 PhysRotaryEncoder::readDelta()
{
  i16 value = readValue();
  i16 res;

  if ( (was_value >= HALF_VALUE && value >= HALF_VALUE)
    || (was_value < HALF_VALUE && value < HALF_VALUE)
    )
  {
    res = value - was_value;
  } else
  if ( was_value >= HALF_VALUE && value < HALF_VALUE )
  {
    res = value + MAX_VALUE + 1 - was_value;
  } else
  //if ( was_value < HALF_VALUE && value >= HALF_VALUE )
  {
    res = value - MAX_VALUE - 1 - was_value;
  }

  was_value = value;
  return res;
}

i16 PhysRotaryEncoder::readValue() const
{
  i16 value = is_inverted
    ? MAX_VALUE - ((tim->CNT)>>2)
    : ((tim->CNT)>>2);

  return value;
}

