#pragma once

#include "Common/types.h"


class Matrix
{
private:
  Real * m;
  u8 dimy;
  u8 dimx;
  u16 size;

  char const * name; // for DEBUG only. TODO: remove

public:
  Matrix( u8 dimy, u8 dimx, char const * name = 0ul );
  Matrix( Matrix const& other );
  ~Matrix();

  void makeAllZero();
  void makeIdentity();
  void makeAllValue( Real v );

  inline void set1( Real v0                                                                          ) { m[0] = v0; }
  inline void set2( Real v0, Real v1                                                                 ) { m[0] = v0; m[1] = v1; }
  inline void set3( Real v0, Real v1, Real v2                                                        ) { m[0] = v0; m[1] = v1; m[2] = v2; }
  inline void set4( Real v0, Real v1, Real v2, Real v3                                               ) { m[0] = v0; m[1] = v1; m[2] = v2; m[3] = v3; }
  inline void set5( Real v0, Real v1, Real v2, Real v3, Real v4                                      ) { m[0] = v0; m[1] = v1; m[2] = v2; m[3] = v3; m[4] = v4; }
  inline void set6( Real v0, Real v1, Real v2, Real v3, Real v4, Real v5                             ) { m[0] = v0; m[1] = v1; m[2] = v2; m[3] = v3; m[4] = v4; m[5] = v5; }
  //       no set7()
  inline void set8( Real v0, Real v1, Real v2, Real v3, Real v4, Real v5, Real v6, Real v7           ) { m[0] = v0; m[1] = v1; m[2] = v2; m[3] = v3; m[4] = v4; m[5] = v5; m[6] = v6; m[7] = v7; }
  inline void set9( Real v0, Real v1, Real v2, Real v3, Real v4, Real v5, Real v6, Real v7, Real v8  ) { m[0] = v0; m[1] = v1; m[2] = v2; m[3] = v3; m[4] = v4; m[5] = v5; m[6] = v6; m[7] = v7; m[8] = v8; }

  void show();

  Real*       operator[]( u8 i );
  Real* const operator[]( u8 i ) const;

  inline Real get( int j, int i ) const { return m[j * dimy + i]; }

  void operator= ( Matrix const& other );

  bool operator==( Matrix const& other ) const;
  bool operator!=( Matrix const& other ) const;

  void operator+=( Matrix const & other );
  void operator-=( Matrix const & other );

  void operator*=( Real d );
  void operator/=( Real d );

  Matrix operator+( Matrix const & other ) const;
  Matrix operator-( Matrix const & other ) const;
  Matrix operator*( Matrix const & other ) const;
  Matrix operator*( Real v ) const;
  Matrix operator/( Real v ) const;

  // unary operators
  inline Matrix operator~() const { return transpose(); }
  Matrix transpose() const;

  // inverse
  Matrix inverse1x1() const;
  Matrix inverse2x2() const;
  Matrix inverse3x3() const;
};

