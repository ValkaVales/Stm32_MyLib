#pragma once

#include "graphics_include.h"


class UiGraphMomentary
{
private:
  MyGraphics & gr;

  i16 x0;
  i16 y0;
  i16 w;
  i16 h;

  i16 limit0;
  i16 limit1;
  i16 red_line_y;

  u16 color;
  u16 bk_color;
  u16 border_color;

public:
  UiGraphMomentary(
      MyGraphics & gr,
      i16 x,
      i16 y,
      i16 w,
      i16 h,

      i16 limit0,
      i16 limit1,
      i16 red_line_y,

      u16 color,
      u16 bk_color,
      u16 border_color
      );
  ~UiGraphMomentary();

  void draw( i16 * arr, i16 cnt, i16 cur_arr_idx );

private:
  //void drawBk();
  void drawBorder();
};

