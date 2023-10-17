#pragma once

#include "main.h"
#include "Common/types.h"
#include "Config/the_lib_config.h"


#ifdef USE_I2C

class I2cPorts
{
private:
  GPIO_TypeDef * port;
  u16            pin;

public:
  I2cPorts( GPIO_TypeDef * port, u16 pin );
  ~I2cPorts();
};

#endif // USE_I2C
