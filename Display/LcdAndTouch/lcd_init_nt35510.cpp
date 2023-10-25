#include "lcd.h"
#include "lcd_common_commands.h"


#ifdef USE_NT35510

void LcdAndTouch::init_Nt35510()
{
  resetSpi();
  spi.selectLcd();
  spi.enableSPI_ifNotEnabled();

  // Software Reset
  //spi.sendCommand( CMD_SOFTWARE_RESET );
  //HAL_Delay( 200 ); // 150?


  spi.sendCommand( 0xF0 ); // LV2:  Page 1 enable
  {
    u8 data[] = { 0x55, 0xAA, 0x52, 0x08, 0x01 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xB0 ); // AVDD: 5.2V
  {
    u8 data[] = { 0x03, 0x03, 0x03 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xB6 ); // AVDD: Ratio
  {
    u8 data[] = { 0x46, 0x46, 0x46 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xB1 ); // AVEE: -5.2V
  {
    u8 data[] = { 0x03, 0x03, 0x03 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xB7 ); // AVEE: Ratio
  {
    u8 data[] = { 0x36, 0x36, 0x36 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xB2 ); // VCL: -2.5V
  {
    u8 data[] = { 0x00, 0x00, 0x02 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xB8 ); // VCL: Ratio
  {
    u8 data[] = { 0x26, 0x26, 0x26 };
    spi.sendDataArray( sizeof( data ), data );
  }

  commandWithData( 0xBF, 0x01 ); // VGH: 15V (Free Pump)

  spi.sendCommand( 0xB3 );
  {
    u8 data[] = { 0x09, 0x09, 0x09 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xB9 ); // VGH: Ratio
  {
    u8 data[] = { 0x36, 0x36, 0x36 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xB5 ); // VGL_REG: -10V
  {
    u8 data[] = { 0x08, 0x08, 0x08 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xBA ); // VGLX: Ratio
  {
    u8 data[] = { 0x26, 0x26, 0x26 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xBC ); // VGMP/VGSP: 4.5V/0V
  {
    u8 data[] = { 0x00, 0x80, 0x00 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xBD ); // VGMN/VGSN:-4.5V/0V
  {
    u8 data[] = { 0x00, 0x80, 0x00 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xBE ); // VCOM: -1.325V
  {
    u8 data[] = { 0x00, 0x50 };
    spi.sendDataArray( sizeof( data ), data );
  }

  // ------------------------------------------------------------------------------ Proprietary DCS Initialization
  spi.sendCommand( 0xF0 ); // LV2: Page 0 enable
  {
    u8 data[] = { 0x55, 0xAA, 0x52, 0x08, 0x00 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xB1 ); // Display optional control
  {
    u8 data[] = { 0xFC, 0x00 };
    spi.sendDataArray( sizeof( data ), data );
  }

  commandWithData( 0xB6, 0x03 ); // Set source output data hold time
  commandWithData( 0xB5, 0x51 ); // Display resolution control

  spi.sendCommand( 0xB7 ); // Gate EQ control
  {
    u8 data[] = { 0x00, 0x00 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xB8 ); // Src EQ control(Mode2)
  {
    u8 data[] = { 0x01, 0x02, 0x02, 0x02 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xBC );
  {
    u8 data[] = { 0x00, 0x00, 0x00 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0xCC );
  {
    u8 data[] = { 0x03, 0x00, 0x00 };
    spi.sendDataArray( sizeof( data ), data );
  }

  commandWithData( 0xBA, 0x01 );

  // Add a delay, otherwise MADCTL not taken
  HAL_Delay( 200 );

  applyOrientation(); // 0 parameters for CMD_MEMORY_DISPLAY_CONTROL !!???

  // Exit Sleep
  spi.sendCommand( CMD_EXIT_SLEEP );
  HAL_Delay( 120 );

  // Set Pixel color format to RGB565
  spi.sendCommand( CMD_PIXEL_FORMAT );
  {
    u8 data[] = { 0x55 };
    spi.sendDataArray( sizeof( data ), data );
  }



  // CABC : Content Adaptive Backlight Control section start
  commandWithData( 0x51, 0x7F ); // Write display brightness. Default is 0 (lowest Brightness], 0xFF is highest Brightness, try 0x7F : intermediate value.

  commandWithData( 0x53, 0x2C ); // Write CTRL display. Default is 0, try 0x2C - Brightness Control Block, Display Dimming & BackLight on.

  commandWithData( 0x55, 0x02 ); // Write content adaptative brightness control. Default is 0, try 0x02 - image Content based Adaptive Brightness [Still Picture].

  commandWithData( 0x5E, 0xFF ); // Write CABC minimum brightness. Default is 0 (lowest Brightness], 0xFF is highest Brightness.

  //
  commandWithData( CMD_TURN_DISPLAY_ON, 0x00 ); // Display on

  commandWithData( CMD_MEMORY_WRITE, 0x00 ); // Memory write. This initiates frame write via other DSI commands sent by.


  // Turn Display ON
  //spi.sendCommand( CMD_TURN_DISPLAY_ON );

  // MADCTL
  //applyOrientation();

  //
  spi.releaseLcd();
}

#endif // USE_NT35510
