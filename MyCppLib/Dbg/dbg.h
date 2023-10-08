#pragma once

#include "../Common/types.h"
#include "../Config/include_config.h"
#include "../Config/compiler_optimization_config.h"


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

void logg   ( const char * s, ... );
void logErr ( const char * s, ... );

