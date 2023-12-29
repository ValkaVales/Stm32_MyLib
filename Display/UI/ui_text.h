#pragma once

#include "graphics_include.h"


class UiText
{
private:
  MyGraphics & gr;

  i16 x0;
  i16 y0;
  i16 w;
  i16 h;
  MyColor color;
  MyColor bk_color;
  MyColor border_color;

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
      MyGraphics & gr,
      i16 x,
      i16 y,
      i16 w,
      i16 h,
      MyColor color,
      MyColor bk_color,
      MyColor border_color,
      char const * s,
      MyFont font,

      u8 scale = 1,
      bool show = false,
      u8 max_len = 0,
      GrFlags flags = GRF_BUFFERED
      );
  ~UiText();

  void redraw( bool force_redraw_bk = false );

  inline char * getStr() { return str; }

  inline void updateText () { redraw(); }
  void updateText ( char const * s );
  void setColor   ( MyColor color );
  void setBkColor ( MyColor color );

  void underlineSymbol( i8 symbol_idx, i8 decimal_point_idx = -1 );

private:
  void drawBk();
  inline bool isBuffered() const { return (flags & GRF_BUFFERED); }
};

