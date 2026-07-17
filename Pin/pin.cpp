#include "pin.h"
#include <zygo/debug/useful_macros.h>


Pin::Pin( PinType type, GPIO_TypeDef * port, u16 pin, bool default_on )
  : type        ( type )
  , port        ( port )
  , pin         ( pin )
  , pin_shifted ( ((u32)pin) << 16u )
  , is_valid    ( false )
{
  //MyAssert( IS_GPIO_PIN( pin ) );
  bool is_valid_pin = IS_GPIO_PIN( pin );
  logg( "Pin ctor( type %s, port %lu, pin %d )   is_valid_pin %s",
      type == PinType::In ? "In" : "Out",
      (u32)port,
      pin,
      B2STR(is_valid_pin)
      );

  is_valid = port != NULL  &&  is_valid_pin;

  if ( is_valid && type == PinType::Out )
  {
    if ( default_on )
      write1();
    else
      write0();
  }
}

Pin::~Pin()
{
}

