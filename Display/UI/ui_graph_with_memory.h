#pragma once

#include "graphics_include.h"

#if defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)

//#define SHIFTING_GRAPH

class UiGraphWithMemory
{
private:
#ifdef USE_DISPLAY_SPI
  MyGraphics & gr;
#elif defined(USE_DISPLAY_I2C)
  I2cGraphics & gr;
#endif

  i16 x0;
  i16 y0;
  i16 w;
  i16 h;

  i16 limit1_min;
  i16 limit1_max;

  i16 limit2_min;
  i16 limit2_max;

#ifdef USE_DISPLAY_SPI
  MyColor color1;
  MyColor color2;
  MyColor bk_color;
  MyColor border_color;
#elif defined(USE_DISPLAY_I2C)
  I2cColor color;
  I2cColor bk_color;
#endif

#ifndef SHIFTING_GRAPH
  u16 cur_idx;
  //i16  last_x;
#endif

  i16 * arr;

public:
  UiGraphWithMemory(
#ifdef USE_DISPLAY_SPI
      MyGraphics & gr,
#elif defined(USE_DISPLAY_I2C)
      I2cGraphics & gr,
#endif
      i16 x,
      i16 y,
      i16 w,
      i16 h,

      i16 limit1_min,
      i16 limit1_max,

      i16 limit2_min,
      i16 limit2_max,

#ifdef USE_DISPLAY_SPI
      MyColor color1,
      MyColor color2,
      MyColor bk_color,
      MyColor border_color
#elif defined(USE_DISPLAY_I2C)
      I2cColor color,
      I2cColor bk_color
#endif
      );
  ~UiGraphWithMemory();

  //void redrawEntireGraph( bool force_redraw_bk );

  i16 addValueAndDraw( i16 value1, i16 value2 ); // returns last x

private:
  void drawBk();

  //void drawGraph();
  i16 drawOneValue( i16 x, i16 value1, i16 value2 );

  //void drawMomentGraph( u16 const * moment_arr, u16 moment_count );
};

#endif // defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)
