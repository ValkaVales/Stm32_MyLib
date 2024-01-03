#pragma once

#include "graphics_include.h"

#if defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)

class UiGraphMomentary
{
private:
#ifdef USE_DISPLAY_SPI
  MyGraphics & gr;
  MyColor color;
  MyColor bk_color;
  MyColor border_color;
#elif defined(USE_DISPLAY_I2C)
  I2cGraphics & gr;
  I2cColor color;
  I2cColor bk_color;
  I2cColor border_color;
#endif

  i16 x0;
  i16 y0;
  i16 w;
  i16 h;

  i16 limit0;
  i16 limit1;
  i16 red_line_y;

public:
  UiGraphMomentary(
#ifdef USE_DISPLAY_SPI
      MyGraphics & gr,
#elif defined(USE_DISPLAY_I2C)
      I2cGraphics & gr,
#endif
      i16 x,
      i16 y,
      i16 w,
      i16 h,

      i16 limit0,
      i16 limit1,
      i16 red_line_y,

#ifdef USE_DISPLAY_SPI
      MyColor color,
      MyColor bk_color,
      MyColor border_color
#elif defined(USE_DISPLAY_I2C)
      I2cColor color,
      I2cColor bk_color,
      I2cColor border_color
#endif
      );
  ~UiGraphMomentary();

  void draw( i16 * arr, i16 cnt, i16 cur_arr_idx );

private:
  //void drawBk();
  void drawBorder();
};

#endif // defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)
