#include "quaternion.h"
#include "MyMath/Common/base.h"
#include "Dbg/dbg.h"


Quaternion::Quaternion()
  : s ( 1.0f ) // identity quaternion by default
{
}

Quaternion::Quaternion( Real s, Vector3f const & v )
  : s ( s )
  , v ( v )
{
}

Quaternion::Quaternion( Real s, Real x, Real y, Real z )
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

Real Quaternion::length() const
{
  return sqrt( lengthSqr() );
}

Real Quaternion::lengthSqr() const
{
  return sqr( s ) + v.lengthSqr();
}

void Quaternion::normalize()
{
  Real len = length();
  //logg( "Quaternion::normalize()   len %0.4f", len );
  MyAssert( !isZero( len ) );

  s /= len;
  v /= len;
}

void Quaternion::normalizeSqr() // used only in the getInverse() method!
{
  Real len_sqr = lengthSqr();
  MyAssert( !isZero( len_sqr ) );

  s /= len_sqr;
  v /= len_sqr;
}

void Quaternion::setIdentity()
{
  s = 1.0;
  v.set( 0.0, 0.0, 0.0 );
}

Real Quaternion::cosPhiBetween( Quaternion const & q ) const
{
  Real len1 =   length();
  Real len2 = q.length();

  MyAssertRet( !isZero( len1 ) && !isZero( len2 ) );

  return dotProduct( q ) / (len1 * len2);
}

bool Quaternion::isEqual( Quaternion const& q, Real epsilon ) const
{
  return eq( s, q.s, epsilon ) &&
    v.isEqual( q.v, epsilon );
}

