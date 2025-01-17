#pragma once

#include "cyclic_array_base.h"


class CyclicArrayFloat : public CyclycArrayBase
{
private:
  float * data;
  float total_sum;

public:
  CyclicArrayFloat( u16 size );
  ~CyclicArrayFloat();

  void push( float elem );
  float pop();
  float get( u16 idx ) const;

  inline float totalSum  () const { return total_sum; }
  inline float getAverage() const { return total_sum / curCount(); }
};

