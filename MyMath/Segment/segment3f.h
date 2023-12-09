#pragma once

#include "../Vector/vector3f.h"


class Segment3F
{
public:
  Vector3f p1;
  Vector3f p2;

public:
  Segment3F();
  Segment3F( float x1, float y1, float z1,  float x2, float y2, float z2 );
};

