#pragma once

#include "graphics_include.h"
#include "Display/Types/enums.h"

#if defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)

class UiButton
{
private:
#ifdef USE_DISPLAY_SPI
  MyGraphics & gr;
  MyColor color;
#elif defined(USE_DISPLAY_I2C)
  I2cGraphics & gr;
  I2cColor color;
#endif

  i16 x0;
  i16 y0;
  i16 w;
  i16 h;
  char const * s;

  MyFont font;

  bool is_pressed;

  GrFlags flags;

public:
  UiButton(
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
#elif defined(USE_DISPLAY_I2C)
      I2cColor color,
#endif
      char const * s,
      MyFont font,
      GrFlags flags = GRF_BUFFERED,
      bool show = false
      );
  ~UiButton();

  void redraw();

  void setText( char const * s );

  MyColor getColor() const { return color; }

  // ITouchEventHandler
  bool onTouchEvent( TouchEvent event, u16 x, u16 y, u32 pressed_duration );

private:
  bool isIn( i16 x, i16 y ) const;

  void drawText();
  void drawBorder();

  inline bool isBuffered() const { return (flags & GRF_BUFFERED); }
};

#endif // defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)
