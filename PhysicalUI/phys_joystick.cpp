#include "phys_joystick.h"
#include "Dbg/dbg.h"


#ifdef USE_PHYS_JOYSTICK

PhysJoystick::PhysJoystick( ADC_HandleTypeDef * adc, u32 channel )
  : adc     ( adc )
  , channel ( channel )
{
}

PhysJoystick::~PhysJoystick()
{
}

u16 PhysJoystick::read()
{
  ADC_ChannelConfTypeDef conf = {0};

  conf.Channel = channel;
  conf.Rank = 1;
  conf.SamplingTime = ADC_SAMPLETIME_3CYCLES;

  if ( HAL_ADC_ConfigChannel( adc, &conf ) != HAL_OK )
  {
    logg( "HAL_ADC_ConfigChannel() ERROR" );
    return 0u;
  }

  HAL_ADC_Start( adc );
  HAL_ADC_PollForConversion( adc, 1000 );

  u16 value = HAL_ADC_GetValue( adc );
  HAL_ADC_Stop( adc );

  return value;
}

#endif // USE_PHYS_JOYSTICK
