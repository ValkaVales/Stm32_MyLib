#include "hcsr04.h"

#ifdef USE_HCSR04


HcSr04::HcSr04()
{
}

HcSr04::~HcSr04()
{
}


// HC-SR04 consists of ultrasonic transmitter, receiver, and control circuits.
// When triggered it sends out a series of 40KHz ultrasonic pulses and receives echo from an object.
// The distance between the unit and the object is calculated by measuring the traveling time of sound and output it as the width of a TTL pulse.
//
// Warning: HC-SR04 operates at +5V ***

static void ECHO_EXTI_IRQHandler()
{
  static ui32 timing_start;
  ui32 timing_stop;

  if ( digitalIn( GPIOB, sonarHardware->echo_pin ) != 0 )
  {
    timing_start = micros();
  } else
  {
    timing_stop = micros();

    if ( timing_stop > timing_start )
      measurement = timing_stop - timing_start;
  }

  EXTI_ClearITPendingBit( sonarHardware->exti_line );
}

void EXTI0_IRQHandler()
{
  ECHO_EXTI_IRQHandler();
}

void EXTI1_IRQHandler()
{
  ECHO_EXTI_IRQHandler();
}

void EXTI9_5_IRQHandler()
{
  ECHO_EXTI_IRQHandler();
}


void HcSr04::init( sonarHardware_t const *initialSonarHardware, sonarRange_t *sonarRange )
{
  sonarHardware = initialSonarHardware;

  sonarRange->maxRangeCm                        = HCSR04_MAX_RANGE_CM;
  sonarRange->detectionConeDeciDegrees          = HCSR04_DETECTION_CONE_DECIDEGREES;
  sonarRange->detectionConeExtendedDeciDegrees  = HCSR04_DETECTION_CONE_EXTENDED_DECIDEGREES;

  gpio_config_t gpio;
  EXTI_InitTypeDef EXTIInit;

#ifdef STM32F10X
  // enable AFIO for EXTI support
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
#endif

#ifdef STM32F303xC
  RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOB, ENABLE);

  // Enable SYSCFG clock otherwise the EXTI irq handlers are not called
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE);
#endif

  // trigger pin
  gpio.pin    = sonarHardware->trigger_pin;
  gpio.mode   = Mode_Out_PP;
  gpio.speed  = Speed_2MHz;

  gpioInit( GPIOB, &gpio );

  // echo pin
  gpio.pin  = sonarHardware->echo_pin;
  gpio.mode = Mode_IN_FLOATING;

  gpioInit( GPIOB, &gpio );

  //
#ifdef STM32F10X
  // setup external interrupt on echo pin
  gpioExtiLineConfig( GPIO_PortSourceGPIOB, sonarHardware->exti_pin_source );
#endif

#ifdef STM32F303xC
  gpioExtiLineConfig( EXTI_PortSourceGPIOB, sonarHardware->exti_pin_source );
#endif

  //
  EXTI_ClearITPendingBit( sonarHardware->exti_line );

  EXTIInit.EXTI_Line    = sonarHardware->exti_line;
  EXTIInit.EXTI_Mode    = EXTI_Mode_Interrupt;
  EXTIInit.EXTI_Trigger = EXTI_Trigger_Rising_Falling;
  EXTIInit.EXTI_LineCmd = ENABLE;

  EXTI_Init( &EXTIInit );

  //
  NVIC_InitTypeDef NVIC_InitStructure;

  NVIC_InitStructure.NVIC_IRQChannel                    = sonarHardware->exti_irqn;
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority  = NVIC_PRIORITY_BASE(NVIC_PRIO_SONAR_ECHO);
  NVIC_InitStructure.NVIC_IRQChannelSubPriority         = NVIC_PRIORITY_SUB(NVIC_PRIO_SONAR_ECHO);
  NVIC_InitStructure.NVIC_IRQChannelCmd                 = ENABLE;

  NVIC_Init( &NVIC_InitStructure );

  //
  lastMeasurementAt = millis() - 60; // force 1st measurement in HcSr04::get_distance()
}

// measurement reading is done asynchronously, using interrupt
void HcSr04::startReading()
{
  ui32 now = millis();

  if ( now < lastMeasurementAt + 60 )
  {
    // the repeat interval of trig signal should be greater than 60ms
    // to avoid interference between connective measurements.
    return;
  }

  lastMeasurementAt = now;

  digitalHi( GPIOB, sonarHardware->trigger_pin );

  // The width of trigger signal must be greater than 10us
  delayMicroseconds( 11 );

  digitalLo( GPIOB, sonarHardware->trigger_pin );
}


//Get the distance that was measured by the last pulse, in centimeters.

i32 HcSr04::getDistance()
{
  // The speed of sound is 340 m/s or approx. 29 microseconds per centimeter.
  // The ping travels out and back, so to find the distance of the
  // object we take half of the distance traveled.
  //
  // 340 m/s = 0.034 cm/microsecond = 29.41176471 *2 = 58.82352941 rounded to 59
  i32 distance = measurement / 59;

  // this sonar range is up to 4meter , but 3meter is the safe working range (+tilted and roll)
  if ( distance > HCSR04_MAX_RANGE_CM )
    distance = -1;

  return distance;
}

#endif // USE_HCSR04
