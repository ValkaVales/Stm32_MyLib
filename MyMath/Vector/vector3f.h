#pragma once

#include "vector2i.h"
#include "MyMath/Common/consts.h"


class Vector3f
{
public:
  Real x;
  Real y;
  Real z;

public:
  Vector3f();
  Vector3f( Real x, Real y, Real z );
  Vector3f( Vector3f const& v );

  void reset();
  void set( Real x, Real y, Real z );

  bool isEqual( Vector3f const & v, Real eps = EPSILON ) const;

  Real length   () const;
  Real lengthSqr() const;

  Real distTo        ( Vector3f const & v ) const;
  Real distToSqr     ( Vector3f const & v ) const;
  Real cosPhiBetween ( Vector3f const & v ) const;

  bool isZeroVector() const;

  void normalize();

  void operator += ( Vector3f const & v );
  void operator -= ( Vector3f const & v );
  void operator *= ( Real d );
  void operator /= ( Real d );

  // unary operator
  Vector3f operator - () const;

  // binary operators
  Vector3f operator + ( Vector3f const & v ) const;
  Vector3f operator - ( Vector3f const & v ) const;
  Vector3f operator * ( Real d ) const;
  Vector3f operator / ( Real d ) const;

  //
  Real    operator *  ( Vector3f const & v ) const;
  Vector3f crossProduct( Vector3f const & v ) const;

  //
  static Vector3f lerpVectors( Vector3f const& a, Vector3f const& b, Real t );

  //
  Vector2i xyToVector2i() const;
};

