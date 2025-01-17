#pragma once

#include "graphics_include.h"

#if defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)

class UiText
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
  u16 w;
  u16 h;

  MyFont font;
  u8 scale;

  i16 rightest_x;
  i8 symbol_underlined;

  char * str;
  char * was_str;
  u8 was_str_len;
  u8 max_len;

  GrFlags flags;

public:
  UiText(
#ifdef USE_DISPLAY_SPI
      MyGraphics & gr,
#elif defined(USE_DISPLAY_I2C)
      I2cGraphics & gr,
#endif
      i16 x,
      i16 y,
      u16 w,
      u16 h,
#ifdef USE_DISPLAY_SPI
      MyColor color,
      MyColor bk_color,
      MyColor border_color,
#elif defined(USE_DISPLAY_I2C)
      I2cColor color,
      I2cColor bk_color,
      I2cColor border_color,
#endif
      char const * s,
      MyFont font,

      u8 max_len = 0,
      GrFlags flags = GRF_BUFFERED,
      bool show = false,
      u8 scale = 1
      );
  ~UiText();

  void redraw( bool force_redraw_bk = false, bool force_redraw_text = false );

  inline i16 getX0() const { return x0; }
  inline i16 getY0() const { return y0; }
  inline i16 getX1() const { return x0 + w; }
  inline i16 getY1() const { return y0 + h; }

  inline char * getStr() { return str; }

  void setText    ( char const * s );
  void setColor   ( MyColor color );
  void setBkColor ( MyColor color );

  void underlineSymbol( i8 symbol_idx, i8 decimal_point_idx = -1 );

private:
  void drawBk();
  inline bool isBuffered() const { return (flags & GRF_BUFFERED); }
};

#endif // defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)
