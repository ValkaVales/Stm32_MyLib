#pragma once

extern volatile uint32_t  cur_millisecond;


void initUsTimer( TIM_TypeDef * htim );

static inline void incMillisecondOnInterrupt()
{
  ++cur_millisecond;
}


// Should be called for DeltaTimer
static inline void initCycleCounter()
{
  CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;

  DWT->CYCCNT = 0;
  DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;

  __DSB();
  __ISB();
}

