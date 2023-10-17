#include "my_i2c.h"


#ifdef USE_I2C

MyI2c::MyI2c(
    I2C_HandleTypeDef * i2c_hal,
    I2cPorts & i2c_ports
    )
  : i2c_hal   ( i2c_hal )
  , i2c_ports ( i2c_ports )
{
}

MyI2c::~MyI2c()
{
}

#endif // USE_I2C
