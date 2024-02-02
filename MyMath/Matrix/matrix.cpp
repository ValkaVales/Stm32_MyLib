#include "matrix.h"
#include "MyMath/Common/base.h"
#include "Common/my_string.h"
#include "Dbg/dbg.h"
#include <stdio.h> // for sprintf

const float MATRIX_EPSILON = 1e-7f;


Matrix::Matrix( u8 dimy, u8 dimx, char const * name )
  : value ( NULL )
  , dimy  ( dimy )
  , dimx  ( dimx )
  , size  ( dimx * dimy )
  , name  ( name )
{
  MyAssert( dimx >= 1 && dimy >= 1 );

  value = new float[dimx * dimy];
}

Matrix::Matrix( Matrix const& other )
  : value ( NULL )
  , dimy  ( other.dimy )
  , dimx  ( other.dimx )
  , size  ( other.size )
  , name  ( NULL )
{
  value = new float[size];
  for ( u16 i = 0; i < size; ++i )
    value[i] = other.value[i];
}

Matrix::~Matrix()
{
  delete[] value;
}

void Matrix::makeAllZero()
{
  for ( u16 i = 0; i < size; ++i )
    value[i] = 0.0f;
}

void Matrix::makeAllValue( float v )
{
  for ( u16 i = 0; i < size; ++i )
    value[i] = v;
}

void Matrix::makeIdentity()
{
  MyAssert( dimx == dimy );

  makeAllZero();

  for ( u8 i = 0; i < dimx; ++i )
    (*this)[i][i] = 1.0f;
}

void Matrix::show()
{
  if ( name )
    logg( "-------------------- matrix %s   [%u, %u]", name, dimy, dimx );
  else
    logg( "-------------------- matrix  [%u, %u]", dimy, dimx );

  const u8 LEN1 = 200;
  const u8 LEN2 = 20;

  for ( u8 j = 0; j < dimy; ++j )
  {
    char buf1[LEN1];
    char buf2[LEN2];
    buf1[0] = 0;

    for ( u8 i = 0; i < dimx; ++i )
    {
      float v = (*this)[j][i];
      snprintf( buf2, LEN2, "%0.2f  ", v );
      my_strncat( buf1, LEN1, buf2, LEN2 );
    }

    logg( buf1 );
  }
}

void Matrix::operator= ( Matrix const& other )
{
  MyAssert( dimx == other.dimx && dimy == other.dimy );

  for ( u16 i = 0; i < size; ++i )
    value[i] = other.value[i];
}

bool Matrix::operator==( Matrix const& other ) const
{
  if ( dimx != other.dimx
    || dimy != other.dimy )
    return false;

  for ( u16 i = 0; i < size; ++i )
    if ( !eq( value[i], other.value[i], MATRIX_EPSILON ) )
      return false;

  return true;
}

bool Matrix::operator!=( Matrix const& other ) const
{
  return !(*this == other);
}

void Matrix::operator+=( Matrix const & other )
{
  MyAssert( dimx == other.dimx && dimy == other.dimy );

  for ( u16 i = 0; i < size; ++i )
    value[i] += other.value[i];
}

void Matrix::operator-=( Matrix const & other )
{
  MyAssert( dimx == other.dimx && dimy == other.dimy );

  for ( u16 i = 0; i < size; ++i )
    value[i] -= other.value[i];
}

void Matrix::operator*=( float d )
{
  for ( u16 i = 0; i < size; ++i )
    value[i] *= d;
}

void Matrix::operator/=( float d )
{
  MyAssert( !isZero( d ) );

  for ( u16 i = 0; i < size; ++i )
    value[i] /= d;
}

Matrix Matrix::operator+( Matrix const& other ) const
{
  MyAssert( dimx == other.dimx && dimy == other.dimy );

  Matrix res = *this;
  res += other;
  return res;
}

Matrix Matrix::operator-( Matrix const& other ) const
{
  MyAssert( dimx == other.dimx && dimy == other.dimy );

  Matrix res = *this;
  res -= other;
  return res;
}

Matrix Matrix::operator*( float v ) const
{
  Matrix res = *this;
  res *= v;
  return res;
}

Matrix Matrix::operator/( float v ) const
{
  Matrix res = *this;
  res /= v;
  return res;
}

Matrix Matrix::operator*( Matrix const & other ) const
{
  Matrix res( dimy, other.dimx );
  res.makeAllZero();

  MyAssertRet2( dimx == other.dimy, res );

  // TODO: this may be faster

  for ( u8 i = 0; i < other.dimx; ++i )
  {
    for ( u8 j = 0; j < dimy; ++j )
    {
      float s = 0;
      for ( u8 k = 0; k < dimx; ++k )
        s += (*this)[j][k] * other[k][i];

      res[j][i] = s;
    }
  }

  return res;
}

Matrix Matrix::transpose() const
{
  Matrix res( dimx, dimy );
  res.makeAllZero();

  for ( u8 i = 0; i < dimx; ++i )
    for ( u8 j = 0; j < dimy; ++j )
      res[i][j] = (*this)[j][i];

  return res;
}


float* Matrix::operator[]( u8 i )
{
  MyAssertRet( i >= 0 && i < dimx );
  return value + i * dimy;
}

float* const Matrix::operator[]( u8 i ) const
{
  MyAssertRet( i >= 0 && i < dimx );
  return value + i * dimy;
}

