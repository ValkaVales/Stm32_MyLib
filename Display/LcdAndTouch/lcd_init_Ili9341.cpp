#include "lcd.h"
#include "lcd_common_commands.h"


#ifdef USE_ILI9341

void LcdAndTouch::init_Ili9341()
{
  //resetSpi();
  //spi.selectLcd();
  //spi.enableSPI_ifNotEnabled();

  // Software Reset
  spi.sendCommand( CMD_SOFTWARE_RESET );
  HAL_Delay( 200 ); // 150?

/*
  // POWER CONTROL A
  spi.sendCommand( 0xCB );
  {
    u8 data[] = { 0x39, 0x2C, 0x00, 0x34, 0x02 };
    spi.sendDataArray( sizeof( data ), data );
  }

  // POWER CONTROL B
  spi.sendCommand( 0xCF );
  {
    u8 data[] = { 0x00, 0xC1, 0x30 };
    spi.sendDataArray( sizeof( data ), data );
  }

  // DRIVER TIMING CONTROL A
  spi.sendCommand( 0xE8 );
  {
    u8 data[] = { 0x85, 0x00, 0x78 };
    spi.sendDataArray( sizeof( data ), data );
  }

  // DRIVER TIMING CONTROL B
  spi.sendCommand( 0xEA );
  {
    u8 data[] = { 0x00, 0x00 };
    spi.sendDataArray( sizeof( data ), data );
  }

  // POWER ON SEQUENCE CONTROL
  spi.sendCommand( 0xED );
  {
    u8 data[] = { 0x64, 0x03, 0x12, 0x81 };
    spi.sendDataArray( sizeof( data ), data );
  }

  // PUMP RATIO CONTROL
  commandWithData( 0xF7, 0x20 );

  // POWER CONTROL,VRH[5:0]
  commandWithData( 0xC0, 0x23 );

  // POWER CONTROL,SAP[2:0];BT[3:0]
  commandWithData( 0xC1, 0x10 );

  // VCM CONTROL
  spi.sendCommand( 0xC5 );
  {
    u8 data[] = { 0x3E, 0x28 };
    spi.sendDataArray( sizeof( data ), data );
  }

  // VCM CONTROL 2
  commandWithData( 0xC7, 0x86 );
*/

/*
  // Memory Access Control
  // TODO: Remove it!! It is duplicated in applyOrientation()
  spi.sendCommand( CMD_MEMORY_DISPLAY_CONTROL );
  {
    u8 data[] = { 0x48 };
    spi.sendDataArray( sizeof( data ), data );
  }
*/
  // Pixel Format
  spi.sendCommand( CMD_PIXEL_FORMAT );
  {
    u8 data[] = { 0x55 };
    spi.sendDataArray( sizeof( data ), data );
  }
/*
  // Frame ratio control. Standard RGB color
  spi.sendCommand( CMD_FRAME_RATE_CONTROL_1 );
  {
    u8 data[] = { 0x00, 0x18 };
    spi.sendDataArray( sizeof( data ), data );
  }
*/
/*
  // Display function control
  spi.sendCommand( 0xB6 );
  {
    u8 data[] = { 0x08, 0x82, 0x27 };
    spi.sendDataArray( sizeof( data ), data );
  }

  // 3-gamma function disable
  spi.sendCommand( 0xF2 );
  {
    u8 data[] = { 0x00 };
    spi.sendDataArray( sizeof( data ), data );
  }
*/
  // Gamma Curve Selected
  spi.sendCommand( 0x26 );
  {
    u8 data[] = { 0x01 };
    spi.sendDataArray( sizeof( data ), data );
  }

  // Positive gamma correction
  spi.sendCommand( CMD_GAMMA_ADJUSTMENT_1 );
  {
    u8 data[] = {
        0x0F, 0x31, 0x2B, 0x0C, 0x0E, 0x08, 0x4E, 0xF1,
        0x37, 0x07, 0x10, 0x03, 0x0E, 0x09, 0x00
      };
    spi.sendDataArray( sizeof( data ), data );
  }

  // Negative gamma correction
  spi.sendCommand( CMD_GAMMA_ADJUSTMENT_2 );
  {
    u8 data[] = {
        0x00, 0x0E, 0x14, 0x03, 0x11, 0x07, 0x31, 0xC1,
        0x48, 0x08, 0x0F, 0x0C, 0x31, 0x36, 0x0F
      };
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
