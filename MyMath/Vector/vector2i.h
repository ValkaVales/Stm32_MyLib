#pragma once

#include "Common/types.h"


struct Vector2i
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

  Vector2i();
  Vector2i( i16 x, i16 y );
};

extern Vector2i g_zero_point;

