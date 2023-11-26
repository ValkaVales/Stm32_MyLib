#pragma once

#include "fpoint3d.h"


class FSegment3D
{
public:
  FPoint3D p1;
  FPoint3D p2;

public:
  FSegment3D();
  FSegment3D( float x1, float y1, float z1,  float x2, float y2, float z2 );
};

