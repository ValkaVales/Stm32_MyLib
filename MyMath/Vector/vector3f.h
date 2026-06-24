#pragma once

#include "vector2i.h"
#include "MyMath/Common/consts.h"


class Vector3f
{
public:
  float x;
  float y;
  float z;

public:
  Vector3f();
  Vector3f( float x, float y, float z );
  Vector3f( Vector3f const& v );

  void reset();
  void set( float x, float y, float z );

  bool isEqual( Vector3f const & v, float eps = EPSILON ) const;

  float length   () const;
  float lengthSqr() const;

  float distTo        ( Vector3f const & v ) const;
  float distToSqr     ( Vector3f const & v ) const;
  float cosPhiBetween ( Vector3f const & v ) const;

  bool isZeroVector() const;

  void normalize();

  void operator += ( Vector3f const & v );
  void operator -= ( Vector3f const & v );
  void operator *= ( float d );
  void operator /= ( float d );

  // unary operator
  Vector3f operator - () const;

  // binary operators
  Vector3f operator + ( Vector3f const & v ) const;
  Vector3f operator - ( Vector3f const & v ) const;
  Vector3f operator * ( float d ) const;
  Vector3f operator / ( float d ) const;

  //
  float    operator *  ( Vector3f const & v ) const;
  Vector3f crossProduct( Vector3f const & v ) const;

  //
  static Vector3f lerpVectors( Vector3f const& a, Vector3f const& b, float t );

  //
  Vector2i xyToVector2i() const;
};

