#pragma once

#include "Pin/pin.h"


class PhysLedButton
{
private:
  Pin but;
  Pin led;
  bool is_on;

  bool was_pushed;

public:
  PhysLedButton( GPIO_TypeDef * but_port, u16 but_pin, GPIO_TypeDef * led_port, u16 led_pin );
  ~PhysLedButton();

  bool update();
  bool isOn() const { return is_on; }

  void set( bool on );

private:
  void updLed();
};

