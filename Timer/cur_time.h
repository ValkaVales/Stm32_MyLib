#pragma once

#include "main.h"
#include <zygo/core/types.h>

using namespace zygo;


extern "C" volatile u32           cur_millisecond;
extern "C" volatile TIM_TypeDef * tim_us;


static inline volatile u32 curTick()
{
  return DWT->CYCCNT;
}

static inline volatile u32 curMicrosecond()
{
  uint32_t primask = __get_PRIMASK();
  __disable_irq();

  u32 ms  = cur_millisecond;
  u32 cnt = tim_us->CNT;

  // The timer has already overflowed, but the ISR has not yet had time to increment cur_millisecond
  if ( (tim_us->SR & TIM_SR_UIF) != 0u )
  {
    ++ms;
    cnt = tim_us->CNT;
  }

  __set_PRIMASK( primask );

  return ms*1000u + cnt;
}

static inline volatile u32 curMillisecond()
{
  return cur_millisecond;
}

static inline volatile uint8_t timeIsSmaller( u32 t_now, u32 t_start, u32 t_finish )
{
  if ( t_finish >= t_start )
    return t_now < t_finish;

  if ( t_now >= t_start )
    return 0; // false

  return t_now < t_finish;
}

static inline void delayMicro( volatile u32 us )
{
  u32 start = curMicrosecond();
  while ( (u32)(curMicrosecond() - start) < us )
  {
    __NOP();
  }
}

/*
static inline void delayHundredsNano( volatile u32 h_nanos ) // does NOT work properly (because of cache/optimization)
{
  h_nanos *= (SystemCoreClock / 10000000) / 5;
  while ( h_nanos-- )
    ;
}
*/
