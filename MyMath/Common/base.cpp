#include "base.h"
#include <Common/common.h>
#include <Dbg/dbg.h>


float fractionalPart( float x )
{
  x -= floorf( x );

  if ( x < 0.0f )
    x += 1.0f;

  return x;
}

float fractionalPartSigned( float x )
{
  x = fmod( x + 0.5f, 1.0f );

  if ( x < 0.0f )
    x += 1.0f;

  return x - 0.5f;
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

