#include "quaternion.h"
#include "MyMath/Common/base.h"


Quaternion Quaternion::calcJacobian( Vector3f const& acc ) const // acc - acceleration
{
  Real s2 =   s * 2.0;
  Real x2 = v.x * 2.0;
  Real y2 = v.y * 2.0;
  Real z2 = v.z * 2.0;

  Real x4 = x2 * 2.0;
  Real y4 = y2 * 2.0;

  // calc objective function
  Real fx =       x2 * v.z - s2 * v.y - acc.x;
  Real fy =       s2 * v.x + y2 * v.z - acc.y;
  Real fz = 1.0 - x2 * v.x - y2 * v.y - acc.z;

  // calc Jacobian (gradient)

  return Quaternion(
       -y2 * fx + x2 * fy,
        z2 * fx + s2 * fy - x4 * fz,
       -s2 * fx + z2 * fy - y4 * fz,
        x2 * fx + y2 * fy
    );
}

Real Quaternion::calcRungeKuttaDeltas( Vector3f const& gyro, Real dt, Vector3f& dv ) const // returns ds
{
  dt *= 0.5;

  Real ds = (-v.x * gyro.x  -  v.y * gyro.y  -  v.z * gyro.z) * dt;
  dv.x      = (   s * gyro.x  +  v.y * gyro.z  -  v.z * gyro.y) * dt;
  dv.y      = (   s * gyro.y  -  v.x * gyro.z  +  v.z * gyro.x) * dt;
  dv.z      = (   s * gyro.z  +  v.x * gyro.y  -  v.y * gyro.x) * dt;

  return ds;
}

void Quaternion::updateQuaternionUsingRungeKutta( Vector3f const& gyro, Real dt )
{
  Vector3f dv;
  Real ds = calcRungeKuttaDeltas( gyro, dt, dv );

  s += ds;
  v += dv;

  normalize();
}

void Quaternion::updateQuaternionUsingRungeKutta2( Vector3f const& gyro, Quaternion const& estimated_gyro_error_direction, Real dt )
{
  Vector3f dv;
  Real ds = calcRungeKuttaDeltas( gyro, dt, dv );

  s += ds - estimated_gyro_error_direction.s * dt;
  v += dv - estimated_gyro_error_direction.v * dt;

  normalize();
}

Quaternion Quaternion::accelToQuaternion( Vector3f accel )
{
  Real acc_len = accel.length();
  accel *= 1.0f / acc_len;

  Vector3f down_vector( 0.0f, 0.0f, 1.0f );
  Quaternion q = calcRotationFromVectorToVector( down_vector, accel );

  return q;
}

