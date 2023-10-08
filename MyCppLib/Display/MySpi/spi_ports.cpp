#include "spi_ports.h"
#include "../../../Dbg/dbg.h"


SpiPorts::SpiPorts(
    GPIO_TypeDef * data_command_port, u16 data_command_pin,
    GPIO_TypeDef * reset_port,        u16 reset_pin,
    GPIO_TypeDef * tft_select_port,   u16 tft_select_pin,
    GPIO_TypeDef * touch_select_port, u16 touch_select_pin
    )

  : data_command_port    ( data_command_port )
  , data_command_pin     ( data_command_pin )

  , reset_port           ( reset_port )
  , reset_pin            ( reset_pin )

  , tft_select_port      ( tft_select_port )
  , tft_select_pin       ( tft_select_pin )

  , touch_select_port    ( touch_select_port )
  , touch_select_pin     ( touch_select_pin )

  , touch_support ( false )
{
  errorIfCondition( (NULL == reset_port)        || !IS_GPIO_PIN(reset_pin) );
  errorIfCondition( (NULL == tft_select_port)   || !IS_GPIO_PIN(tft_select_pin) );
  errorIfCondition( (NULL == data_command_port) || !IS_GPIO_PIN(data_command_pin) );

  touch_support = isValid();
}

SpiPorts::~SpiPorts()
{
}

bool SpiPorts::isValid() const
{
  return (NULL != touch_select_port)
    && IS_GPIO_PIN( touch_select_pin );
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

void SpiPorts::selectTouch()
{
  if ( !touch_support )
    return;

  HAL_GPIO_WritePin( touch_select_port, touch_select_pin, GPIO_PIN_RESET );
}

void SpiPorts::releaseTouch( bool force )
{
  if ( !touch_support && !force )
    return;

  if ( isValid() )
    HAL_GPIO_WritePin( touch_select_port, touch_select_pin, GPIO_PIN_SET );
}

