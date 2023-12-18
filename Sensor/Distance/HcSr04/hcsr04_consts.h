#pragma once


#define SONAR_GPIO    GPIOB

#define HCSR04_MAX_RANGE_CM                         400 // 4m, from HC-SR04 spec sheet
#define HCSR04_DETECTION_CONE_DECIDEGREES           300 // recommended cone angle: 30 degrees, from HC-SR04 spec sheet
#define HCSR04_DETECTION_CONE_EXTENDED_DECIDEGREES  450 // in practice 45 degrees seems to work well

