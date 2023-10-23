#include "lcd.h"
#include "lcd_common_commands.h"


#ifdef USE_ILI9488

void LcdAndTouch::init_Ili9488()
{
  resetSpi();
  HAL_Delay( 120 );

  spi.selectLcd();
  spi.enableSPI_ifNotEnabled();

  // Software Reset
  //!!!spi.sendCommand( CMD_SOFTWARE_RESET );
  //!!!HAL_Delay( 200 ); // 150?


  // Init register
  /*spi.sendCommand( 0xFF );
  {
    u8 data[] = { 0xFF, 0x98, 0x06 };
    spi.sendDataArray( sizeof( data ), data );
  }*/

  // Gamma Adjustment - 1
  spi.sendCommand( CMD_GAMMA_ADJUSTMENT_1 );
  {
    //u8 data[] = { 0x00, 0x04, 0x0E, 0x08, 0x17, 0x0A, 0x40, 0x79, 0x4D, 0x07, 0x0E, 0x0A, 0x1A, 0x1D, 0x0F };
    //u8 data[] = { 0x00, 0x03, 0x09, 0x08, 0x16, 0x0A, 0x3F, 0x78, 0x4C, 0x09, 0x0A, 0x08, 0x16, 0x1A, 0x0F };
    u8 data[] = { 0x0F, 0x1F, 0x1C, 0x0C, 0x0F, 0x08, 0x48, 0x98, 0x37, 0x0A, 0x13, 0x04, 0x11, 0x0D, 0x00 };
    spi.sendDataArray( sizeof( data ), data );
  }

  // Gamma Adjustment - 2
  spi.sendCommand( CMD_GAMMA_ADJUSTMENT_2 );
  {
    //u8 data[] = { 0x00, 0x1B, 0x1F, 0x02, 0x10, 0x05, 0x32, 0x34, 0x43, 0x02, 0x0A, 0x09, 0x33, 0x37, 0x0F };
    //u8 data[] = { 0x00, 0x16, 0x19, 0x03, 0x0F, 0x05, 0x32, 0x45, 0x46, 0x04, 0x0E, 0x0D, 0x35, 0x37, 0x0F };
    u8 data[] = { 0x0F, 0x32, 0x2E, 0x0B, 0x0D, 0x05, 0x47, 0x75, 0x37, 0x06, 0x10, 0x03, 0x24, 0x20, 0x00 };
    spi.sendDataArray( sizeof( data ), data );
  }

  // Gamma Adjustment - 3
  spi.sendCommand( CMD_GAMMA_ADJUSTMENT_3 );
  {
    //u8 data[] = { 0x00, 0x1B, 0x1F, 0x02, 0x10, 0x05, 0x32, 0x34, 0x43, 0x02, 0x0A, 0x09, 0x33, 0x37, 0x0F };
    u8 data[] = { 0x0F, 0x32, 0x2E, 0x0B, 0x0D, 0x05, 0x47, 0x75, 0x37, 0x06, 0x10, 0x03, 0x24, 0x20, 0x00 };
    spi.sendDataArray( sizeof( data ), data );
  }

/*
  spi.sendCommand( CMD_POWER_CONTROL_1 );      //Power Control 1
  {
    u8 data[] = {
      0x17, //  5.0   V
      0x15  // -4.875 V
    };
    spi.sendDataArray( sizeof( data ), data );
  }
*/
  spi.sendCommand( CMD_POWER_CONTROL_2 );      //Power Control 2
  {
    u8 data[] = { 0x41 };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( CMD_POWER_CONTROL_6 );      //Power Control 3 (VCOM)
  {
    u8 data[] = {
        0x00,
        0x12, // -1.71875 V
        //0x22, // -1.46875 V
        0x80
    };
    spi.sendDataArray( sizeof( data ), data );
  }

  // TODO: Remove it!! It is duplicated in applyOrientation()
  spi.sendCommand( CMD_MEMORY_DISPLAY_CONTROL );      //Memory Access
  spi.sendDataByte( 0x48 );

  spi.sendCommand( CMD_PIXEL_FORMAT );      // Interface Pixel Format
  //spi.sendDataByte( 0x55 );    // 16 bit
  //spi.sendDataByte( 0x70 );    // 24 bit
  spi.sendDataByte( 0x66 );    // 18 bit

  spi.sendCommand( 0XB0 );     // Interface Mode Control
  spi.sendDataByte( 0x80 );           //SDO NOT USE
  //spi.sendDataByte( 0xB1 );

  spi.sendCommand( CMD_FRATE_RATE );      //Frame rate
  spi.sendDataByte( 0xA0 );    //60Hz
  //spi.sendDataByte( 0x00 );    //60Hz

  spi.sendCommand( CMD_INVERSION_CONTROL );      //Display Inversion Control
  spi.sendDataByte( 0x02 );    //2-dot

  spi.sendCommand( 0XB6 ); //Display Function Control  RGB/MCU Interface Control
  {
    u8 data[] = { 0x02, 0x02, 0x3B };
    //u8 data[] = { 0x02, 0x22, 0x3B };
    spi.sendDataArray( sizeof( data ), data );
  }

  spi.sendCommand( 0XE9 );      // Set Image Function
  spi.sendDataByte( 0x00 );    // Disable 24 bit data

  spi.sendCommand( 0xF7 );      // Adjust Control
  {
    u8 data[] = { 0xA9, 0x51, 0x2C, 0x82 };
    spi.sendDataArray( sizeof( data ), data );
  }


/*

  // Gamma Curve Selected
  spi.sendCommand( 0x26 );
  {
    u8 data[] = { 0x01 };
    spi.sendDataArray( sizeof( data ), data );
  }
*/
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

#endif // USE_ILI9488
