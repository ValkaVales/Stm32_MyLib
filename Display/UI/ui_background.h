#pragma once

#include "graphics_include.h"

#if defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)

class UiBackground
{
private:
#ifdef USE_DISPLAY_SPI
  MyGraphics & gr;
  MyColor color;
#elif defined(USE_DISPLAY_I2C)
  I2cGraphics & gr;
  I2cColor color;
#endif

public:
  UiBackground(
#ifdef USE_DISPLAY_SPI
      MyGraphics & gr,
      MyColor color,
#elif defined(USE_DISPLAY_I2C)
      I2cGraphics & gr,
      I2cColor color,
#endif
      bool show = false
      );
  ~UiBackground();

  void redraw();
  void redrawDirect();

  void redrawDirect( i16 y0 );
};

#endif // defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)
