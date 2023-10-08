/*
 * DWT_Delay.c
 *
 *  Created on: Jun 22, 2020
 *      Author: Khaled Magdy
 */

#include "DWT_Delay.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 cur_millisecond = 0U;
//u32 ticks_in_us = 0U;
//u32 ticks_in_ms = 0U;

u32 initDelay()
{
  // Disable TRC
  CoreDebug->DEMCR &= ~CoreDebug_DEMCR_TRCENA_Msk; // ~0x01000000;
  // Enable TRC
  CoreDebug->DEMCR |=  CoreDebug_DEMCR_TRCENA_Msk; // 0x01000000;

  // Disable clock cycle counter
  DWT->CTRL &= ~DWT_CTRL_CYCCNTENA_Msk; //~0x00000001;
  // Enable  clock cycle counter
  DWT->CTRL |=  DWT_CTRL_CYCCNTENA_Msk; //0x00000001;

  // Reset the clock cycle counter value
  DWT->CYCCNT = 0;

  // 3 NO OPERATION instructions
  __ASM volatile ("NOP");
  __ASM volatile ("NOP");
  __ASM volatile ("NOP");

  //u32 freq = HAL_RCC_GetHCLKFreq();
  //ticks_in_us = freq / 1000000;
  //ticks_in_ms = freq / 1000;

  // Check if clock cycle counter has started
  if( DWT->CYCCNT )
     return 0; // clock cycle counter started

  return 1; // clock cycle counter not started
}

#ifdef __cplusplus
} // extern "C"
#endif

