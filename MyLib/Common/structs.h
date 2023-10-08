#pragma once

#include "types.h"


struct Point2D
{
  union
  {
    i32 x;
    i32 width;
  };
  union
  {
    i32 y;
    i32 height;
  };

  Point2D();
  Point2D( i32 x, i32 y );
};

extern Point2D g_zero_point;

