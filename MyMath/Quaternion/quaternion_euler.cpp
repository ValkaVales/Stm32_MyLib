#include "quaternion.h"
#include "MyMath/Common/base.h"
#include "Dbg/dbg.h"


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

  float cos_x = cosf( pitch );
  float cos_y = cosf( roll  );
  float cos_z = cosf( yaw   );

  float sin_x = sinf( pitch );
  float sin_y = sinf( roll  );
  float sin_z = sinf( yaw   );

  s = cos_x * cos_y * cos_z + sin_x * sin_y * sin_z;

  v.x = sin_x * cos_y * cos_z + cos_x * sin_y * sin_z;
  v.y = cos_x * sin_y * cos_z - sin_x * cos_y * sin_z;
  v.z = cos_x * cos_y * sin_z - sin_x * sin_y * cos_z;

  MyAssert( eq( length(), 1.0f, 1e-7f ) );
}

void Quaternion::toEulerAngles( float & roll, float & pitch, float & yaw ) const
{
  float x = v.x;
  float y = v.y;
  float z = v.z;

  float s2 = s * s;
  float x2 = x * x;
  float y2 = y * y;
  float z2 = z * z;

  float t0 = 2.0f * (s * y + x * z);
  float t1 = s2 + x2 - z2 - y2;
  roll = atan2f( t0, t1 );

  float t2 = 2.0f * (s * x + z * y);
  float t3 = s2 - x2 - z2 + y2;
  pitch = atan2f( t2, t3 );

  float t4 = 2.0f * (s * z - x * y);
  toRange( t4, -1.0f, 1.0f );
  yaw = asinf( t4 );
}


