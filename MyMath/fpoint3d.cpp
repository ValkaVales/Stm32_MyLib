#include "fpoint3d.h"


FPoint3D::FPoint3D()
  : x ( 0 )
  , y ( 0 )
  , z ( 0 )
{
}

FPoint3D::FPoint3D( float x, float y, float z )
  : x ( x )
  , y ( y )
  , z ( z )
{
}

void FPoint3D::operator+= ( FPoint3D const & p )
{
  x += p.x;
  y += p.y;
  z += p.z;
}

Point2D FPoint3D::projectTo2D() const
{
  return Point2D( (int)x, (int)y );
}

