#include "common.h"
#include "main.h"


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
#endif

i32 interpolate( i32 x, i32 x0, i32 x1, i32 to0, i32 to1 ) // mapValue
{
  if ( x1 == x0 )
    return 0; // return 0 on divide-by-zero

  return ((x - x0) * (to1 - to0)) / (x1 - x0) + to0;
}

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

/*
//template<typename T>
void constrain_lo( i16 & value, i16 from )
{
  if ( value < from )
    value = from;
}

void constrain_lo_u( u16 & value, u16 from )
{
  if ( value < from )
    value = from;
}

void constrain_lo_32( i32 & value, i32 from )
{
  if ( value < from )
    value = from;
}

void constrain_lo_u32( u32 & value, u32 from )
{
  if ( value < from )
    value = from;
}

void constrain_lo_float( float & value, float from )
{
  if ( value < from )
    value = from;
}

//template<typename T>
void constrain_hi( i16 & value, i16 to )
{
  if ( value > to )
    value = to;
}

void constrain_hi_u( u16 & value, u16 to )
{
  if ( value > to )
    value = to;
}

void constrain_hi_32( i32 & value, i32 to )
{
  if ( value > to )
    value = to;
}

void constrain_hi_u32( u32 & value, u32 to )
{
  if ( value > to )
    value = to;
}

void constrain_hi_float( float & value, float to )
{
  if ( value > to )
    value = to;
}

//template<typename T>
void constrain( i16 & value, i16 from, i16 to )
{
  constrain_lo( value, from );
  constrain_hi( value, to );
}

void constrain_u( u16 & value, u16 from, u16 to )
{
  constrain_lo_u( value, from );
  constrain_hi_u( value, to );
}

void constrain_32( i32 & value, i32 from, i32 to )
{
  constrain_lo_32( value, from );
  constrain_hi_32( value, to );
}

void constrain_u32( u32 & value, u32 from, u32 to )
{
  constrain_lo_u32( value, from );
  constrain_hi_u32( value, to );
}

void constrain_float( float & value, float from, float to )
{
  constrain_lo_float( value, from );
  constrain_hi_float( value, to );
}
*/
