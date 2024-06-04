#pragma once

#include "Pin/pin.h"


class PhysButton
{
private:
  Pin but;
  bool was_pushed;

public:
  PhysButton( GPIO_TypeDef * port, u16 pin );
  ~PhysButton();

  bool read();
  bool isPressed() const;
};

