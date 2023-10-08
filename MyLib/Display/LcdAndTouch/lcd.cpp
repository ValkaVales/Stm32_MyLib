#include "lcd.h"
#include "../../../Common/common.h"
#include "../../../Dbg/dbg.h"
#include "../Font/my_font.h"
#include "../MyGraphics/my_graphics.h"


#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wshadow"

LcdAndTouch::LcdAndTouch(
    SPI_HandleTypeDef * spi_hal,
    SpiPorts & spi_ports,

    LcdType lcd_type,
    ScreenOrientation orientation,

    GPIO_TypeDef * touch_irq_port,
    u16 touch_irq_pin,

    bool touch_normalize
    )

  : spi                   ( spi_hal, spi_ports )

  , lcd_type              ( lcd_type )

  , orientation           ( orientation )
  , screen_size           ( calcScreenSize(orientation) )

  , touch_calibration     ( TouchCalibrationType::SCALAR )

  , touch_pressed_begin   ( NULL )
  , touch_pressed_end     ( NULL )
  , touch_move            ( NULL )

  , touch_irq_port        ( touch_irq_port )
  , touch_irq_pin         ( touch_irq_pin )

  , touch_normalize       ( touch_normalize )
  , touch_pressed         ( false )

  , touch_pressed_start_time  ( 0U )
  , touch_released_start_time ( 0U )
{
  errorIfCondition( NULL == spi_hal );

  // we must either NOT support the touch interface, OR we must have valid touch interface parameters
  if ( (NULL == touch_irq_port)
    || !IS_GPIO_PIN( touch_irq_pin )
    )
  {
    spi.disableTouchSupport();
  }

  switch ( lcd_type )
  {
  case ILI9341:
    initIli9341();
    break;

  default:
    logErr( "Unknown lcd_type" );
  }
}

#pragma GCC diagnostic pop


void LcdAndTouch::reset()
{
  spi.resetOn();
  HAL_Delay( 10 );
  spi.resetOff();

  // ensure both slave lines are open
  spi.releaseLcd();
  spi.releaseTouch();
}

void LcdAndTouch::initIli9341()
{
  reset();
  spi.selectLcd();

  // Software Reset
  spi.sendCommand( 0x01 );
  HAL_Delay( 200 );

  // Memory Access Control
  spi.sendCommand( 0x36 );
  {
    u8 data[] = { 0x48 };
    spi.sendDataArray( sizeof( data ), data );
  }

  // Pixel Format
  spi.sendCommand( 0x3A );
  {
    u8 data[] = { 0x55 };
    spi.sendDataArray( sizeof( data ), data );
  }

  // Gamma Curve Selected
  spi.sendCommand( 0x26 );
  {
    u8 data[] = { 0x01 };
    spi.sendDataArray( sizeof( data ), data );
  }

  // Exit Sleep
  spi.sendCommand( 0x11 );
  HAL_Delay( 120 );

  // Turn Display ON
  spi.sendCommand( 0x29 );

  // MADCTL
  spi.sendCommand( 0x36 );
  {
    u8 data[] = { screenRotation(orientation) };
    spi.sendDataArray( sizeof( data ), data );
  }

  //
  spi.releaseLcd();
}

