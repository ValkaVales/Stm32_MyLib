#include "lcd.h"
#include "lcd_common_commands.h"


#ifdef USE_ST7789

void LcdAndTouch::init_St7789()
{
  HAL_Delay( 25 );
  resetSpi();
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

#endif // USE_ST7789
