#pragma once


typedef struct sonarHardware_s {
  u16 trigger_pin;
  u16 echo_pin;

  u32 exti_line;

  u8 exti_pin_source;

  IRQn_Type exti_irqn;
} sonarHardware_t;

typedef struct sonarRange_s {
  i16 maxRangeCm;

  // these are full detection cone angles, maximum tilt is half of this
  i16 detectionConeDeciDegrees;         // detection cone angle as in HC-SR04 device spec
  i16 detectionConeExtendedDeciDegrees; // device spec is conservative, in practice have slightly larger detection cone
} sonarRange_t;

