#pragma once

#include "../../Common/types.h"
#include "../../Config/include_config.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 initDelay();

extern u32 cur_millisecond;
extern u32 ticks_in_us;
extern u32 ticks_in_ms;
extern TIM_HandleTypeDef htim2;

__STATIC_INLINE void incMillisecondOnInterrupt()
{
  ++cur_millisecond;
}

__STATIC_INLINE volatile u32 curTick()
{
  return DWT->CYCCNT;
}

__STATIC_INLINE volatile u32 curMicrosecond()
{
  return cur_millisecond * 1000 + htim2.Instance->CNT; // DWT->CYCCNT / ticks_in_us;
}

__STATIC_INLINE volatile u32 curMillisecond()
{
  return cur_millisecond; // DWT->CYCCNT / ticks_in_ms;
}

__STATIC_INLINE volatile uint8_t timeIsSmaller( u32 t_now, u32 t_start, u32 t_finish )
{
  if ( t_finish >= t_start )
    return t_now < t_finish;

  if ( t_now >= t_start )
    return 0; // false

  return t_now < t_finish;
}

__STATIC_INLINE void delayMicro( volatile u32 micros )
{
  micros *= (SystemCoreClock / 1000000) / 5;
  while ( micros-- )
    ;
}

// This Function Provides Delay In Microseconds Using DWT
__STATIC_INLINE void delayMicroseconds( volatile u32 au32_microseconds )
{
  u32 au32_initial_ticks = DWT->CYCCNT;
  u32 au32_ticks = (HAL_RCC_GetHCLKFreq() / 1000000);
  au32_microseconds *= au32_ticks;

  while ((DWT->CYCCNT - au32_initial_ticks) < au32_microseconds-au32_ticks);
}

// This Function Provides Delay In Milliseconds Using DWT
__STATIC_INLINE void delayMs( volatile u32 au32_milliseconds )
{
  u32 au32_initial_ticks = DWT->CYCCNT;
  u32 au32_ticks = (HAL_RCC_GetHCLKFreq() / 1000);
  au32_milliseconds *= au32_ticks;

  while ((DWT->CYCCNT - au32_initial_ticks) < au32_milliseconds);
}

#ifdef __cplusplus
} // extern "C"
#endif

