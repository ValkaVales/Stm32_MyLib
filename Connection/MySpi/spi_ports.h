#pragma once

#include "main.h"
#include "Common/types.h"
#include "Config/the_lib_config.hpp"


#ifdef USE_SPI

class SpiPorts
{
private:
  GPIO_TypeDef *data_command_port;
  u16           data_command_pin;

  GPIO_TypeDef *reset_port;
  u16           reset_pin;

  GPIO_TypeDef *chip_select_port;
  u16           chip_select_pin;

#ifdef USE_TOUCH
  GPIO_TypeDef *touch_select_port;
  u16           touch_select_pin;
#endif

  GPIO_TypeDef *back_light_port;
  u16           back_light_pin;

  bool touch_support;
  bool back_light_support;

public:
  SpiPorts(
      GPIO_TypeDef * data_command_port, u16 data_command_pin,
      GPIO_TypeDef * reset_port       , u16 reset_pin,
      GPIO_TypeDef * chip_select_port , u16 chip_select_pin,
#ifdef USE_TOUCH
      GPIO_TypeDef * touch_select_port, u16 touch_select_pin,
#endif

      GPIO_TypeDef * back_light_port  = NULL, u16 back_light_pin = 0
      );

  ~SpiPorts();

  inline bool hasTouch     () const { return touch_support; }
  inline bool hasBackLight () const { return back_light_support; }

  void disableTouchSupport() { touch_support = false; }
  //void enableTouchSupport() { touch_support = true; }

  inline void setCommandMode() { HAL_GPIO_WritePin( data_command_port, data_command_pin, GPIO_PIN_RESET ); }
  inline void setDataMode   () { HAL_GPIO_WritePin( data_command_port, data_command_pin, GPIO_PIN_SET   ); }

  void resetOn();
  void resetOff();

  // Chip Select
  inline void chipSelect  () { HAL_GPIO_WritePin( chip_select_port, chip_select_pin, GPIO_PIN_RESET ); }
  inline void chipRelease () { HAL_GPIO_WritePin( chip_select_port, chip_select_pin, GPIO_PIN_SET   ); }

#ifdef USE_TOUCH
  void selectTouch ();
  void releaseTouch();
#endif

  void backLightOn();
  void backLightOff();

private:
  static bool isValid( GPIO_TypeDef * port, u16 pin );
};

#endif // USE_SPI
