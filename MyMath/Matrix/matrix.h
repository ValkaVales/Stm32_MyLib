#pragma once

#include "Common/types.h"


class Matrix
{
private:
  float * value;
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

  inline void set2( float v0, float v1                                                                        ) { value[0] = v0; value[1] = v1; }
  inline void set3( float v0, float v1, float v2                                                              ) { value[0] = v0; value[1] = v1; value[2] = v2; }
  inline void set4( float v0, float v1, float v2, float v3                                                    ) { value[0] = v0; value[1] = v1; value[2] = v2; value[3] = v3; }
  inline void set5( float v0, float v1, float v2, float v3, float v4                                          ) { value[0] = v0; value[1] = v1; value[2] = v2; value[3] = v3; value[4] = v4; }
  inline void set6( float v0, float v1, float v2, float v3, float v4, float v5                                ) { value[0] = v0; value[1] = v1; value[2] = v2; value[3] = v3; value[4] = v4; value[5] = v5; }
  //       no set7()
  inline void set8( float v0, float v1, float v2, float v3, float v4, float v5, float v6, float v7            ) { value[0] = v0; value[1] = v1; value[2] = v2; value[3] = v3; value[4] = v4; value[5] = v5; value[6] = v6; value[7] = v7; }
  inline void set9( float v0, float v1, float v2, float v3, float v4, float v5, float v6, float v7, float v8  ) { value[0] = v0; value[1] = v1; value[2] = v2; value[3] = v3; value[4] = v4; value[5] = v5; value[6] = v6; value[7] = v7; value[8] = v8; }

  void show();

  float* operator[]( u8 i );
  float* const operator[]( u8 i ) const;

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

  Matrix transpose() const;
};

