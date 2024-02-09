#include "matrix.h"
#include "MyMath/Common/base.h"
#include "Dbg/dbg.h"


Matrix Matrix::inverse1x1() const
{
  Matrix res( 1, 1 );
  MyAssertRet2( dimx == 1 && dimy == 1, res );

  res.m[0] = 1.0 / m[0];
  return res;
}

Matrix Matrix::inverse2x2() const
{
  Matrix res( 2, 2 );

  MyAssertRet2( dimx == 2 && dimy == 2, res );

  double d = m[0] * m[3] - m[1] * m[2];
  double determinant = 1.0 / d;

  res.m[0] =  m[3] * determinant,
  res.m[1] = -m[1] * determinant,
  res.m[2] = -m[2] * determinant,
  res.m[3] =  m[0] * determinant;

  return res;
}

Matrix Matrix::inverse3x3() const
{
  Matrix res( 3, 3 );

  MyAssertRet2( dimx == 3 && dimy == 3, res );

  double d =
    get(0,0) * (get(1,1) * get(2,2) - get(2,1) * get(1,2))
   -get(1,0) * (get(0,1) * get(2,2) - get(2,1) * get(0,2))
   +get(2,0) * (get(0,1) * get(1,2) - get(1,1) * get(0,2));

  double determinant = 1.0 / d;

  res[0][0] =  (get(1,1) * get(2,2) - get(2,1) * get(1,2)) * determinant;
  res[1][0] = -(get(1,0) * get(2,2) - get(2,0) * get(1,2)) * determinant;
  res[2][0] =  (get(1,0) * get(2,1) - get(2,0) * get(1,1)) * determinant;
  res[0][1] = -(get(0,1) * get(2,2) - get(2,1) * get(0,2)) * determinant;
  res[1][1] =  (get(0,0) * get(2,2) - get(2,0) * get(0,2)) * determinant;
  res[2][1] = -(get(0,0) * get(2,1) - get(2,0) * get(0,1)) * determinant;
  res[0][2] =  (get(0,1) * get(1,2) - get(1,1) * get(0,2)) * determinant;
  res[1][2] = -(get(0,0) * get(1,2) - get(1,0) * get(0,2)) * determinant;
  res[2][2] =  (get(0,0) * get(1,1) - get(1,0) * get(0,1)) * determinant;

  return res;
}

