#pragma once

#include "types.h"

//#define USE_SYSTEM_RANDOM_GENERATOR
#define USE_MY_RANDOM_GENERATOR


//#ifdef __cplusplus
//extern "C" {
//#endif

#define min2(a,b) ((a) < (b) ? (a) : (b))
#define max2(a,b) ((a) > (b) ? (a) : (b))

#define B2STR(b) ((b) ? ("TRUE") : ("FALSE"))
#define B2INT(b) ((b) ? 1 : 0)


// convert value to little-endian (16-bit)
#define _TO_LITTLE_ENDIAN(val)                    ((((u16)(val & 0xff)) << 8) | (u16)(val >> 8))
#define _WORD_AS_2_BYTES_IN_LITTLE_ENDIAN(val)    val >> 8, val & 0xFF
/*#define __LEu16(addr)                                      \
    ( ( (((u16)(*(((u8 *)(addr)) + 1)))      ) | \
        (((u16)(*(((u8 *)(addr)) + 0))) << 8U) ) )
*/

#define __SWAP(t, a, b) { t s; s = a; a = b; b = s; }

// resulting integer width given as t, e.g. __FROUND(u16, -1.3)
#define __FROUND(t, x) ((x) < 0.0f ? -((t)((-(x)) + 0.5f)) : (t)((x) + 0.5f))
#define __FABS(v) ((v) < 0.0f ? -(v) : (v))


#ifdef USE_SYSTEM_RANDOM_GENERATOR
u16 getRandWord( u16 to );
#endif

#ifdef USE_MY_RANDOM_GENERATOR
u16 getRandWord( u16 to );
u16 getRandU16( u16 from, u16 to );
u32 getRandU32_fromU16_withRatio( u32 from, u32 to, u32 ratio );
#endif

i32 interpolate( i32 x, i32 x0, i32 x1, i32 to0, i32 to1 );

//template <typename T>
void sortArr( u16 * arr, u8 count );

void incIndex( u16 & idx, u16 arr_size );
/*
void constrain_lo     ( i16 & value, i16 from );
void constrain_hi     ( i16 & value, i16 to );
void constrain        ( i16 & value, i16 from, i16 to );

void constrain_lo_u   ( u16 & value, u16 from );
void constrain_hi_u   ( u16 & value, u16 to );
void constrain_u      ( u16 & value, u16 from, u16 to );

void constrain_lo_32  ( i32 & value, i32 from );
void constrain_hi_32  ( i32 & value, i32 to );
void constrain_32     ( i32 & value, i32 from, i32 to );

void constrain_lo_u32 ( u32 & value, u32 from );
void constrain_hi_u32 ( u32 & value, u32 to );
void constrain_u32    ( u32 & value, u32 from, u32 to );

void constrain_lo_float ( float & value, float from );
void constrain_hi_float ( float & value, float to );
void constrain_float    ( float & value, float from, float to );
*/

int charToInt( char c, int radix );
char intToChar( u8 k, int radix );

