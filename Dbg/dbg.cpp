#include "dbg.h"
#include <zygo/core/str.h>
#include <stdio.h>
#include <string.h>
#include "Config/the_lib_config.hpp"

#ifdef USE_UART_LOGS
#ifndef USE_UART_DMA

const u16 MAX_LOG_STR_LEN = 1024;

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

  char s[MAX_LOG_STR_LEN];

  // use sprintf to format our string
  vsnprintf( s, MAX_LOG_STR_LEN, s0, args );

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

  char s[MAX_LOG_STR_LEN];

  // use sprintf to format our string
  vsnprintf( s, MAX_LOG_STR_LEN, s0, args );

  __builtin_va_end( args );

  //
  //g_logger_spinlock->acquire();

  dbg->trace( "ERROR: " );
  dbg->trace( s );
  dbg->trace( "\r\n" );

  //g_logger_spinlock->release();
}

void logBuf( const char * buf0, u16 len )
{
  char * buf2 = new char[len + 3];

  u16 i;
  for ( i = 0; i < len; ++i )
  {
    char c = buf0[i];
    if ( isAnyVisualSymbol( c ) )
      buf2[i] = c;
    else
      buf2[i] = '_';
  }

  buf2[i++] = '\r';
  buf2[i++] = '\n';
  buf2[i++] = 0;

  dbg->trace( buf2 );

  delete[] buf2;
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


extern "C" void logPanic( const char * s )
{
  if ( s == NULL )
    return;

  HAL_UART_Transmit( log_huart, (const uint8_t *)s, (uint16_t)strlen(s), 1000 );
  HAL_UART_Transmit( log_huart, (const uint8_t *)"\r\n", 2, 1000 );
}

#endif // USE_UART_DMA

#else // USE_UART_LOGS

void initDbg( UART_HandleTypeDef * huart )
{}

void logg( char const * s0, ... )
{}

void logErr( char const * s0, ... )
{}

void logBuf( const char * buf, u16 len )
{}

void Dbg::trace( const char * s )
{}

extern "C" void logPanic( const char * s )
{}

#endif // USE_UART_LOGS
