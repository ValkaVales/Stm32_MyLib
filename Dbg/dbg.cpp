#include "dbg.h"
#include <zygo/core/str.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "Config/the_lib_config.hpp"

const u16 MAX_LOG_STR_LEN = 1024;

// See dbg.h. Written once at start-up and read from any context: a pointer-sized store is atomic on Cortex-M.
static volatile LogErrorHook log_error_hook = NULL;

void setLogErrorHook( LogErrorHook hook )
{
  log_error_hook = hook;
}

#ifdef USE_UART_LOGS

// ============================================================================================
// Logs go through a ring buffer and leave over DMA.
//
// logg() only formats the line and copies it into the ring - it never waits for the UART.
// At 115200 baud one character takes ~87 us, so a 250-character block used to stall the
// main cycle for ~22 ms ("Main Cycle, too big DT: 23885").
//
// When the ring is full, whole lines are dropped (never half a line) and counted.
// The count is reported as "[log: N bytes dropped]" as soon as there is room again.
//
// The ring must be readable by DMA1, i.e. NOT in DTCM (0x20000000...0x2001FFFF).
// initDbg() checks the address and falls back to blocking output if DMA cannot reach it.
// If your linker script puts .bss into DTCM, give the ring a section in RAM_D1/RAM_D2, e.g.
//   #define LOG_RING_SECTION __attribute__((section(".ram_d2_dma")))
// (the section must exist in the .ld file).
//
// D-cache is on, so every chunk is cleaned from the cache before the DMA starts reading it.
// ============================================================================================

#ifndef LOG_RING_SECTION
#define LOG_RING_SECTION
#endif

static const u32 LOG_RING_SIZE = 16384; // must be a power of two; ~1.4 s of text at 115200 baud

LOG_RING_SECTION __attribute__((aligned(32))) static char log_ring[LOG_RING_SIZE];

static UART_HandleTypeDef * log_huart   = NULL;
static bool                 log_use_dma = false;

// Free-running byte counters: used = head - tail, position = counter & (LOG_RING_SIZE - 1).
static volatile u32 ring_head = 0; // bytes ever queued
static volatile u32 ring_tail = 0; // bytes ever sent (advanced when a DMA chunk completes)
static volatile u32 dma_len   = 0; // bytes of the DMA transfer in flight, 0 = DMA idle
static volatile u32 dropped   = 0; // bytes thrown away since the last report


static bool isDmaReachable( const void * p )
{
  const u32 a = (u32)p;
  return a >= 0x24000000u && a < 0x40000000u; // AXI SRAM, SRAM1..3, SRAM4; not ITCM, DTCM or flash
}

static void cleanDCache( const void * p, u32 len )
{
  const u32 start = (u32)p & ~31u;
  const u32 end   = ((u32)p + len + 31u) & ~31u;
  SCB_CleanDCache_by_Addr( (uint32_t *)start, (int32_t)(end - start) );
}

// Starts the next chunk if the DMA is idle. Call with interrupts disabled.
static void kickDmaLocked()
{
  if ( dma_len != 0 )
    return;

  const u32 used = ring_head - ring_tail;
  if ( used == 0 )
    return;

  // One contiguous piece up to the physical end of the ring; the wrapped rest goes next time.
  const u32 start = ring_tail & (LOG_RING_SIZE - 1);
  u32 len = LOG_RING_SIZE - start;
  if ( len > used )
    len = used;

  cleanDCache( &log_ring[start], len );

  if ( HAL_UART_Transmit_DMA( log_huart, (const uint8_t *)&log_ring[start], (uint16_t)len ) == HAL_OK )
    dma_len = len;
  // Otherwise the data simply stays queued: the next line or the next completion retries.
}

// Copies n bytes behind head, wrapping around. Call with interrupts disabled and enough room.
static void copyInLocked( const char * s, u32 n )
{
  const u32 start = ring_head & (LOG_RING_SIZE - 1);
  const u32 first = (n < LOG_RING_SIZE - start) ? n : (LOG_RING_SIZE - start);

  memcpy( &log_ring[start], s, first );
  memcpy( &log_ring[0], s + first, n - first );

  ring_head += n;
}

// Queues one complete line. Never waits, safe from any context.
static void pushLine( const char * s, u32 n )
{
  if ( log_huart == NULL || n == 0 )
    return;

  if ( !log_use_dma )
  {
    HAL_UART_Transmit( log_huart, (const uint8_t *)s, (uint16_t)n, 10000 );
    return;
  }

  const uint32_t primask = __get_PRIMASK();
  __disable_irq();

  u32 free_bytes = LOG_RING_SIZE - (ring_head - ring_tail);

  // Report a gap before the first line that fits after it, so the reader sees where text is missing.
  if ( dropped != 0 )
  {
    char note[48];
    const int k = snprintf( note, sizeof(note), "[log: %lu bytes dropped]\r\n", (unsigned long)dropped );

    if ( k > 0 && (u32)k + n <= free_bytes )
    {
      copyInLocked( note, (u32)k );
      free_bytes -= (u32)k;
      dropped = 0;
    }
  }

  if ( dropped == 0 && n <= free_bytes )
    copyInLocked( s, n );
  else
    dropped += n;

  kickDmaLocked();

  __set_PRIMASK( primask );
}

static void logFormatted( const char * prefix, const char * fmt, va_list args, bool is_error = false )
{
  char s[MAX_LOG_STR_LEN];
  int n = 0;

  if ( prefix != NULL )
  {
    n = (int)strlen( prefix );
    memcpy( s, prefix, n );
  }

  // Leave room for "\r\n"; a too long line is cut, not lost.
  const int room = (int)MAX_LOG_STR_LEN - n - 2;
  int k = vsnprintf( s + n, room, fmt, args );
  if ( k < 0 )
    k = 0;
  if ( k > room - 1 )
    k = room - 1;

  // The message itself, zero-terminated - before the line break goes over the terminator.
  if ( is_error )
  {
    s[n + k] = '\0'; // vsnprintf() has done it already, unless it failed
    const LogErrorHook hook = log_error_hook;
    if ( hook != NULL )
      hook( s + n );
  }

  n += k;
  s[n++] = '\r';
  s[n++] = '\n';

  pushLine( s, (u32)n );
}


// --------------------------------------------------------------------------------- public API

void initDbg( UART_HandleTypeDef * huart )
{
  log_huart = huart;

  const bool dma_linked = (huart->hdmatx != NULL);
  const bool reachable  = isDmaReachable( log_ring );

  log_use_dma = dma_linked && reachable;

  if ( !log_use_dma )
  {
    char s[200];
    const int n = snprintf( s, sizeof(s), "WARNING: UART logs stay BLOCKING - %s\r\n",
        !dma_linked
          ? "no TX DMA is linked to the UART (CubeMX: UART4 -> DMA Settings -> Add UART4_TX)"
          : "the log ring is in DTCM, DMA1 cannot read it (see LOG_RING_SECTION in dbg.cpp)" );

    HAL_UART_Transmit( huart, (const uint8_t *)s, (uint16_t)n, 1000 );
    return;
  }

  logg( "logs: DMA, ring %lu bytes at 0x%08lX", (unsigned long)LOG_RING_SIZE, (unsigned long)(u32)log_ring );
}

u32 dbgDmaBaudRate()
{
  return log_use_dma && log_huart != NULL ? log_huart->Init.BaudRate : 0;
}

// the same as printf, but with line-break
void logg( char const * s0, ... )
{
  va_list args;
  va_start( args, s0 );
  logFormatted( NULL, s0, args );
  va_end( args );
}

void logErr( char const * s0, ... )
{
  va_list args;
  va_start( args, s0 );
  logFormatted( "ERROR: ", s0, args, true );
  va_end( args );
}

// C versions (see dbg_c.h): identical output, but callable from main.c and other C files
extern "C" void logC( char const * s0, ... )
{
  va_list args;
  va_start( args, s0 );
  logFormatted( NULL, s0, args );
  va_end( args );
}

extern "C" void logErrC( char const * s0, ... )
{
  va_list args;
  va_start( args, s0 );
  logFormatted( "ERROR: ", s0, args, true );
  va_end( args );
}

void logBuf( const char * buf0, u16 len )
{
  char * buf2 = new char[len + 2];

  u16 i;
  for ( i = 0; i < len; ++i )
  {
    char c = buf0[i];
    buf2[i] = isAnyVisualSymbol( c ) ? c : '_';
  }

  buf2[i++] = '\r';
  buf2[i++] = '\n';

  pushLine( buf2, i );

  delete[] buf2;
}

extern "C" void logC_simple( const char * s, int len )
{
  pushLine( s, (u32)len );
}

// For fault handlers and anything else that is about to stop for good: halts the DMA and pushes
// whatever is still queued out the slow way, then the message itself, so the last lines before
// a crash are not lost. Leaves interrupts disabled.
extern "C" void logPanic( const char * s )
{
  __disable_irq();

  if ( log_huart == NULL )
    return;

  u32 from = ring_tail;

  if ( log_use_dma && dma_len != 0 )
  {
    CLEAR_BIT( log_huart->Instance->CR3, USART_CR3_DMAT );
    const u32 left = __HAL_DMA_GET_COUNTER( log_huart->hdmatx );
    __HAL_DMA_DISABLE( log_huart->hdmatx );
    from += dma_len - left;
  }

  log_huart->gState = HAL_UART_STATE_READY;

  while ( from != ring_head )
  {
    const u32 start = from & (LOG_RING_SIZE - 1);
    u32 len = LOG_RING_SIZE - start;
    if ( len > ring_head - from )
      len = ring_head - from;

    HAL_UART_Transmit( log_huart, (const uint8_t *)&log_ring[start], (uint16_t)len, 1000 );
    from += len;
  }

  if ( s != NULL )
  {
    HAL_UART_Transmit( log_huart, (const uint8_t *)s, (uint16_t)strlen(s), 1000 );
    HAL_UART_Transmit( log_huart, (const uint8_t *)"\r\n", 2, 1000 );
  }
}


// ------------------------------------------------------------------------- HAL callbacks
// HAL calls these from the UART4 interrupt once the last byte of a chunk has left the shifter.
// Nothing else in the project defines them; if something later needs them for another UART,
// keep the huart check and dispatch from here.

extern "C" void HAL_UART_TxCpltCallback( UART_HandleTypeDef * huart )
{
  if ( huart != log_huart )
    return;

  const uint32_t primask = __get_PRIMASK();
  __disable_irq();

  ring_tail += dma_len;
  dma_len = 0;
  kickDmaLocked();

  __set_PRIMASK( primask );
}

extern "C" void HAL_UART_ErrorCallback( UART_HandleTypeDef * huart )
{
  if ( huart != log_huart )
    return;

  // The chunk in flight is lost - skip it and carry on with the rest.
  const uint32_t primask = __get_PRIMASK();
  __disable_irq();

  ring_tail += dma_len;
  dma_len = 0;
  kickDmaLocked();

  __set_PRIMASK( primask );
}

#else // USE_UART_LOGS

u32 dbgDmaBaudRate() { return 0; }

void initDbg( UART_HandleTypeDef * huart )
{
  //HAL_UART_Transmit( huart, (const uint8_t *)"AAA\r\n", 5, 1000 );
}

void logg( char const * s0, ... )
{}

// No UART, but the error hook (the screen) still gets the message.
static void errorToHook( const char * fmt, va_list args )
{
  const LogErrorHook hook = log_error_hook;
  if ( hook == NULL )
    return;

  char s[160];
  vsnprintf( s, sizeof(s), fmt, args );
  hook( s );
}

void logErr( char const * s0, ... )
{
  va_list args;
  va_start( args, s0 );
  errorToHook( s0, args );
  va_end( args );
}

void logBuf( const char * buf, u16 len )
{}

extern "C" void logC( char const * s0, ... )
{}

extern "C" void logErrC( char const * s0, ... )
{
  va_list args;
  va_start( args, s0 );
  errorToHook( s0, args );
  va_end( args );
}

extern "C" void logPanic( const char * s )
{}

void Dbg::trace( const char * s )
{}

#endif // USE_UART_LOGS
