#include "quaternion.h"
#include "MyMath/Common/base.h"
#include "Dbg/dbg.h"


void Quaternion::fromEulerAnglesDeg( Real roll, Real pitch, Real yaw )
{
  fromEulerAngles( DEG2RAD(roll), DEG2RAD(pitch), DEG2RAD(yaw) );
}

void Quaternion::fromEulerAngles( Real roll, Real pitch, Real yaw )
{
  const Real COEFF = 0.5f;

  roll  *= COEFF;
  pitch *= COEFF;
  yaw   *= COEFF;

  // First , rotate around Y axis (roll).
  // Second, rotate around X axis (pitch)
  // Third , rotate around Z axis (yaw)

  Real cos_x = cosf( pitch );
  Real cos_y = cosf( roll  );
  Real cos_z = cosf( yaw   );

  Real sin_x = sinf( pitch );
  Real sin_y = sinf( roll  );
  Real sin_z = sinf( yaw   );

  s = cos_x * cos_y * cos_z + sin_x * sin_y * sin_z;

  v.x = sin_x * cos_y * cos_z + cos_x * sin_y * sin_z;
  v.y = cos_x * sin_y * cos_z - sin_x * cos_y * sin_z;
  v.z = cos_x * cos_y * sin_z - sin_x * sin_y * cos_z;

  MyAssert( eq( length(), 1.0f, 1e-7f ) );
}

void Quaternion::toEulerAngles( Real & roll, Real & pitch, Real & yaw ) const
{
  Real x = v.x;
  Real y = v.y;
  Real z = v.z;

  Real s2 = s * s;
  Real x2 = x * x;
  Real y2 = y * y;
  Real z2 = z * z;

  Real t0 = 2.0f * (s * y + x * z);
  Real t1 = s2 + x2 - z2 - y2;
  roll = atan2f( t0, t1 );

  Real t2 = 2.0f * (s * x + z * y);
  Real t3 = s2 - x2 - z2 + y2;
  pitch = atan2f( t2, t3 );

  Real t4 = 2.0f * (s * z - x * y);
  toRange( t4, -1.0f, 1.0f );
  yaw = asinf( t4 );
}


