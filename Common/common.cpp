#include "common.h"
#include "main.h"
#include "my_string.h"
#include "Dbg/dbg.h"


#ifdef USE_SYSTEM_RANDOM_GENERATOR
extern RNG_HandleTypeDef hrng;


u16 getRandWord( u16 to )
{
  u32 rnd;
  HAL_RNG_GenerateRandomNumber( &hrng, &rnd );
  return (u16)(rnd % to);
}
#endif

#ifdef USE_MY_RANDOM_GENERATOR
static u32 last_rnd = 0;

u16 getRandWord( u16 to )
{
  last_rnd = (last_rnd * 100000037 + 5377289);
  last_rnd ^= last_rnd >> 15;
  return (u16)(last_rnd % to);
}

u16 getRandU16( u16 from, u16 to )
{
  return from + getRandWord( to - from );
}

u32 getRandU32_fromU16_withRatio( u32 from, u32 to, u32 ratio )
{
  u32 r = getRandWord( (u16)((to - from) / ratio) );
  return from + r * ratio;
}
#endif

/*
i32 interpolate( i32 x, i32 x0, i32 x1, i32 to0, i32 to1 ) // mapValue
{
  if ( x1 == x0 )
    return 0; // return 0 on divide-by-zero

  return ((x - x0) * (to1 - to0)) / (x1 - x0) + to0;
}
*/

//template <typename T>
void sortArr( u16 * arr, u8 count )
{
  for ( u8 i = 0; i < count - 1; ++i )
  {
    for ( u8 j = i + 1; j < count; ++j )
    {
      if ( arr[i] > arr[j] )
      {
        u16 tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
      }
    }
  }
}

void incIndex( u16 & idx, u16 arr_size )
{
  if ( ++idx >= arr_size )
    idx = 0;
}


int charToInt( char c, int radix )
{
  if ( radix <= 10 )
  {
    MyAssertRet( isDigit( c ) );
    return c - '0';
  }

  if ( isDigit( c ) )
    return c - '0';

  if ( isCharLowCase( c ) )
    return c - 'a' + 10;

  MyAssertRet( isCharUpperCase( c ) );
  return c - 'A' + 10;
}

char intToChar( u8 k, int radix )
{
  MyAssertRet( k < radix );

  if ( k < 10 )
    return k + '0';

  return k - 10 + 'A';
}

