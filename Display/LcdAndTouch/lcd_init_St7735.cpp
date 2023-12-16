#include "lcd.h"
#include "lcd_common_commands.h"


#ifdef USE_ST7735

void LcdAndTouch::init_St7735()
{
  //resetSpi();
  //spi.selectLcd();
  //spi.enableSPI_ifNotEnabled();

  // Software Reset
  spi.sendCommand( CMD_SOFTWARE_RESET );
  HAL_Delay( 150 );

  // Out of Sleep mode
  spi.sendCommand( CMD_EXIT_SLEEP );
  HAL_Delay( 500 ); // Do we need this command?

  // Frame Rate Control (In Normal mode)
  spi.sendCommand( CMD_FRAME_RATE );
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
  spi.sendCommand( CMD_INVERSION_CONTROL );
  {
    u8 data[] = { 0x07 }; // no inversion
    spi.sendDataArray( sizeof( data ), data );
  }

  // Power Control - 1
  spi.sendCommand( CMD_POWER_CONTROL_1 );
  {
    u8 data[] = {
      0xA2,
      0x02, // 4.7V
      0x84  // AUTO mode
    };
    spi.sendDataArray( sizeof( data ), data );
  }

  // Power Control - 2
  spi.sendCommand( CMD_POWER_CONTROL_2 );
  {
    u8 data[] = { 0xC5 }; // VGH25 = 2.4C VGSEL = -10 VGH = 3 * AVDD
    spi.sendDataArray( sizeof( data ), data );
  }

  // Power Control - 3
  spi.sendCommand( CMD_POWER_CONTROL_3 );
  {
    u8 data[] = {
      0x0A, // Opamp current small
      0x00  // Boost frequency
    };
    spi.sendDataArray( sizeof( data ), data );
  }

  // Power Control - 4
  spi.sendCommand( CMD_POWER_CONTROL_4 );
  {
    u8 data[] = { 0x8A, 0x2A }; // BCLK/2, Opamp current small & Medium low
    spi.sendDataArray( sizeof( data ), data );
  }

  // Power Control - 5
  spi.sendCommand( CMD_POWER_CONTROL_5 );
  {
    u8 data[] = { 0x8A, 0xEE };
    spi.sendDataArray( sizeof( data ), data );
  }

  // Power Control - 6
  spi.sendCommand( CMD_POWER_CONTROL_6 );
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

#endif // USE_ST7735
