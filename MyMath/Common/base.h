#pragma once


#include "consts.h"
#include "Common/types.h"
#include <math.h>

#define DEGTORAD(x) ((x) * CONST_DEG2RAD)
#define RADTODEG(x) ((x) * CONST_RAD2DEG)

#define DEG2RAD(x) ((x) * CONST_DEG2RAD)
#define RAD2DEG(x) ((x) * CONST_RAD2DEG)


template <typename T>
inline void minmax2( T a, T b, T& m, T& x )
{
  if ( a < b )
  {
    m = a;
    x = b;
  } else
  {
    m = b;
    x = a;
  }
}

inline bool eq( float a, float b, float e = EPSILON )
{
  return fabs( a - b ) <= e;
}

inline bool ge( float a, float b, float e = EPSILON )
{
  return a >= b - e;
}

inline bool le( float a, float b, float e = EPSILON )
{
  return a <= b + e;
}

inline bool isGreater( float a, float b, float e = EPSILON )
{
  return a > b + e;
}

inline bool isLess( float a, float b, float e = EPSILON )
{
  return a < b - e;
}

inline bool inRange( float a, float b, float c, float e = EPSILON )
{
  return ge( a, b ) && le( a, c );
}

inline bool isZero( float a, float e = EPSILON )
{
  return fabs( a ) <= e;
}

inline bool isOne( float a, float e = EPSILON )
{
  return fabs( a - 1.0 ) <= e;
}

template <class T>
inline T sqr( T x )
{
  return x * x;
}
/*
inline bool between01( float a, float e = EPSILON )
{
  return a >= -e && a <= 1.0 + e;
}

inline bool between01sqr( float a, float norm_sqr, float e )
{
  e = sqr( e ) / norm_sqr;

  if ( a < 0.0 )
    return sqr( a ) <= e;

  if ( a > 1.0 )
    return sqr( a - 1.0 ) <= e;

  return true;
}

inline bool between0A( float a, float A, float e = EPSILON )
{
  return inRange( a, 0, A, e );
}
*/
template <class T>
inline void updMax( T & max_val, T val )
{
  if ( max_val < val )
    max_val = val;
}

template <class T>
inline void applyMin( T & val, T min_val ) // the same as updMax
{
  if ( val < min_val )
    val = min_val;
}

template <class T>
inline void updMin( T & min_val, T val )
{
  if ( min_val > val )
    min_val = val;
}

template <class T>
inline void applyMax( T & val, T max_val ) // the same as updMin
{
  if ( val > max_val )
    val = max_val;
}

template <class T>
inline void toRange( T & val, T min_val, T max_val )
{
  if ( val < min_val )
    val = min_val;
  else
  if ( val > max_val )
    val = max_val;
}

inline void to01range( float & val )
{
  toRange( val, 0.0f, 1.0f );
}

/*
template <class T>
inline void getMinMax( T v1, T v2, T & min_v, T & max_v )
{
  if ( v1 < v2 )  { min_v = v1; max_v = v2; }
  else            { min_v = v2; max_v = v1; }
}
*/
template <class T>
inline T remapNumber( T v, T v_min, T v_max, T out_min, T out_max )
{
  float ratio = ((float)v - v_min) / ((float)v_max - v_min);
  return out_min + (T)(ratio * (out_max - out_min));
}

template <class T>
inline T lerpNumber( T a, T b, T t ) // t = 0.0 ... 1.0
{
  return a + t * (b - a);
}

float fractionalPart      ( float x );
float fractionalPartSigned( float x );

template <typename T>
inline bool checkAngle180( T angle, T e = EPSILON )
{
  return ge( angle, -PI ) && le( angle, PI );
}

float normalizeAnglePi( float angle_rad );
float angleDelta( float from, float to );
float angleDistance( float a, float b );


