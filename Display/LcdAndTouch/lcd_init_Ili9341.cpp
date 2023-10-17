#include "lcd.h"
#include "lcd_common_commands.h"


#ifdef USE_ILI9341

void LcdAndTouch::init_Ili9341()
{
  resetSpi();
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

#endif // USE_ILI9341
