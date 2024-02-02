#pragma once

#include "Common/types.h"


class Matrix
{
private:
  float * value;
  u8 dimx;
  u8 dimy;
  u16 size;

  char const * name;

public:
  Matrix( u8 dimx, u8 dimy, char const * name = 0ul );
  ~Matrix();

  void makeAllZero();
  void makeIdentity();
  void makeAllValue( float v );

  void show();

  float* operator[]( u8 i );
  float* const operator[]( u8 i ) const;

  bool operator==( Matrix const& other ) const;
  bool operator!=( Matrix const& other ) const;

  void operator+=( Matrix const & other );
  void operator-=( Matrix const & other );

  void operator*=( float d );
  void operator/=( float d );

  Matrix operator*( Matrix const & other ) const;

  Matrix transpose() const;
};

