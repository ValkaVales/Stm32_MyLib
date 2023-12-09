#include "quaternion.h"
#include "MyMath/Common/base.h"
#include "Dbg/dbg.h"


// -------------------------------------------------------------------------- operators
Quaternion & Quaternion::operator += ( Quaternion const & q )
{
  s += q.s;
  v += q.v;
  return *this;
}

Quaternion & Quaternion::operator -= ( Quaternion const & q )
{
  s -= q.s;
  v -= q.v;
  return *this;
}

Quaternion & Quaternion::operator *= ( float d )
{
  s *= d;
  v *= d;
  return *this;
}

Quaternion & Quaternion::operator /= ( float d )
{
  //!!MyAssert( !isZero( d ) );
  s /= d;
  v /= d;
  return *this;
}

// -------------------------------------------------------------------------- unary operator
Quaternion Quaternion::operator - () const
{
  return Quaternion( -s, -v );
}

// -------------------------------------------------------------------------- static binary operators
Quaternion Quaternion::operator + ( Quaternion const & q ) const
{
  return Quaternion(
    s + q.s,
    v + q.v
  );
}

Quaternion Quaternion::operator - ( Quaternion const & q ) const
{
  return Quaternion(
    s - q.s,
    v - q.v
  );
}

Quaternion Quaternion::operator * ( float d ) const
{
  return Quaternion(
    s * d,
    v * d
  );
}

Quaternion Quaternion::operator / ( float d ) const
{
  //!!MyAssert( !isZero( d ) );
  return Quaternion(
    s / d,
    v / d
  );
}

// -------------------------------------------------------------------------- products
float Quaternion::dotProduct( Quaternion const & q ) const
{
  return s * q.s + v * q.v;
}

Quaternion Quaternion::crossProduct( Quaternion const & q ) const
{
  return Quaternion(
    q.s * s - v * q.v,
    q.v * s + v * q.s + v.crossProduct( q.v )
  );
}

