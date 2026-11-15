#pragma once

#include <zygo/core/types.h>
#include "main.h"
#include "Config/compiler_optimization_config.h"

using namespace zygo;


#ifdef DEBUG
#define errorIfCondition(condition) \
  if ( condition ) \
  { \
    logErr( "%s:%d  (%s)   %s", __FILE__, __LINE__, __func__, #condition ); \
    return; \
  }

#define MyAssert(condition) \
  if ( !(condition) ) \
  { \
    logErr( "%s:%d  (%s)   NOT TRUE: %s", __FILE__, __LINE__, __func__, #condition ); \
    return; \
  }

#define MyAssertRet(condition) \
  if ( !(condition) ) \
  { \
    logErr( "%s:%d  (%s)   NOT TRUE: %s", __FILE__, __LINE__, __func__, #condition ); \
    return 0; \
  }

#define MyAssertRet2(condition, value_to_return) \
  if ( !(condition) ) \
  { \
    logErr( "%s:%d  (%s)   NOT TRUE: %s", __FILE__, __LINE__, __func__, #condition ); \
    return value_to_return; \
  }
#else
#define errorIfCondition(condition)
#define MyAssert(condition)
#define MyAssertRet(condition)
#define MyAssertRet2(condition, value_to_return)
#endif


void initDbg( UART_HandleTypeDef * huart );
// Active DMA logger baud rate, or zero when disabled/blocking. Read-only.
u32 dbgDmaBaudRate();

void logg       ( const char * s, ... );
void logErr     ( const char * s, ... );

// Error hook: every logErr() / logErrC() message (formatted, without the "ERROR: " prefix and without the line break) is also
// handed to this function - e.g. to show the errors on a screen. One hook; nullptr removes it.
// It is called from whatever context logged the error, INTERRUPTS INCLUDED: it must only copy the text somewhere
// (no drawing, no waiting, no logErr() of its own). The pointer is valid only during the call.
#define DBG_HAS_ERROR_HOOK
typedef void (*LogErrorHook)( char const * msg );
void setLogErrorHook( LogErrorHook hook );
//void logRelease ( const char * s, ... );
void logBuf     ( const char * buf, u16 len );

// logC() / logErrC() / logPanic() - the C-callable side
#include "dbg_c.h"
