#include "phys_led_button.h"


PhysLedButton::PhysLedButton( GPIO_TypeDef * but_port, u16 but_pin, GPIO_TypeDef * led_port, u16 led_pin )
  : but ( PinType::In, but_port, but_pin )
  , led ( PinType::Out, led_port, led_pin )
  , is_on ( false )
  , was_pushed ( true )
{
}

PhysLedButton::~PhysLedButton()
{
}

bool PhysLedButton::update()
{
  bool res = but.read();
  if ( res  &&  !was_pushed )
  {
    was_pushed = true;
    is_on = !is_on;
    updLed();

    return true;
  }

  if ( !res  &&  was_pushed )
  {
    was_pushed = false;
    return true;
  }

  return false;
}

void PhysLedButton::set( bool on )
{
  if ( on == is_on )
    return;

  is_on = on;
  updLed();
}

void PhysLedButton::updLed()
{
  if ( is_on )
    led.write1();
  else
    led.write0();
}

