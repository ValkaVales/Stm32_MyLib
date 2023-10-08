#include "sequential_buffer.h"
#include "common.h"
#include <memory.h>

/*
SequentialBuffer::SequentialBuffer()
  : last_value    ( 0 )
  , idx           ( 0 )
  , sum           ( 0 )
  , idx_for_moment_arr ( 0 )
{
  memset( arr, 0, sizeof(i16) * ARR_AVE_SIZE );
#ifdef DRAW_MOMENT_GRAPH
  memset( moment_arr, 0, sizeof(i16) * MOMENT_ARR_SIZE );
#endif
}

void SequentialBuffer::push( u16 value )
{
  sum -= arr[idx];

  // TODO: lock!!
  arr[idx] = value;
#ifdef DRAW_MOMENT_GRAPH
  moment_arr[idx_for_moment_arr] = value;
#endif
  last_value = value;
  // TODO: unlock

  sum += value;

  incIndex( idx, ARR_AVE_SIZE );
#ifdef DRAW_MOMENT_GRAPH
  incIndex( idx_for_moment_arr, MOMENT_ARR_SIZE );
#endif
}

u16 SequentialBuffer::getLast() const
{
  // TODO: lock!!
  u16 res = last_value;
  // TODO: unlock

  return res;
}

u16 SequentialBuffer::getAverage() const
{
  //MyAssert( sum >= 0 );

  // TODO: lock!!
  u16 res = sum;
  // TODO: unlock

  return res / ARR_AVE_SIZE;
}

#ifdef DRAW_MOMENT_GRAPH
void SequentialBuffer::copyMomentArrTo( u16 * dest ) const
{
  // TODO: lock!!
  memcpy( dest, moment_arr, sizeof(i16) * MOMENT_ARR_SIZE );
  // TODO: unlock
}
#endif
*/
