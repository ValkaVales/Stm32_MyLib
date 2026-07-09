#include "cyclic_array_float.h"
#include "Dbg/dbg.h"
#include <memory.h>


CyclicArrayFloat::CyclicArrayFloat( u16 size )
  : CyclycArrayBase ( size )
  , data            ( NULL )
  , total_sum       ( 0 )
{
  data = new Real[size];
  memset( data, 0, sizeof( Real ) * size );
}

CyclicArrayFloat::~CyclicArrayFloat()
{
  delete[] data;
}

void CyclicArrayFloat::push( Real elem )
{
  if ( isFull() )
  {
    Real oldest = data[startIdx()];
    total_sum -= oldest;
  }

  data[endIdx()] = elem;
  total_sum += elem;

  elemPushed();
}

Real CyclicArrayFloat::pop()
{
  MyAssertRet( !isEmpty() );

  Real res = data[startIdx()];
  total_sum -= res;

  elemPoped();
  return res;
}

Real CyclicArrayFloat::get( u16 idx ) const
{
  MyAssertRet( idx < curCount() );

  idx += startIdx();
  idx %= totalSize();

  return data[idx];
}

