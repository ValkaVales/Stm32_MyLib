#include "i2c_ports.h"


#ifdef USE_I2C

I2cPorts::I2cPorts( GPIO_TypeDef * port, u16 pin )
  : port ( port )
  , pin  ( pin )
{
}

I2cPorts::~I2cPorts()
{
}

#endif // USE_I2C
