#include "main.h"


volatile uint32_t cur_millisecond = 0ul;
volatile TIM_TypeDef * tim_us = 0ul;


void initUsTimer( TIM_TypeDef * tim )
{
  tim_us = tim;
}

void incCurMillisecondOnInterrupt()
{
  ++cur_millisecond;
}

