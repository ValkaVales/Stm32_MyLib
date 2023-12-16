#include "dbg.h"
#include <stdio.h>
#include <string.h>
#include "Config/the_lib_config.hpp"

const u16 MAX_STR_LEN = 1024;

#ifdef USE_UART_LOGS

Dbg * dbg = NULL;

void initDbg( UART_HandleTypeDef * huart )
{
  dbg = new Dbg( huart );
}

// the same as printf, but with line-break
void logg( char const * s0, ... )
{
  __builtin_va_list args;
  __builtin_va_start( args, s0 );

  char s[MAX_STR_LEN];

  // use sprintf to format our string
  vsnprintf( s, MAX_STR_LEN, s0, args );

  __builtin_va_end( args );

  //
  //g_logger_spinlock->acquire();

  dbg->trace( s );
  dbg->trace( "\r\n" );

  //g_logger_spinlock->release();
}

void logErr( char const * s0, ... )
{
  __builtin_va_list args;
  __builtin_va_start( args, s0 );

  char s[MAX_STR_LEN];

  // use sprintf to format our string
  vsnprintf( s, MAX_STR_LEN, s0, args );

  __builtin_va_end( args );

  //
  //g_logger_spinlock->acquire();

  dbg->trace( "ERROR: " );
  dbg->trace( s );
  dbg->trace( "\r\n" );

  //g_logger_spinlock->release();
}


Dbg::Dbg( UART_HandleTypeDef * huart )
  : huart ( huart )
{
}

Dbg::~Dbg()
{
}

void Dbg::trace( const char * s )
{
  const u32 timeout = 10000;
  HAL_UART_Transmit( huart, (const u8 *)s, strlen(s), timeout );
}

#else // USE_UART_LOGS

void initDbg( UART_HandleTypeDef * huart )
{
  //HAL_UART_Transmit( huart, (const uint8_t *)"AAA\r\n", 5, 1000 );
}

void logg( char const * s0, ... )
{}

void logErr( char const * s0, ... )
{}

void Dbg::trace( const char * s )
{}

#endif // USE_UART_LOGS
