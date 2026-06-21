#pragma once

#include "main.h"
#include "Common/types.h"

extern "C" volatile u32           cur_millisecond;
//extern "C" volatile u32           prev_microsecond;
extern "C" volatile TIM_TypeDef * tim_us;


static inline volatile u32 curTick()
{
  return DWT->CYCCNT;
}

static inline volatile u32 curMicrosecond()
{
  u32 ms, cnt;

  uint32_t primask = __get_PRIMASK();
  __disable_irq();

  ms  = cur_millisecond;
  cnt = TIM3->CNT;

  //__enable_irq();
  __set_PRIMASK( primask );

  return ms*1000u + cnt;
/*
  register u32 cur_microsecond = cur_millisecond * 1000 + tim_us->CNT;
  if ( cur_microsecond < prev_microsecond && cur_microsecond + 1000 >= prev_microsecond )
    cur_microsecond = prev_microsecond;

  prev_microsecond = cur_microsecond;
  return cur_microsecond;
*/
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
  //micros *= (SystemCoreClock / 1000000) / 5;
  //while ( micros-- )
  //  ;

  u32 start = curMicrosecond();
  while ( (u32)(curMicrosecond() - start) < us )
  {
    __NOP();
  }
}

static inline void delayHundredsNano( volatile u32 h_nanos )
{
  h_nanos *= (SystemCoreClock / 10000000) / 5;
  while ( h_nanos-- )
    ;
}

