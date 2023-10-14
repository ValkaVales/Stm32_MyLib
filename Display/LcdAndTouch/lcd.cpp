#include "lcd.h"
#include "lcd_common_commands.h"
#include "Common/common.h"
#include "Dbg/dbg.h"
#include "../Font/my_font.h"
#include "../MyGraphics/my_graphics.h"


#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wshadow"

LcdAndTouch::LcdAndTouch(
    SPI_HandleTypeDef * spi_hal,
    SpiPorts & spi_ports,

    LcdType lcd_type,
    ScreenOrientation orientation,

#ifdef USE_TOUCH
    GPIO_TypeDef * touch_irq_port,
    u16 touch_irq_pin,
#endif

    bool touch_normalize
    )

  : spi                   ( spi_hal, spi_ports )

  , lcd_type              ( lcd_type )

  , orientation           ( orientation )
  , screen_size           ( calcScreenSize( lcd_type, orientation ) )

  , touch_calibration     ( TouchCalibrationType::SCALAR )

  , touch_pressed_begin   ( NULL )
  , touch_pressed_end     ( NULL )
  , touch_move            ( NULL )

#ifdef USE_TOUCH
  , touch_irq_port        ( touch_irq_port )
  , touch_irq_pin         ( touch_irq_pin )
#endif

  , touch_normalize       ( touch_normalize )
  , touch_pressed         ( false )

  , touch_pressed_start_time  ( 0U )
  , touch_released_start_time ( 0U )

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
  case LCD_ILI9341_320x240:
    init_Ili9341();
    break;

  case LCD_ST7735_160x128:
    init_St7735();
    break;

  case LCD_ST7789_240x240:
  case LCD_ST7789_240x320:
    init_St7789();
    break;

  default:
    logErr( "Unknown lcd_type" );
  }

  spi.backLightOn();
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

void LcdAndTouch::init_Ili9341()
{
  reset();
  spi.selectLcd();
  spi.enableSPI_ifNotEnabled();

  // Software Reset
  spi.sendCommand( CMD_SOFTWARE_RESET );
  HAL_Delay( 200 ); // 150?

  // Memory Access Control
  // TODO: Remove it!! It is duplicated in applyOrientation()
  spi.sendCommand( CMD_MEMORY_DISPLAY_CONTROL );
  {
    u8 data[] = { 0x48 };
    spi.sendDataArray( sizeof( data ), data );
  }

  // Pixel Format
  spi.sendCommand( CMD_PIXEL_FORMAT );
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
  spi.sendCommand( CMD_EXIT_SLEEP );
  HAL_Delay( 120 );

  // Turn Display ON
  spi.sendCommand( CMD_TURN_DISPLAY_ON );

  // MADCTL
  applyOrientation();

  //
  spi.releaseLcd();
}

void LcdAndTouch::init_St7735()
{
  reset();
  spi.selectLcd();
  spi.enableSPI_ifNotEnabled();

  // Software Reset
  spi.sendCommand( CMD_SOFTWARE_RESET );
  HAL_Delay( 150 );

  // Out of Sleep mode
  spi.sendCommand( CMD_EXIT_SLEEP );
  HAL_Delay( 500 ); // Do we need this command?

  // Frame Rate Control (In Normal mode)
  spi.sendCommand( 0xB1 );
  {
    u8 data[] = { 0x01, 0x2C, 0x2D };
    spi.sendDataArray( sizeof( data ), data );
  }

  // Frame Rate Control (In Idle mode)
  spi.sendCommand( 0xB2 );
  {
    u8 data[] = { 0x01, 0x2C, 0x2D };
    spi.sendDataArray( sizeof( data ), data );
  }

  // Frame Rate Control  (In Partial mode)
  spi.sendCommand( CMD_FRAME_RATE_CONTROL_IN_PARTIAL_MODE );
  {
    u8 data[] = { 0x01, 0x2C, 0x2D,
                  0x01, 0x2C, 0x2D };
    spi.sendDataArray( sizeof( data ), data );
  }

  // Display Inversion Control
  spi.sendCommand( 0xB4 );
  {
    u8 data[] = { 0x07 }; // no inversion
    spi.sendDataArray( sizeof( data ), data );
  }

  // Power Control - 1
  spi.sendCommand( 0xC0 );
  {
    u8 data[] = {
      0xA2,
      0x02, // 4.7V
      0x84  // AUTO mode
    };
    spi.sendDataArray( sizeof( data ), data );
  }

  // Power Control - 2
  spi.sendCommand( 0xC1 );
  {
    u8 data[] = { 0xC5 }; // VGH25 = 2.4C VGSEL = -10 VGH = 3 * AVDD
    spi.sendDataArray( sizeof( data ), data );
  }

  // Power Control - 3
  spi.sendCommand( 0xC2 );
  {
    u8 data[] = {
      0x0A, // Opamp current small
      0x00  // Boost frequency
    };
    spi.sendDataArray( sizeof( data ), data );
  }

  // Power Control - 4
  spi.sendCommand( 0xC3 );
  {
    u8 data[] = { 0x8A, 0x2A }; // BCLK/2, Opamp current small & Medium low
    spi.sendDataArray( sizeof( data ), data );
  }

  // Power Control - 5
  spi.sendCommand( 0xC4 );
  {
    u8 data[] = { 0x8A, 0xEE };
    spi.sendDataArray( sizeof( data ), data );
  }

  // Power Control - 6
  spi.sendCommand( 0xC5 );
  {
    u8 data[] = { 0x0E };
    spi.sendDataArray( sizeof( data ), data );
  }

  // Do not invert display
  spi.sendCommand( 0x20 );

  // Memory Access Control (directions)
  applyOrientation();

  // Set Color Mode
  spi.sendCommand( CMD_PIXEL_FORMAT );
  {
    u8 data[] = { 0x05 }; // 16-bit color
    spi.sendDataArray( sizeof( data ), data );
  }

#if (defined(ST7735_IS_128X128) || defined(ST7735_IS_160X128))
  // Column Addr set
  spi.sendCommand( 0x2A );
  {
    u8 data[] = {
      0x00, 0x00, // XSTART = 0
      0x00, 0x7F, // XEND = 127
    };
    spi.sendDataArray( sizeof( data ), data );
  }

  // Row Addr set
  spi.sendCommand( 0x2B );
  {
    u8 data[] = {
      0x00, 0x00, // XSTART = 0
      0x00, 0x7F  // XEND = 127
    };
    spi.sendDataArray( sizeof( data ), data );
  }
#endif

#ifdef ST7735_IS_160X80
  // Column Addr set
  spi.sendCommand( 0x2A );
  {
    u8 data[] = {
      0x00, 0x00, // XSTART = 0
      0x00, 0x4F, // XEND = 79
    };
    spi.sendDataArray( sizeof( data ), data );
  }

  // Row Addr set
  spi.sendCommand( 0x2B );
  {
    u8 data[] = {
      0x00, 0x00, // XSTART = 0
      0x00, 0x9F  // XEND = 159
    };
    spi.sendDataArray( sizeof( data ), data );
  }

  // Invert colors
  spi.sendCommand( CMD_COLOR_INVERSION_ON );
#endif

  // Gamma adjustment - 1
  spi.sendCommand( CMD_GAMMA_ADJUSTMENT_1 );
  {
    u8 data[] = {
      0x02, 0x1c, 0x07, 0x12,
      0x37, 0x32, 0x29, 0x2d,
      0x29, 0x25, 0x2B, 0x39,
      0x00, 0x01, 0x03, 0x10
    };
    spi.sendDataArray( sizeof( data ), data );
  }

  // Gamma adjustment - 2
  spi.sendCommand( CMD_GAMMA_ADJUSTMENT_2 );
  {
    u8 data[] = {
      0x03, 0x1d, 0x07, 0x06,
      0x2E, 0x2C, 0x29, 0x2D,
      0x2E, 0x2E, 0x37, 0x3F,
      0x00, 0x00, 0x02, 0x10
    };
    spi.sendDataArray( sizeof( data ), data );
  }

  // Normal display On
  spi.sendCommand( CMD_NORMAL_DISPLAY_ON );
  HAL_Delay( 10 );

  // Main screen turn On
  spi.sendCommand( CMD_TURN_DISPLAY_ON );
  HAL_Delay( 100 );

  //
  spi.releaseLcd();
}


void LcdAndTouch::init_St7789()
{
  HAL_Delay( 25 );
  reset();
  HAL_Delay( 50 );
  spi.selectLcd();
  spi.enableSPI_ifNotEnabled();

  // Software Reset
  //spi.sendCommand( CMD_SOFTWARE_RESET );
  //HAL_Delay( 150 );

  // Out of sleep mode
  spi.sendCommand( CMD_EXIT_SLEEP );
  HAL_Delay( 100 );

  // Set Color Mode
  spi.sendCommand( CMD_PIXEL_FORMAT );
  {
    u8 data[] = { 0x55 }; // 16-bit color
    spi.sendDataArray( sizeof( data ), data );
  }

  // Porch control
  spi.sendCommand( 0xB2 );
  {
    u8 data[] = { 0x0C, 0x0C, 0x00, 0x33, 0x33 };
    spi.sendDataArray( sizeof( data ), data );
  }

  applyOrientation();

  // --------------------------------- Voltage controls:
  // Gate control
  spi.sendCommand( 0XB7 );
  {
    u8 data[] = { 0x35 };
    spi.sendDataArray( sizeof( data ), data );
  }

  // VCOM settings
  spi.sendCommand( 0xBB );
  {
    u8 data[] = { 0x20 }; // 0.75v
    spi.sendDataArray( sizeof( data ), data );
  }

  // LCMCTRL
  spi.sendCommand( 0xC0 );
  {
    u8 data[] = { 0x2C };
    spi.sendDataArray( sizeof( data ), data );
  }

  // VDV and VRH command Enable
  spi.sendCommand( 0xC2 );
  {
    u8 data[] = { 0x01 };
    spi.sendDataArray( sizeof( data ), data );
  }

  // VRH set
  spi.sendCommand( 0xC3 );
  {
    u8 data[] = { 0x0B }; // +-4.1v
    spi.sendDataArray( sizeof( data ), data );
  }

  // VDV set
  spi.sendCommand( 0xC4 );
  {
    u8 data[] = { 0x20 };
    spi.sendDataArray( sizeof( data ), data );
  }

  // Frame rate control in normal mode
  spi.sendCommand( 0xC6 );
  {
    u8 data[] = { 0x0F }; // 60 Hz
    spi.sendDataArray( sizeof( data ), data );
  }

  // Power control
  spi.sendCommand( 0xD0 );
  {
    u8 data[] = { 0xA4, 0xA1 };
    spi.sendDataArray( sizeof( data ), data );
  }

  // Gamma - 1
  spi.sendCommand( CMD_GAMMA_ADJUSTMENT_1 );
  {
    u8 data[] = { 0xD0, 0x04, 0x0D, 0x11, 0x13, 0x2B, 0x3F, 0x54, 0x4C, 0x18, 0x0D, 0x0B, 0x1F, 0x23 };
    spi.sendDataArray( sizeof( data ), data );
  }

  // Gamma - 2
  spi.sendCommand( CMD_GAMMA_ADJUSTMENT_2 );
  {
    u8 data[] = { 0xD0, 0x04, 0x0C, 0x11, 0x13, 0x2C, 0x3F, 0x44, 0x51, 0x2F, 0x1F, 0x1F, 0x20, 0x23 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( CMD_COLOR_INVERSION_ON ); // Inversion ON
  spi.sendCommand( CMD_NORMAL_DISPLAY_ON ); // Normal Display on
  spi.sendCommand( CMD_TURN_DISPLAY_ON ); // Main screen turned on
}

void LcdAndTouch::setOrientation( ScreenOrientation new_orientation )
{
  orientation = new_orientation;
  applyOrientation();
}

void LcdAndTouch::applyOrientation()
{
  spi.sendCommand( CMD_MEMORY_DISPLAY_CONTROL ); // MADCTL
  {
    u8 data[] = { screenRotation( lcd_type, orientation ) };
    spi.sendDataArray( sizeof( data ), data );
  }

  calcXyShifts();
}
