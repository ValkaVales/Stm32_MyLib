#include "quaternion.h"
#include "MyMath/Common/base.h"


/*Vector3f Quaternion::toEulerAngles()
{
  return Vector3f( pitch(), roll(), yaw() );
}*/

float Quaternion::roll()
{
  float y = 2.0f * (v.x * v.z + s * v.y);
  float x = sqr( s ) + sqr( v.x ) - sqr( v.z ) - sqr( v.y );

  if ( isZero( x ) && isZero( y ) ) // avoid atan2(0,0) - handle singularity
    return 0.0f;

  return (float)atan2( y, x );
}

float Quaternion::pitch()
{
  float y = 2.0f * (v.z * v.y + s * v.x);
  float x = sqr( s ) - sqr( v.x ) - sqr( v.z ) + sqr( v.y );

  if ( isZero( x ) && isZero( y ) ) // avoid atan2(0,0) - handle singularity
    return 2.0f * (float)atan2( v.x, s );

  return atan2( y, x );
}

float Quaternion::yaw()
{
  float res = -2.0f * (v.x * v.y - s * v.z);
  toRange( res, -1.0f, 1.0f ); // maybeTODO: -PI, PI ?
  return res;
}

