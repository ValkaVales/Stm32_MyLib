#pragma once

#include "Common/types.h"


struct Point2D
{
  union
  {
    i16 x;
    i16 width;
  };
  union
  {
    i16 y;
    i16 height;
  };

  Point2D();
  Point2D( i16 x, i16 y );
};

extern Point2D g_zero_point;

