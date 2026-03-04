#pragma once

extern volatile uint32_t  cur_millisecond;
//extern volatile uint32_t  prev_microsecond;


void initUsTimer( TIM_TypeDef * htim );

static inline void incMillisecondOnInterrupt()
{
  ++cur_millisecond;
}


