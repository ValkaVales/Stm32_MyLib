#include "lcd.h"
#include "Common/common.h"
#include "Dbg/dbg.h"
#include "../Font/my_font.h"
#include "../MyGraphics/my_graphics.h"
#include "lcd_common_commands.h"


#ifdef USE_DISPLAY_SPI

//!!#pragma GCC diagnostic push
//!!#pragma GCC diagnostic ignored "-Wshadow"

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

  //HAL_Delay( 25 ); // ?
  resetSpi();
  //HAL_Delay( 50 ); // ?

  spi.enableSPI_ifNotEnabled();
  spi.selectLcd();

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

#if defined(USE_ST7789) || defined(USE_ST7789_V2)
  case LCD_ST7789_240x240:
  case LCD_ST7789_240x320:
    init_St7789();
    break;
#endif

  default:
    logErr( "LcdAndTouch(SPI)  Unknown lcd_type" );
  }

  //setWindowOnEntireScreen();
  spi.backLightOn();
}

//!!#pragma GCC diagnostic pop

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

void LcdAndTouch::applyOrientation()
{
  u8 data = screenRotation( lcd_type, orientation );
  commandWithData( CMD_MEMORY_DISPLAY_CONTROL, data ); // MADCTL

  calcXyShifts();
}

void LcdAndTouch::setCursor( u16 x, u16 y )
{
  spi.sendCommandAnd2BytesOfData( CMD_COLUMN_ADRESS_SET, _WORD_AS_2_BYTES_IN_LITTLE_ENDIAN( x ) );
  spi.sendCommandAnd2BytesOfData( CMD_ROW_ADRESS_SET   , _WORD_AS_2_BYTES_IN_LITTLE_ENDIAN( y ) );

  spi.sendCommand( CMD_MEMORY_WRITE );
}

void LcdAndTouch::setWindow( u16 x0, u16 y0, u16 x1, u16 y1 )
{
#ifdef USE_ST7789
  if ( has_xy_shifts )
  {
    x0 += shift_x;
    x1 += shift_x;

    y0 += shift_y;
    y1 += shift_y;
  }
#endif

  spi.sendCommandAnd4BytesOfData( CMD_COLUMN_ADRESS_SET, _WORD_AS_2_BYTES_IN_LITTLE_ENDIAN( x0 ), _WORD_AS_2_BYTES_IN_LITTLE_ENDIAN( x1 ) );
  spi.sendCommandAnd4BytesOfData( CMD_ROW_ADRESS_SET   , _WORD_AS_2_BYTES_IN_LITTLE_ENDIAN( y0 ), _WORD_AS_2_BYTES_IN_LITTLE_ENDIAN( y1 ) );

  //spi.sendCommandAnd2WordsOfData( CMD_COLUMN_ADRESS_SET, _TO_LITTLE_ENDIAN(x0), _TO_LITTLE_ENDIAN(x1) );
  //spi.sendCommandAnd2WordsOfData( CMD_ROW_ADRESS_SET   , _TO_LITTLE_ENDIAN(y0), _TO_LITTLE_ENDIAN(y1) );

  spi.sendCommand( CMD_MEMORY_WRITE );
}

void LcdAndTouch::setWindowOnEntireScreen()
{
  setWindow( 0, 0, screen_size.width - 1, screen_size.height - 1 );
}

void LcdAndTouch::commandWithData( u8 command, u8 data )
{
  spi.sendCommand( command );
  spi.sendDataByte( data );
}

#endif // USE_DISPLAY_SPI


