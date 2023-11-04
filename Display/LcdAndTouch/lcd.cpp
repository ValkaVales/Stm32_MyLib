#include "lcd.h"
#include "Common/common.h"
#include "Dbg/dbg.h"
#include "../Font/my_font.h"
#include "../MyGraphics/my_graphics.h"
#include "lcd_common_commands.h"


#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wshadow"

#ifdef USE_DISPLAY_SPI
LcdAndTouch::LcdAndTouch(
    SPI_HandleTypeDef * spi_hal,
    SpiPorts & spi_ports,

    LcdType lcd_type,
    ScreenOrientation orientation

#ifdef USE_TOUCH
    , GPIO_TypeDef * touch_irq_port
    , u16 touch_irq_pin

    , bool touch_normalize
#endif
    )

  : spi                   ( spi_hal, spi_ports )

  , lcd_type              ( lcd_type )

  , orientation           ( orientation )
  , screen_size           ( calcScreenSize( lcd_type, orientation ) )

#ifdef USE_TOUCH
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
#endif

  , has_xy_shifts ( false )
  , shift_x       ( 0U )
  , shift_y       ( 0U )
{
  errorIfCondition( NULL == spi_hal );

  // we must either NOT support the touch interface, OR we must have valid touch interface parameters
#ifdef USE_TOUCH
  if ( (NULL == touch_irq_port)
    || !IS_GPIO_PIN( touch_irq_pin )
    )
  {
    spi.disableTouchSupport();
  }
#endif

  switch ( lcd_type )
  {
  // ---------------------------------------------- SPI displays
#ifdef USE_ILI9341
  case LCD_ILI9341_320x240:
    init_Ili9341();
    break;
#endif

#ifdef USE_ILI9488
  case LCD_ILI9488_480x320:
    init_Ili9488();
    break;
#endif

#ifdef USE_ST7735
  case LCD_ST7735_160x128:
    init_St7735();
    break;
#endif

#ifdef USE_ST7789
  case LCD_ST7789_240x240:
  case LCD_ST7789_240x320:
    init_St7789();
    break;
#endif

  default:
    logErr( "LcdAndTouch(SPI)  Unknown lcd_type" );
  }

  spi.backLightOn();
}
#endif // USE_DISPLAY_SPI

#pragma GCC diagnostic pop

#ifdef USE_DISPLAY_I2C
LcdAndTouch::LcdAndTouch(
    I2C_HandleTypeDef * i2c_hal,
    LcdType lcd_type,
    ScreenOrientation orientation
    )
  : i2c                   ( i2c_hal )
  , lcd_type              ( lcd_type )

  , orientation           ( orientation )
  , screen_size           ( calcScreenSize( lcd_type, orientation ) )

#ifdef USE_TOUCH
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
#endif

  , has_xy_shifts ( false )
  , shift_x       ( 0U )
  , shift_y       ( 0U )
{
  errorIfCondition( NULL == i2c_hal );

  switch ( lcd_type )
  {
  // ---------------------------------------------- I2C displays
#ifdef USE_SSD_1306
  case LCD_Ssd1306_128x64:
    init_Ssd1306( 64 );
    break;
#endif

  default:
    logErr( "LcdAndTouch(I2C)  Unknown lcd_type" );
  }
}
#endif // USE_DISPLAY_I2C

#ifdef USE_16BIT_PARALLEL_DISPLAY
LcdAndTouch::LcdAndTouch(
      LcdType lcd_type,
      ScreenOrientation orientation
      )
  : lcd_type              ( lcd_type )

  , orientation           ( orientation )
  , screen_size           ( calcScreenSize( lcd_type, orientation ) )

#ifdef USE_TOUCH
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
#endif

  , has_xy_shifts ( false )
  , shift_x       ( 0U )
  , shift_y       ( 0U )
{
  switch ( lcd_type )
  {
  // ---------------------------------------------- 16-bit parallel displays
#ifdef USE_ILI9341_16BIT_PARALLEL
  case LCD_ILI9341_320x240_16BIT_PARALLEL:
    init_Ili9341_16bit_parallel();
    break;
#endif

#ifdef USE_NT35310
  case LCD_NT35310_480X320:
    init_Nt35310();
    break;
#endif

#ifdef USE_NT35510
  case LCD_NT35510_800X480:
    init_Nt35510();
    break;
#endif

  default:
    logErr( "LcdAndTouch(16-bit parallel)  Unknown lcd_type" );
  }
}
#endif // USE_16BIT_PARALLEL_DISPLAY

// ----------------------------------------------------------------------------------------------------------------------
#ifdef USE_DISPLAY_SPI
void LcdAndTouch::resetSpi()
{
  spi.resetOn();
  HAL_Delay( 10 );
  spi.resetOff();

  // ensure both slave lines are open
  spi.releaseLcd();
#ifdef USE_TOUCH
  spi.releaseTouch();
#endif
}
#endif

void LcdAndTouch::setOrientation( ScreenOrientation new_orientation )
{
  orientation = new_orientation;
  applyOrientation();
}

void LcdAndTouch::applyOrientation()
{
#ifdef USE_DISPLAY_SPI
  spi.sendCommand( CMD_MEMORY_DISPLAY_CONTROL ); // MADCTL
  {
    //u8 data[] = { screenRotation( lcd_type, orientation ) };
    //spi.sendDataArray( sizeof( data ), data );
    u8 data = screenRotation( lcd_type, orientation );
    spi.sendDataByte( data );
  }

  calcXyShifts();
#endif

#ifdef USE_DISPLAY_I2C
  // TODO
#endif
}

#ifdef USE_DISPLAY_SPI
void LcdAndTouch::commandWithData( u8 command, u8 data )
{
  spi.sendCommand( command );
  spi.sendDataByte( data );
}
#endif

