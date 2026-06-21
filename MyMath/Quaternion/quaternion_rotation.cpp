#include "quaternion.h"
#include "MyMath/Common/base.h"


Vector3f Quaternion::rotateVector3( Vector3f const& v ) const
{
  Quaternion q_conj = getConjugate();
  Quaternion q_target( 0, v );

  Quaternion q_res = crossProduct( q_target ).crossProduct( q_conj );
  return q_res.v;
}

Vector3f Quaternion::rotateInverseVector3( Vector3f const& v ) const
{
  Quaternion q = getInverse();
  return q.rotateVector3( v );
}

void Quaternion::rotateByRotationQuaternion( Quaternion const& rotation_quaternion )
{
  *this = rotation_quaternion.crossProduct( *this );
  normalize();
}

void Quaternion::rotateByAngularSpeedVector( Vector3f const& angular_speed, float dt )
{
  // Convert angular speed into a quaternion, which represent the rotation increment
  Quaternion delta_rotation( 1.0f, angular_speed * (dt / 2.0f) );
  rotateByRotationQuaternion( delta_rotation );
}

Quaternion Quaternion::calcRotationQuaternion( Vector3f const& normal, float angle )
{
  float a2 = angle / 2.0f; // div 2, because later in rotateVector3() we actually rotate it twice.
  float cosa = cosf( a2 );
  float sina = sinf( a2 );

  return Quaternion( cosa, normal * sina );
}

Quaternion Quaternion::calcRotationFromVectorToVector( Vector3f const& v0, Vector3f const& v1 )
{
  // Based on Stan Melax's article in Game Programming Gems, 1 article
  Quaternion res;

  float cos_theta = v0 * v1;
  if ( ge( cos_theta, 1.0f ) ) // If dot == 1, vectors are the same
  {
    res.setIdentity();
    return res;
  }

  if ( le( cos_theta, -1.0f ) )
  {
    // special case when vectors are in opposite directions:
    // there is no "ideal" rotation axis
    // So guess one; any will do as long as it's perpendicular to start
    // This implementation favors a rotation around the Up axis (Z),
    // since it's often what you want to do.

    Vector3f axis( 0.0f, 0.0f, 1.0f );
    axis = axis.crossProduct( v0 );

    if ( isZero( axis.lengthSqr() ) )
    {
      axis.set( 0.0f, 1.0f, 0.0f );
      axis = axis.crossProduct( v0 );
    }

    axis.normalize();
    res.s = 0.0f;
    res.v = axis;
    return res;
  }

  //
  float s = sqrtf( (1 + cos_theta) * 2.0f );
  Vector3f axis2 = v0.crossProduct( v1 ) / s;

  res.s = s * 0.5f;
  res.v = axis2;
  return res;
}

