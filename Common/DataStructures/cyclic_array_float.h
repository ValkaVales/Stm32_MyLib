#pragma once

#include "cyclic_array_base.h"


class CyclicArrayFloat : public CyclycArrayBase
{
private:
  Real * data;
  Real total_sum;

public:
  CyclicArrayFloat( u16 size );
  ~CyclicArrayFloat();

  void push( Real elem );
  Real pop();
  Real get( u16 idx ) const;

  inline Real totalSum  () const { return total_sum; }
  inline Real getAverage() const { return total_sum / curCount(); }
};

