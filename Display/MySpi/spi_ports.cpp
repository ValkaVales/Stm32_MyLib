#include "spi_ports.h"
#include "Dbg/dbg.h"


#ifdef USE_SPI

SpiPorts::SpiPorts(
    GPIO_TypeDef * data_command_port, u16 data_command_pin,
    GPIO_TypeDef * reset_port       , u16 reset_pin,
    GPIO_TypeDef * tft_select_port  , u16 tft_select_pin,
#ifdef USE_TOUCH
    GPIO_TypeDef * touch_select_port, u16 touch_select_pin,
#endif
    GPIO_TypeDef * back_light_port  , u16 back_light_pin
    )

  : data_command_port    ( data_command_port )
  , data_command_pin     ( data_command_pin )

  , reset_port           ( reset_port )
  , reset_pin            ( reset_pin )

  , tft_select_port      ( tft_select_port )
  , tft_select_pin       ( tft_select_pin )

#ifdef USE_TOUCH
  , touch_select_port    ( touch_select_port )
  , touch_select_pin     ( touch_select_pin )
#endif

  , back_light_port      ( back_light_port )
  , back_light_pin       ( back_light_pin )

  , touch_support ( false )
{
  errorIfCondition( (NULL == reset_port)        || !IS_GPIO_PIN(reset_pin) );
  errorIfCondition( (NULL == tft_select_port)   || !IS_GPIO_PIN(tft_select_pin) );
  errorIfCondition( (NULL == data_command_port) || !IS_GPIO_PIN(data_command_pin) );

  back_light_support  = isValid( back_light_port, back_light_pin );

#ifdef USE_TOUCH
  touch_support       = isValid( touch_select_port, touch_select_pin );
#endif
}

SpiPorts::~SpiPorts()
{
}

bool SpiPorts::isValid( GPIO_TypeDef * port, u16 pin )
{
  return (NULL != port)
    && IS_GPIO_PIN( pin );
}

void SpiPorts::resetOn()
{
  HAL_GPIO_WritePin( reset_port, reset_pin, GPIO_PIN_RESET );
}
void SpiPorts::resetOff()
{
  HAL_GPIO_WritePin( reset_port, reset_pin, GPIO_PIN_SET );
}

void SpiPorts::selectLcd()
{
  HAL_GPIO_WritePin( tft_select_port, tft_select_pin, GPIO_PIN_RESET );
}

void SpiPorts::releaseLcd()
{
  HAL_GPIO_WritePin( tft_select_port, tft_select_pin, GPIO_PIN_SET );
}

#ifdef USE_TOUCH
void SpiPorts::selectTouch()
{
  if ( !touch_support )
    return;

  HAL_GPIO_WritePin( touch_select_port, touch_select_pin, GPIO_PIN_RESET );
}

void SpiPorts::releaseTouch()
{
  if ( !touch_support )
    return;

  HAL_GPIO_WritePin( touch_select_port, touch_select_pin, GPIO_PIN_SET );
}
#endif // USE_TOUCH

void SpiPorts::backLightOn()
{
  if ( !back_light_support )
    return;

  HAL_GPIO_WritePin( back_light_port, back_light_pin, GPIO_PIN_SET );
}

#endif // USE_SPI
