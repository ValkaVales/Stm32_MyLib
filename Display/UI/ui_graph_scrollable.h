#pragma once

#include "graphics_include.h"

//#if defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)

class UIGraphScrollable
{
private:
#ifdef USE_DISPLAY_SPI
  MyGraphics & gr;
#elif defined(USE_DISPLAY_I2C)
  I2cGraphics & gr;
#endif

  bool is_buffered;

  i16 x0;
  i16 y0;
  i16 w;
  i16 h;

#ifdef USE_DISPLAY_SPI
  MyColor color;
  MyColor bk_color;
  MyColor border_color;
#elif defined(USE_DISPLAY_I2C)
  I2cColor color;
  I2cColor bk_color;
#endif

  float const * data;
  u16 data_size;

  float scale_x;
  float shift_x;

  float cursor_value;

public:
  UIGraphScrollable(
#ifdef USE_DISPLAY_SPI
      MyGraphics & gr,
#elif defined(USE_DISPLAY_I2C)
      I2cGraphics & gr,
#endif
      i16 x,
      i16 y,
      i16 w,
      i16 h,

#ifdef USE_DISPLAY_SPI
      MyColor color,
      MyColor bk_color,
      MyColor border_color
#elif defined(USE_DISPLAY_I2C)
      I2cColor color,
      I2cColor bk_color,
#endif
    );
  ~UIGraphScrollable();

  void setData( float const * data, u16 data_size );

  void resetZoomShift();

  void zoomIn     ( bool should_redraw );
  void zoomOut    ( bool should_redraw );
  void shiftLeft  ( bool should_redraw );
  void shiftRight ( bool should_redraw );

  inline float curZoom () const { return scale_x; }
  inline float curShift() const { return shift_x; }

  inline float cursorValue() const { return cursor_value; }

  void redraw();

private:
  void drawBk();
  void drawOneValue( i16 x, i16 mapped_value );
};

//#endif // defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)
