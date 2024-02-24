#include "quaternion.h"
#include "MyMath/Common/base.h"
#include "Dbg/dbg.h"


/*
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
*/

void Quaternion::fromEulerAnglesDeg( float roll, float pitch, float yaw )
{
  fromEulerAngles( DEG2RAD(roll), DEG2RAD(pitch), DEG2RAD(yaw) );
}

void Quaternion::fromEulerAngles( float roll, float pitch, float yaw )
{
  const float COEFF = 0.5f;

  roll  *= COEFF;
  pitch *= COEFF;
  yaw   *= COEFF;

  // First , rotate around Y axis (roll).
  // Second, rotate around X axis (pitch)
  // Third , rotate around Z axis (yaw)

  float cos_x = cos( pitch );
  float cos_y = cos( roll  );
  float cos_z = cos( yaw   );

  float sin_x = sin( pitch );
  float sin_y = sin( roll  );
  float sin_z = sin( yaw   );

  s = cos_x * cos_y * cos_z + sin_x * sin_y * sin_z;

  v.x = sin_x * cos_y * cos_z + cos_x * sin_y * sin_z;
  v.y = cos_x * sin_y * cos_z - sin_x * cos_y * sin_z;
  v.z = cos_x * cos_y * sin_z - sin_x * sin_y * cos_z;

  MyAssert( eq( length(), 1.0f, 1e-7f ) );
}

void Quaternion::toEulerAngles( float & roll, float & pitch, float & yaw ) const
{
/*
  float x = v.x;
  float y = v.y;
  float z = v.z;

  float t0 =        2.0f * (s * y + x * z);
  float t1 = 1.0f - 2.0f * (x * x + y * y);
  roll = atan2( t0, t1 );

  float t2 =        2.0f * (s * x - z * y);
  toRange( t2, -1.0f, 1.0f );
  pitch = asin( t2 );

  float t3 =        2.0f * (s * z + x * y);
  float t4 = 1.0f - 2.0f * (x * x + z * z);
  yaw = atan2( t3, t4 );
*/

  double x = v.x;
  double y = v.y;
  double z = v.z;

  double s2 = s * s;
  double x2 = x * x;
  double y2 = y * y;
  double z2 = z * z;

  double t0 =       2.0 * (s * y + x * z);
  double t1 = s2 + x2 - z2 - y2;//1.0 - 2.0 * (x * x + y * y);
  roll = atan2( t0, t1 );

  //double t2 =  2.0 * (s * x - z * y);
  //toRange( t2, -1.0, 1.0 );
  //pitch = asin( t2 );
  double t2 = 2.0 * (s * x + z * y);
  double t3 = s2 - x2 - z2 + y2;
  pitch = atan2( t2, t3 );

  //double t4 =       2.0 * (s * z + x * y);
  //double t5 = 1.0 - 2.0 * (x * x + z * z);
  //yaw = atan2( t4, t5 );
  double t4 = 2.0 * (s * z - x * y);
  toRange( t4, -1.0, 1.0 );
  yaw = asin( t4 );
}


