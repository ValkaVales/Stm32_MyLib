#pragma once

#include "../../../Common/types.h"
#include "../../../Config/include_config.h"


class SpiPorts
{
private:
  GPIO_TypeDef *data_command_port;
  u16      data_command_pin;

  GPIO_TypeDef *reset_port;
  u16      reset_pin;

  GPIO_TypeDef *tft_select_port;
  u16      tft_select_pin;

  GPIO_TypeDef *touch_select_port;
  u16      touch_select_pin;

  bool touch_support;

public:
  SpiPorts(
      GPIO_TypeDef * data_command_port, u16 data_command_pin,
      GPIO_TypeDef * reset_port,        u16 reset_pin,
      GPIO_TypeDef * tft_select_port,   u16 tft_select_pin,
      GPIO_TypeDef * touch_select_port, u16 touch_select_pin
      );

  ~SpiPorts();

  bool isValid() const;
  void disableTouchSupport() { touch_support = false; }
  //void enableTouchSupport() { touch_support = true; }

  inline void setCommandMode() { HAL_GPIO_WritePin( data_command_port, data_command_pin, GPIO_PIN_RESET ); }
  inline void setDataMode   () { HAL_GPIO_WritePin( data_command_port, data_command_pin, GPIO_PIN_SET   ); }

  void resetOn();
  void resetOff();

  void selectLcd   ();
  void releaseLcd  ();
  void selectTouch ();
  void releaseTouch( bool force );
};
