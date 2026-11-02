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
//void logRelease ( const char * s, ... );
void logBuf     ( const char * buf, u16 len );

// logC() / logErrC() / logPanic() - the C-callable side
#include "dbg_c.h"
