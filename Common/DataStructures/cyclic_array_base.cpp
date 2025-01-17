#include "cyclic_array_base.h"
#include "Dbg/dbg.h"


CyclycArrayBase::CyclycArrayBase( u16 size )
  : total_size  ( size )
  , i1          ( 0 )
  , i2          ( 0 )
  , count       ( 0 )
{
}

void CyclycArrayBase::resetIndices()
{
  i1 = 0;
  i2 = 0;
  count = 0;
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

