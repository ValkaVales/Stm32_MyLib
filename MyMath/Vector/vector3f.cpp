#include "vector3f.h"
#include "MyMath/Common/base.h"
#include "Dbg/dbg.h"


Vector3f::Vector3f()
  : x ( 0 )
  , y ( 0 )
  , z ( 0 )
{
}

Vector3f::Vector3f( float x, float y, float z )
  : x ( x )
  , y ( y )
  , z ( z )
{
}

Vector3f::Vector3f( Vector3f const& v )
  : x ( v.x )
  , y ( v.y )
  , z ( v.z )
{
}

void Vector3f::reset()
{
  x = 0.0;
  y = 0.0;
  z = 0.0;
}

void Vector3f::set( float x, float y, float z )
{
  this->x = x;
  this->y = y;
  this->z = z;
}

bool Vector3f::isEqual( Vector3f const & v, float eps ) const
{
  return
    eq( x, v.x, eps ) &&
    eq( y, v.y, eps ) &&
    eq( z, v.z, eps );
}

float Vector3f::length() const
{
  return sqrt( lengthSqr() );
}

float Vector3f::lengthSqr() const
{
  return sqr( x ) + sqr( y ) + sqr( z );
}

float Vector3f::distTo( Vector3f const & v ) const
{
  return sqrt( distToSqr( v ) );
}

float Vector3f::distToSqr( Vector3f const & v ) const
{
  return
      sqr( v.x - x )
    + sqr( v.y - y )
    + sqr( v.z - z )
    ;
}

float Vector3f::cosPhiBetween( Vector3f const & v ) const
{
  float len1 =   length();
  float len2 = v.length();

  MyAssertRet( !isZero( len1 ) && !isZero( len2 ) );

  float dot_product = (*this) * v;
  return dot_product / (len1 * len2);
}

bool Vector3f::isZeroVector() const
{
  return isZero( x ) && isZero( y ) && isZero( z );
}

void Vector3f::normalize()
{
  float len = length();
  MyAssert( !isZero( len ) );
  /*if ( isZero(len) )
  {
    x = 1.0;
    y = 0.0;
    z = 0.0;
    return;
  }*/

  x /= len;
  y /= len;
  z /= len;
}

// -------------------------------------------------------------------------- operators
void Vector3f::operator+= ( Vector3f const & v )
{
  x += v.x;
  y += v.y;
  z += v.z;
}

void Vector3f::operator -= ( Vector3f const & v )
{
  x -= v.x;
  y -= v.y;
  z -= v.z;
}

void Vector3f::operator *= ( float d )
{
  x *= d;
  y *= d;
  z *= d;
}

void Vector3f::operator /= ( float d )
{
  MyAssert( !isZero( d ) );
  x /= d;
  y /= d;
  z /= d;
}

// -------------------------------------------------------------------------- unary operator
Vector3f Vector3f::operator - () const
{
  return Vector3f( -x, -y, -z );
}

// -------------------------------------------------------------------------- binary operators
Vector3f Vector3f::operator + ( Vector3f const & v ) const
{
  return Vector3f(
    x + v.x,
    y + v.y,
    z + v.z
  );
}

Vector3f Vector3f::operator - ( Vector3f const & v ) const
{
  return Vector3f(
    x - v.x,
    y - v.y,
    z - v.z
  );
}

Vector3f Vector3f::operator * ( float d ) const
{
  return Vector3f(
    x * d,
    y * d,
    z * d
  );
}

Vector3f Vector3f::operator / ( float d ) const
{
  //!!MyAssert( !isZero( d ) );
  return Vector3f(
    x / d,
    y / d,
    z / d
  );
}

// -------------------------------------------------------------------------
float Vector3f::operator * ( Vector3f const & v ) const
{
  return x * v.x
       + y * v.y
       + z * v.z;
}

Vector3f Vector3f::crossProduct( Vector3f const & v ) const
{
  return Vector3f(
    y * v.z - z * v.y,
    z * v.x - x * v.z,
    x * v.y - y * v.x
  );
}

// -------------------------------------------------------------------------
Vector3f Vector3f::lerpVectors( Vector3f const& a, Vector3f const& b, float t )
{
  return Vector3f(
    a.x + (b.x - a.x) * t,
    a.y + (b.y - a.y) * t,
    a.z + (b.z - a.z) * t
  );
}

// -------------------------------------------------------------------------
Vector2i Vector3f::xyToVector2i() const
{
  return Vector2i( (int)x, (int)y );
}

