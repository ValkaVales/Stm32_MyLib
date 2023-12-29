#pragma once

#include "graphics_include.h"
#include "Display/Types/enums.h"


class UiButton
{
private:
  MyGraphics & gr;

  i16 x0;
  i16 y0;
  i16 w;
  i16 h;
  MyColor color;
  char const * s;

  MyFont font;

  bool is_pressed;

  GrFlags flags;

public:
  UiButton(
      MyGraphics & gr,
      i16 x,
      i16 y,
      i16 w,
      i16 h,
      MyColor color,
      char const * s,
      MyFont font,
      bool show = false,
      GrFlags flags = GRF_BUFFERED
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

