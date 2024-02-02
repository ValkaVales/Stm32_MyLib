#pragma once

#include "Common/types.h"


class Matrix
{
private:
  float * m;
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
  void makeAllValue( float v );

  inline void set1( float v0                                                                                  ) { m[0] = v0; }
  inline void set2( float v0, float v1                                                                        ) { m[0] = v0; m[1] = v1; }
  inline void set3( float v0, float v1, float v2                                                              ) { m[0] = v0; m[1] = v1; m[2] = v2; }
  inline void set4( float v0, float v1, float v2, float v3                                                    ) { m[0] = v0; m[1] = v1; m[2] = v2; m[3] = v3; }
  inline void set5( float v0, float v1, float v2, float v3, float v4                                          ) { m[0] = v0; m[1] = v1; m[2] = v2; m[3] = v3; m[4] = v4; }
  inline void set6( float v0, float v1, float v2, float v3, float v4, float v5                                ) { m[0] = v0; m[1] = v1; m[2] = v2; m[3] = v3; m[4] = v4; m[5] = v5; }
  //       no set7()
  inline void set8( float v0, float v1, float v2, float v3, float v4, float v5, float v6, float v7            ) { m[0] = v0; m[1] = v1; m[2] = v2; m[3] = v3; m[4] = v4; m[5] = v5; m[6] = v6; m[7] = v7; }
  inline void set9( float v0, float v1, float v2, float v3, float v4, float v5, float v6, float v7, float v8  ) { m[0] = v0; m[1] = v1; m[2] = v2; m[3] = v3; m[4] = v4; m[5] = v5; m[6] = v6; m[7] = v7; m[8] = v8; }

  void show();

  float*       operator[]( u8 i );
  float* const operator[]( u8 i ) const;

  inline double get( int j, int i ) const { return m[j * dimy + i]; }

  void operator= ( Matrix const& other );

  bool operator==( Matrix const& other ) const;
  bool operator!=( Matrix const& other ) const;

  void operator+=( Matrix const & other );
  void operator-=( Matrix const & other );

  void operator*=( float d );
  void operator/=( float d );

  Matrix operator+( Matrix const & other ) const;
  Matrix operator-( Matrix const & other ) const;
  Matrix operator*( Matrix const & other ) const;
  Matrix operator*( float v ) const;
  Matrix operator/( float v ) const;

  // unary operators
  inline Matrix operator~() const { return transpose(); }
  Matrix transpose() const;

  // inverse
  Matrix inverse1x1() const;
  Matrix inverse2x2() const;
  Matrix inverse3x3() const;
};

