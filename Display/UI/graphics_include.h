#pragma once

#include "Config/the_lib_config.hpp"


#ifdef USE_DISPLAY_SPI
#include "Display/MyGraphics/my_graphics.h"
#elif defined(USE_DISPLAY_I2C)
#include "Display/MyGraphics/i2c_graphics.h"
#endif


enum GrFlags
{
  GRF_BUFFERED  = 0x01,
  GRF_DIRECT    = 0x00,
};

