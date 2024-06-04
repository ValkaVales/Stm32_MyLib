#include "phys_button.h"


PhysButton::PhysButton( GPIO_TypeDef * port, u16 pin )
  : but ( PinType::In, port, pin )
  , was_pushed ( true )
{
}

PhysButton::~PhysButton()
{
}

bool PhysButton::read()
{
  bool res = but.read();
  if ( res && !was_pushed )
  {
    was_pushed = true;
    return true;
  }

  if ( !res )
    was_pushed = false;

  return false;
}

bool PhysButton::isPressed() const
{
  bool res = but.read();
  return res;
}

