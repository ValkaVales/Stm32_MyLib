#pragma once

#include "Common/types.h"
#include "main.h"


class PhysJoystick
{
private:
  ADC_HandleTypeDef * adc;
  u32 channel;

public:
  PhysJoystick( ADC_HandleTypeDef * adc, u32 channel );
  ~PhysJoystick();

  u16 read();
};

