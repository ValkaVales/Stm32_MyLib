#include "cyclic_array_float.h"
#include "Dbg/dbg.h"
#include <memory.h>


CyclicArrayFloat::CyclicArrayFloat( u16 size )
  : CyclycArrayBase ( size )
  , data            ( NULL )
  , total_sum       ( 0 )
{
  data = new float[size];
  memset( data, 0, sizeof( float ) * size );
}

CyclicArrayFloat::~CyclicArrayFloat()
{
  delete[] data;
}

void CyclicArrayFloat::push( float elem )
{
  if ( isFull() )
  {
    float oldest = data[startIdx()];
    total_sum -= oldest;
  }

  data[endIdx()] = elem;
  total_sum += elem;

  elemPushed();
}

float CyclicArrayFloat::pop()
{
  MyAssertRet( !isEmpty() );

  float res = data[startIdx()];
  total_sum -= res;

  elemPoped();
  return res;
}

float CyclicArrayFloat::get( u16 idx ) const
{
  MyAssertRet( idx < curCount() );

  idx += startIdx();
  idx %= totalSize();

  return data[idx];
}

