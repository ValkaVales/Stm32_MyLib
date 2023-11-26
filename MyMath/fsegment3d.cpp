#include "fsegment3d.h"


FSegment3D::FSegment3D()
{
}

FSegment3D::FSegment3D( float x1, float y1, float z1,  float x2, float y2, float z2 )
  : p1 ( x1, y1, z1 )
  , p2 ( x2, y2, z2 )
{
}

