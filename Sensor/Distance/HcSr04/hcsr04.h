#pragma once

#ifdef USE_HCSR04

#include <zygo/core/types.h>

using namespace zygo;


class HcSr04
{
private:
  volatile i32 measurement = -1;
  ui32 lastMeasurementAt;
  sonarHardware_t const * sonarHardware;

public:
  HcSr04();
  ~HcSr04();

  void init( sonarHardware_t const *initialSonarHardware, sonarRange_t *sonarRange );
  void startReading();
  i32 getDistance();
};

#endif // USE_HCSR04
