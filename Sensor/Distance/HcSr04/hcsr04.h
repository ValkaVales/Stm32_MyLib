#pragma once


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

