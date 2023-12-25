#include "spi_ports.h"
#include "Dbg/dbg.h"


#ifdef USE_SPI

SpiPorts::SpiPorts(
    GPIO_TypeDef * data_command_port, u16 data_command_pin,
    GPIO_TypeDef * reset_port       , u16 reset_pin,
    GPIO_TypeDef * chip_select_port , u16 chip_select_pin,
#ifdef USE_TOUCH
    GPIO_TypeDef * touch_select_port, u16 touch_select_pin,
#endif
    GPIO_TypeDef * back_light_port  , u16 back_light_pin
    )

  : pin_data_command_port ( data_command_port, data_command_pin )
  , pin_reset             ( reset_port       , reset_pin        )
  , pin_chip_select_port  ( chip_select_port , chip_select_pin  )
  , pin_back_light_port   ( back_light_port  , back_light_pin   )

#ifdef USE_TOUCH
  , pin_touch_select_port ( touch_select_port, touch_select_pin )
#endif
{
  MyAssert( pin_reset       .isValid() );
  MyAssert( pin_chip_select .isValid() );
  //MyAssert( pin_data_command.isValid() );

  back_light_support  = isValid( back_light_port, back_light_pin );

#ifdef USE_TOUCH
  touch_support       = isValid( touch_select_port, touch_select_pin );
#endif
}

SpiPorts::~SpiPorts()
{
}

#endif // USE_SPI
