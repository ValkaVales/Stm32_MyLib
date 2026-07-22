#pragma once

#include "main.h"
#include <zygo/core/types.h>

using namespace zygo;


// IMPORTANT: call initCycleCounter() before use of DeltaTimer
class DeltaTimer
{
private:
  u32 prev_cycles;

public:
  DeltaTimer()
    : prev_cycles( DWT->CYCCNT )
  {
  }

  u32 elapsedCycles() const
  {
    return DWT->CYCCNT - prev_cycles;
  }

  Real elapsedSec() const
  {
    return Real( elapsedCycles() ) / Real( SystemCoreClock );
  }

  Real restartSec()
  {
    const u32 current_cycles = DWT->CYCCNT;
    const u32 elapsed_cycles = current_cycles - prev_cycles;

    prev_cycles = current_cycles;

    return Real( elapsed_cycles ) / Real( SystemCoreClock );
  }
};

