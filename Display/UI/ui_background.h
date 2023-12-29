#pragma once

#include "graphics_include.h"


class UiBackground
{
private:
#ifdef USE_DISPLAY_SPI
  MyGraphics & gr,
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
};

