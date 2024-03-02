#pragma once

#include "Common/types.h"
#include "Config/the_lib_config.hpp"
#include "main.h"


#ifdef USE_PHYS_JOYSTICK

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

#endif // USE_PHYS_JOYSTICK
