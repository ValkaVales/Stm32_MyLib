#pragma once

#include "../Vector/vector3f.h"


class Segment3F
{
public:
  Vector3f p1;
  Vector3f p2;

public:
  Segment3F();
  Segment3F( Real x1, Real y1, Real z1,  Real x2, Real y2, Real z2 );
};

