#include "base.h"
#include <Common/common.h>
#include <Dbg/dbg.h>


float wrap01( float x )
{
  x -= floorf( x );

  if ( x < 0.0f )
    x += 1.0f;

  return x;
}

float normalizeAnglePi( float angle )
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
float angleDelta( float from, float to )
{
  return normalizeAnglePi( to - from );
}

// Расстояние между углами.
// Результат в диапазоне [0; pi]
float angleDistance( float a, float b )
{
  return fabsf( angleDelta( a, b ) );
}

