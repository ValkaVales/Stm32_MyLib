#include "lcd.h"
#include "Common/common.h"
#include "Dbg/dbg.h"
#include "../Font/my_font.h"
#include "../MyGraphics/my_graphics.h"
#include "lcd_common_commands.h"


#ifdef USE_DISPLAY_I2C

LcdAndTouch::LcdAndTouch(
    I2C_HandleTypeDef * i2c_hal,
    LcdType lcd_type,
    ScreenOrientation orientation
    )
  : i2c                   ( i2c_hal, SSD1306_I2C_ADDRESS )
  , lcd_type              ( lcd_type )

  , orientation           ( orientation )
  , screen_size           ( calcScreenSize( lcd_type, orientation ) )

#ifdef USE_TOUCH
  , touch_calibration     ( TouchCalibrationType::SCALAR )

  , touch_pressed_begin   ( NULL )
  , touch_pressed_end     ( NULL )
  , touch_move            ( NULL )

  , pin_touch_irq         ( PinType::In, touch_irq_port, touch_irq_pin )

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

  logg( "Lcd %u initialized", lcd_type );
}


void LcdAndTouch::applyOrientation()
{
  //TODO
}

#endif // USE_DISPLAY_I2C
