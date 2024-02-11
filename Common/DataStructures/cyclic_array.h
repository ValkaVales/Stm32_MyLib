#pragma once

#include "Common/types.h"


class CyclycArrayBase
{
private:
  u16 total_size;
  u16 i1;
  u16 i2;
  u16 count;

public:
  CyclycArrayBase( u16 size );

  inline u16 totalSize() const { return total_size; }
  inline u16 curCount () const { return count     ; }

  inline bool isEmpty() const { return count == 0; }
  inline bool isFull () const { return count == total_size; }
  
protected:
  void elemPushed();
  void elemPoped();

  inline u16 startIdx() const { return i1; }
  inline u16 endIdx  () const { return i2; }
};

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
