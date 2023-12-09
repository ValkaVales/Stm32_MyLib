#include "quaternion.h"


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

