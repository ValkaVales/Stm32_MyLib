#include "quaternion.h"
#include "MyMath/Common/base.h"
#include "Dbg/dbg.h"


Quaternion::Quaternion()
  : s ( 1.0f ) // identity quaternion by default
{
}

Quaternion::Quaternion( float s, Vector3f const & v )
  : s ( s )
  , v ( v )
{
}

Quaternion::Quaternion( float s, float x, float y, float z )
  : s ( s )
  , v ( x, y, z )
{
}

Quaternion::Quaternion( Quaternion const& q )
  : s ( q.s )
  , v ( q.v )
{
}

Quaternion::~Quaternion()
{
}
/*
float Quaternion::getAngle() const
{
  if ( abs( s ) > COS_OF_1DIV2 )
  {
    float a = 2.0 * asin( v.length() );
    if ( s < 0.0 )
      return PI * 2.0 - a;

    return a;
  }

  return 2.0 * acos( s );
}
*/
Quaternion Quaternion::getConjugate() const
{
  return Quaternion( s, -v );
}

Quaternion Quaternion::getInverse() const
{
  Quaternion q = getConjugate();
  q.normalizeSqr();
  return q;
}

float Quaternion::length() const
{
  return sqrt( lengthSqr() );
}

float Quaternion::lengthSqr() const
{
  return sqr( s ) + v.lengthSqr();
}

void Quaternion::normalize()
{
  float len = length();
  //logg( "Quaternion::normalize()   len %0.4f", len );
  MyAssert( !isZero( len ) );

  s /= len;
  v /= len;
}

void Quaternion::normalizeSqr() // used only in the getInverse() method!
{
  float len_sqr = lengthSqr();
  MyAssert( !isZero( len_sqr ) );

  s /= len_sqr;
  v /= len_sqr;
}

void Quaternion::setIdentity()
{
  s = 1.0;
  v.set( 0.0, 0.0, 0.0 );
}

float Quaternion::cosPhiBetween( Quaternion const & q ) const
{
  float len1 =   length();
  float len2 = q.length();

  MyAssertRet( !isZero( len1 ) && !isZero( len2 ) );

  return dotProduct( q ) / (len1 * len2);
}

bool Quaternion::isEqual( Quaternion const& q, float epsilon ) const
{
  return eq( s, q.s, epsilon ) &&
    v.isEqual( q.v, epsilon );
}

