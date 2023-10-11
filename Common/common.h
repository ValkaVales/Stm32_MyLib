#pragma once

#include "types.h"

//#ifdef __cplusplus
//extern "C" {
//#endif

#define min2(a,b) ((a) < (b) ? (a) : (b))
#define max2(a,b) ((a) > (b) ? (a) : (b))

#define B2STR(b) ((b) ? ("TRUE") : ("FALSE"))


#define __MSBYTEu16(u) (u8)(((u16)(u) >> 8U) & 0xFF)
#define __LSBYTEu16(u) (u8)(((u16)(u)      ) & 0xFF)

// convert value at addr to little-endian (16-bit)
#define __LEu16(addr)                                      \
    ( ( (((u16)(*(((u8 *)(addr)) + 1)))      ) | \
        (((u16)(*(((u8 *)(addr)) + 0))) << 8U) ) )

// convert value at addr to little-endian (32-bit)
#define __LEu32(addr)                                       \
    ( ( (((u32)(*(((u8 *)(addr)) + 3)))       ) | \
        (((u32)(*(((u8 *)(addr)) + 2))) <<  8U) | \
        (((u32)(*(((u8 *)(addr)) + 1))) << 16U) | \
        (((u32)(*(((u8 *)(addr)) + 0))) << 24U) ) )

#define __SWAP(t, a, b) { t s; s = a; a = b; b = s; }

// resulting integer width given as t, e.g. __FROUND(u16, -1.3)
#define __FROUND(t, x) ((x) < 0.0F ? -((t)((-(x)) + 0.5F)) : (t)((x) + 0.5F))
#define __FABS(v) ((v) < 0.0F ? -(v) : (v))


#ifdef USE_RANDOM_GENERATOR
u16 getRandWord( u16 to );
#endif

i32 interpolate( i32 x, i32 x0, i32 x1, i32 to0, i32 to1 );

//template <typename T>
void sortArr( u16 * arr, u8 count );

void incIndex( u16 & idx, u16 arr_size );

void constrain_lo     ( i16 & value, i16 from );
void constrain_hi     ( i16 & value, i16 to );
void constrain        ( i16 & value, i16 from, i16 to );

void constrain_lo_u   ( u16 & value, u16 from );
void constrain_hi_u   ( u16 & value, u16 to );
void constrain_u      ( u16 & value, u16 from, u16 to );

void constrain_lo_32  ( i32 & value, i32 from );
void constrain_hi_32  ( i32 & value, i16 to );
void constrain_32     ( i32 & value, i32 from, i32 to );

void constrain_lo_u32 ( u32 & value, u32 from );
void constrain_hi_u32 ( u32 & value, u16 to );
void constrain_u32    ( u32 & value, u32 from, u32 to );

