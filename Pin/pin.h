#pragma once

#include "main.h"
#include <zygo/core/types.h>
#include "Dbg/dbg.h"

using namespace zygo;


enum class PinType
{
  In,
  Out
};


class Pin
{
private:
  PinType type;

  GPIO_TypeDef * port;
  u16            pin;
  u32            pin_shifted;

  bool is_valid;

public:
  Pin( PinType type, GPIO_TypeDef * port, u16 pin, bool default_on = false );
  ~Pin();

  inline bool isValid() const { return is_valid; }

  inline bool read() const
  {
    MyAssertRet( type == PinType::In );
    MyAssertRet( is_valid );
    //GPIO_PinState state = HAL_GPIO_ReadPin( port, pin );
    //return (state != GPIO_PIN_RESET);

    return (port->IDR & pin) != (u32)GPIO_PIN_RESET;
  }

  inline void write0() const
  {
    MyAssert( type == PinType::Out );
    MyAssert( is_valid );
    //HAL_GPIO_WritePin( port, pin, GPIO_PIN_RESET );
    port->BSRR = pin_shifted; //(u32)pin << 16u;
  }

  inline void write1() const
  {
    MyAssert( type == PinType::Out );
    MyAssert( is_valid );
    //HAL_GPIO_WritePin( port, pin, GPIO_PIN_SET );
    port->BSRR = pin;
  }
};

