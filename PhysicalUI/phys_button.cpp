#include "phys_button.h"
#include "zygo/debug/useful_macros.h"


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
  //logg( "PhysButton::read()  %s", B2STR(res) );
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

