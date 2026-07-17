#pragma once

#include <zygo/core/types.h>
#include "main.h"

using namespace zygo;


class PhysRotaryEncoder
{
private:
  TIM_TypeDef * tim;
  i16 was_value;
  bool is_inverted;

  const i16 MIN_VALUE = 0;
  const i16 MAX_VALUE = 16383;
  const i16 HALF_VALUE = (MIN_VALUE + MAX_VALUE) / 2;

public:
  PhysRotaryEncoder( TIM_TypeDef * tim, bool is_inverted = false );
  ~PhysRotaryEncoder();

  i16 readDelta();

private:
  i16 readValue() const;
};

