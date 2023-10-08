#include "pin.h"
#include "../Dbg/dbg.h"


Pin::Pin( PinType type, GPIO_TypeDef * port, u16 pin, bool default_on )
  : type ( type )
  , port ( port )
  , pin  ( pin )
{
  if ( type == PinType::Out )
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

bool Pin::read() const
{
  MyAssertRet( type == PinType::In );
  GPIO_PinState state = HAL_GPIO_ReadPin( port, pin );
  return (state != GPIO_PIN_RESET);
}

void Pin::write0() const
{
  MyAssert( type == PinType::Out );
  HAL_GPIO_WritePin( port, pin, GPIO_PIN_RESET );
}

void Pin::write1() const
{
  MyAssert( type == PinType::Out );
  HAL_GPIO_WritePin( port, pin, GPIO_PIN_SET );
}

