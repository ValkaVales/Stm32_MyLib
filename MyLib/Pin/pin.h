#pragma once

#include "../Config/include_config.h"
#include "../Common/types.h"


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

public:
  Pin( PinType type, GPIO_TypeDef * port, u16 pin, bool default_on = false );
  ~Pin();

  bool read() const;

  void write0() const;
  void write1() const;
};

