#pragma once

#include "cyclic_array_base.h"

/*
// ===================================================================================================== for integral types
template<class T>
class CyclicArray : public CyclycArrayBase
{
private:
  T * data;
  T total_sum;

public:
  CyclicArray( u16 size );
  ~CyclicArray();

  void push( T elem );
  T pop();
  T get( u16 idx ) const;

  inline T totalSum  () const { return total_sum; }
  inline T getAverage() const { return total_sum / curCount(); }
};

volatile void fakeCyclicArrayFunc();
*/
