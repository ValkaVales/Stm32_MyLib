#include "base.h"
#include <Common/common.h>
#include <Dbg/dbg.h>


Real fractionalPart( Real x )
{
  x -= floorf( x );

  if ( x < 0.0f )
    x += 1.0f;

  return x;
}

Real fractionalPartSigned( Real x )
{
  x = fmod( x + 0.5f, 1.0f );

  if ( x < 0.0f )
    x += 1.0f;

  return x - 0.5f;
}

Real normalizeAnglePi( Real angle )
{
  angle = fmodf( angle + PI, PI_MUL_2 );

  if ( angle < 0.0 )
    angle += PI_MUL_2;

  angle -= PI;
/*
  if ( angle_rad > PI )
    angle_rad -= PI_MUL_2;
  else
  if ( angle_rad < -PI )
    angle_rad += PI_MUL_2;
*/
  MyAssert( angle <=  PI );
  MyAssert( angle >= -PI );

  return angle;

}

// Кратчайшая разница между углами.
// Результат в диапазоне [-pi; +pi]
Real angleDelta( Real from, Real to )
{
  return normalizeAnglePi( to - from );
}

// Расстояние между углами.
// Результат в диапазоне [0; pi]
Real angleDistance( Real a, Real b )
{
  return fabsf( angleDelta( a, b ) );
}

