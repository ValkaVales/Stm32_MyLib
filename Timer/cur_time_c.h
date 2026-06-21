#pragma once

extern volatile uint32_t  cur_millisecond;


void initUsTimer( TIM_TypeDef * htim );

static inline void incMillisecondOnInterrupt()
{
  ++cur_millisecond;
}


