#include "cyclic_array.h"
//#include "common/consts.h"
//#include "common/common_funcs.h"
#include "Dbg/dbg.h"
//#include <memory.h>

/*
volatile void fakeCyclicArrayFunc()
{
  CyclicArray<u16>   ca1( 1 );
  CyclicArray<float> ca2( 1 );

  ca2.push( 0.0f );
  ca2.pop();
  ca2.get( 0 );
}
*/

CyclycArrayBase::CyclycArrayBase( u16 size )
  : total_size  ( size )
  , i1          ( 0 )
  , i2          ( 0 )
  , count       ( 0 )
{
}

void CyclycArrayBase::elemPushed()
{
  i2 = (i2 + 1) % total_size;

  if ( count++ >= total_size )
  {
    count = total_size;
    i1 = i2;
  }
}

void CyclycArrayBase::elemPoped()
{
  MyAssert( count > 0 );

  i1 = (i1 + 1) % total_size;
  --count;
}

/*
// ===================================================================================================== CyclicArray, for integral types
template<class T>
CyclicArray<T>::CyclicArray( u16 size )
  : CyclycArrayBase ( size )
  , data            ( NULL )
  , total_sum       ( 0 )
{
  data = new T[size];
  memset( data, 0, sizeof( T ) * size );
}

template<class T>
CyclicArray<T>::~CyclicArray()
{
  delete[] data;
}

template<class T>
void CyclicArray<T>::push( T elem )
{
  if ( isFull() )
  {
    T oldest = data[startIdx()];
    total_sum -= oldest;
  }

  data[endIdx()] = elem;
  total_sum += elem;

  elemPushed();
}

template<class T>
T CyclicArray<T>::pop()
{
  MyAssertRet( !isEmpty() );

  T res = data[startIdx()];
  total_sum -= res;

  elemPoped();
  return res;
}

template<class T>
T CyclicArray<T>::get( u16 idx ) const
{
  MyAssertRet( idx < curCount() );

  idx += startIdx();
  idx %= totalSize();

  return data[idx];
}
*/
