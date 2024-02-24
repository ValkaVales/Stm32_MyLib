#pragma once

#include "MyMath/Vector/vector3f.h"


class Quaternion
{
private:
  float s;
  Vector3f v;

public:
  Quaternion(); // identity quaternion by default
  Quaternion( float s, Vector3f const & v );
  Quaternion( float s, float x, float y, float z );
  Quaternion( Quaternion const& q );
  ~Quaternion();

  Quaternion getConjugate () const;
  Quaternion getInverse   () const;

  float length   () const;
  float lengthSqr() const;

  inline float getS() const { return s; }
  inline Vector3f getV() const { return v; }

  void setIdentity();
  void normalize();

  float cosPhiBetween( Quaternion const & q ) const;
  bool isEqual( Quaternion const& q, float epsilon = EPSILON ) const;

  // rotation
  Vector3f rotateVector3       ( Vector3f const& v ) const; // v can be any vector (even not normalized)
  Vector3f rotateInverseVector3( Vector3f const& v ) const;

  void rotateByRotationQuaternion( Quaternion const& rotation_quaternion );
  void rotateByAngularSpeedVector( Vector3f const& angular_speed, float dt );

  static Quaternion calcRotationQuaternion( Vector3f const& normal, float angle );
  static Quaternion calcRotationFromVectorToVector( Vector3f const& v0, Vector3f const& v1 );

  // operators
  Quaternion & operator += ( Quaternion const & q );
  Quaternion & operator -= ( Quaternion const & q );
  Quaternion & operator *= ( float d );
  Quaternion & operator /= ( float d );

  // unary operator
  Quaternion operator - () const;

  // binary operators
  Quaternion operator + ( Quaternion const & q ) const;
  Quaternion operator - ( Quaternion const & q ) const;
  Quaternion operator * ( float d ) const;
  Quaternion operator / ( float d ) const;

  //
  float      dotProduct   ( Quaternion const & q ) const;
  Quaternion crossProduct ( Quaternion const & q ) const;

  // Euler angles
  void fromEulerAngles    ( float   roll, float   pitch, float   yaw );
  void fromEulerAnglesDeg ( float   roll, float   pitch, float   yaw );
  void toEulerAngles      ( float & roll, float & pitch, float & yaw ) const;
  //float roll();
  //float pitch();
  //float yaw();

  // imu
  Quaternion calcJacobian( Vector3f const& acc ) const; // acc - acceleration
  //Quaternion calcJacobian2( float ax, float ay ) const;

  void updateQuaternionUsingRungeKutta ( Vector3f const& gyro, float dt );
  void updateQuaternionUsingRungeKutta2( Vector3f const& gyro, Quaternion const& estimated_gyro_error_direction, float dt );

  static Quaternion accelToQuaternion( Vector3f accel );

private:
  void normalizeSqr();

  float calcRungeKuttaDeltas( Vector3f const& gyro, float dt, Vector3f& dv ) const; // returns ds
};
