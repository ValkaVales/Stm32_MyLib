#pragma once

#include "point2d.h"


class Vector3f
{
public:
  float x;
  float y;
  float z;

public:
  Vector3f();
  Vector3f( float x, float y, float z );

  Vector2i xyToVector2i() const;

  void operator+= ( Vector3f const & p );
};

