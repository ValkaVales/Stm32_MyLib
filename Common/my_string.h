#pragma once

#include "types.h"

const u16 MAX_STR_LEN = 16 * 1024; // it can be 32 * 1024 or even 64 * 1024


u16 my_strlen( char const * s, u16 max_len = MAX_STR_LEN );
//u16 my_strnlen( char const * s1, u16 len );
i16 my_strncmp( char const * s1, char const * s2, u16 len );
void my_strncpy( char * s1, char const * s2, u16 len );
void my_strncat( char * s1, u16 len, char const * s2, u16 len2 );

