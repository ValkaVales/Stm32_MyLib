#pragma once

// Logging callable from C (main.c, stm32h7xx_it.c and other CubeMX-generated files).
// Same path as logg() / logErr(): ring buffer + DMA, never waits for the UART, safe from interrupts.
// Lines logged before initApp() -> initDbg() are silently dropped.

#ifdef __cplusplus
extern "C" {
#endif

// printf-style, a line break is added. The format attribute makes GCC check the arguments.
void logC   ( const char * fmt, ... ) __attribute__((format(printf, 1, 2)));
void logErrC( const char * fmt, ... ) __attribute__((format(printf, 1, 2))); // prefixed with "ERROR: "

void logC_simple( const char * s, int len );

// Fault handlers / fatal stops: halts the log DMA, flushes the queue blocking, then prints s.
// Leaves interrupts disabled.
void logPanic( const char * s );

#ifdef __cplusplus
} // extern "C"
#endif
