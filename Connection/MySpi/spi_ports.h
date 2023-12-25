#pragma once

#include "Pin/pin.h"
#include "Config/the_lib_config.hpp"


#ifdef USE_SPI

class SpiPorts
{
private:
  Pin pin_data_command;
  Pin pin_reset;
  Pin pin_chip_select;
  Pin pin_back_light;

#ifdef USE_TOUCH
  Pin pin_touch;
#endif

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

  inline void setCommandMode() { pin_data_command.write0(); }
  inline void setDataMode   () { pin_data_command.write1(); }

  inline void resetOn       () { pin_reset.write0(); }
  inline void resetOff      () { pin_reset.write1(); }

  // Chip Select
  inline void chipSelect    () { pin_chip_select.write0(); }
  inline void chipRelease   () { pin_chip_select.write1(); }

#ifdef USE_TOUCH
  inline void selectTouch   () { pin_touch_select.write0(); }
  inline void releaseTouch  () { pin_touch_select.write1(); }
#endif

  inline void backLightOn   () { pin_back_light.write1(); }
  inline void backLightOff  () { pin_back_light.write0(); }
};

#endif // USE_SPI
