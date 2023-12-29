#pragma once

#include "graphics_include.h"

//#define SHIFTING_GRAPH

class UiGraphWithMemory
{
private:
  MyGraphics & gr;

  i16 x0;
  i16 y0;
  i16 w;
  i16 h;

  i16 limit1_min;
  i16 limit1_max;

  i16 limit2_min;
  i16 limit2_max;

  u16 color1;
  u16 color2;
  u16 bk_color;
  u16 border_color;

#ifndef SHIFTING_GRAPH
  u16 cur_idx;
#endif

  i16 * arr;

public:
  UiGraphWithMemory(
      MyGraphics & gr,
      i16 x,
      i16 y,
      i16 w,
      i16 h,

      i16 limit1_min,
      i16 limit1_max,

      i16 limit2_min,
      i16 limit2_max,

      u16 color1,
      u16 color2,
      u16 bk_color,
      u16 border_color
      );
  ~UiGraphWithMemory();

  //void redrawEntireGraph( bool force_redraw_bk );

  void addValueAndDraw( i16 value1, i16 value2 );

private:
  void drawBk();

  //void drawGraph();
  void drawOneValue( i16 x, i16 value1, i16 value2 );

  //void drawMomentGraph( u16 const * moment_arr, u16 moment_count );
};

