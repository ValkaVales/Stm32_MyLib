#include "fpoint3d.h"


Vector3f::Vector3f()
  : x ( 0 )
  , y ( 0 )
  , z ( 0 )
{
}

Vector3f::Vector3f( float x, float y, float z )
  : x ( x )
  , y ( y )
  , z ( z )
{
}

void Vector3f::operator+= ( Vector3f const & p )
{
  x += p.x;
  y += p.y;
  z += p.z;
}

Vector2i Vector3f::xyToVector2i() const
{
  return Vector2i( (int)x, (int)y );
}

