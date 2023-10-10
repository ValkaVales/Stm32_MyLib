#pragma once

#include "types.h"

/*#define DRAW_MOMENT_GRAPH


class SequentialBuffer
{
public:
#ifdef DRAW_MOMENT_GRAPH
  static const u16 MOMENT_ARR_SIZE  = 300;
#endif
private:
  static const u16 ARR_AVE_SIZE = 8;

  u16 arr[ARR_AVE_SIZE];
  u16 last_value;
  u16 idx;
  i32 sum;

#ifdef DRAW_MOMENT_GRAPH
  u16 moment_arr[MOMENT_ARR_SIZE];
  u16 idx_for_moment_arr;
#endif

public:
  SequentialBuffer();

  void push( u16 value );

  u16 getLast() const;
  u16 getAverage() const;

#ifdef DRAW_MOMENT_GRAPH
  void copyMomentArrTo( u16 * dest ) const;
#endif
};
*/
