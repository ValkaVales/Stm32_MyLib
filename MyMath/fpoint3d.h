#pragma once

#include "point2d.h"


class FPoint3D
{
public:
  float x;
  float y;
  float z;

public:
  FPoint3D();
  FPoint3D( float x, float y, float z );

  Point2D projectTo2D() const;

  void operator+= ( FPoint3D const & p );
};

