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

class Dbg
{
private:
  UART_HandleTypeDef * huart;

public:
  Dbg( UART_HandleTypeDef * huart );
  ~Dbg();

  void trace( const char * s );
};


void initDbg( UART_HandleTypeDef * huart );

void logg       ( const char * s, ... );
void logErr     ( const char * s, ... );
//void logRelease ( const char * s, ... );
void logBuf     ( const char * buf, u16 len );

// Fault handlers / fatal stops: halts the log DMA, flushes the queue blocking, then prints s.
// Also callable from C - declare it there as  void logPanic( const char * s );
extern "C" void logPanic( const char * s );

