#pragma once

#include "MyMath/Vector/vector3f.h"


class Quaternion
{
private:
  Real s;
  Vector3f v;

public:
  Quaternion(); // identity quaternion by default
  Quaternion( Real s, Vector3f const & v );
  Quaternion( Real s, Real x, Real y, Real z );
  Quaternion( Quaternion const& q );
  ~Quaternion();

  Quaternion getConjugate () const;
  Quaternion getInverse   () const;

  Real length   () const;
  Real lengthSqr() const;

  inline Real getS() const { return s; }
  inline Vector3f getV() const { return v; }

  void setIdentity();
  void normalize();

  Real cosPhiBetween( Quaternion const & q ) const;
  bool isEqual( Quaternion const& q, Real epsilon = EPSILON ) const;

  // rotation
  Vector3f rotateVector3       ( Vector3f const& v ) const; // v can be any vector (even not normalized)
  Vector3f rotateInverseVector3( Vector3f const& v ) const;

  void rotateByRotationQuaternion( Quaternion const& rotation_quaternion );
  void rotateByAngularSpeedVector( Vector3f const& angular_speed, Real dt );

  static Quaternion calcRotationQuaternion( Vector3f const& normal, Real angle );
  static Quaternion calcRotationFromVectorToVector( Vector3f const& v0, Vector3f const& v1 );

  // operators
  Quaternion & operator += ( Quaternion const & q );
  Quaternion & operator -= ( Quaternion const & q );
  Quaternion & operator *= ( Real d );
  Quaternion & operator /= ( Real d );

  // unary operator
  Quaternion operator - () const;

  // binary operators
  Quaternion operator + ( Quaternion const & q ) const;
  Quaternion operator - ( Quaternion const & q ) const;
  Quaternion operator * ( Real d ) const;
  Quaternion operator / ( Real d ) const;

  //
  Real      dotProduct   ( Quaternion const & q ) const;
  Quaternion crossProduct ( Quaternion const & q ) const;

  // Euler angles
  void fromEulerAngles    ( Real   roll, Real   pitch, Real   yaw );
  void fromEulerAnglesDeg ( Real   roll, Real   pitch, Real   yaw );
  void toEulerAngles      ( Real & roll, Real & pitch, Real & yaw ) const;
  //Real roll();
  //Real pitch();
  //Real yaw();

  // imu
  Quaternion calcJacobian( Vector3f const& acc ) const; // acc - acceleration
  //Quaternion calcJacobian2( Real ax, Real ay ) const;

  void updateQuaternionUsingRungeKutta ( Vector3f const& gyro, Real dt );
  void updateQuaternionUsingRungeKutta2( Vector3f const& gyro, Quaternion const& estimated_gyro_error_direction, Real dt );

  static Quaternion accelToQuaternion( Vector3f accel );

private:
  void normalizeSqr();

  Real calcRungeKuttaDeltas( Vector3f const& gyro, Real dt, Vector3f& dv ) const; // returns ds
};
