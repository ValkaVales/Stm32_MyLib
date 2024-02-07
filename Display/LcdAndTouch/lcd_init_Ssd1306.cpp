#include "lcd.h"
#include "lcd_common_commands.h"


#ifdef USE_SSD_1306

void LcdAndTouch::sendLcdCommand( u8 command )
{
  // laterTODO: use non-blocking mode - HAL_I2C_Mem_Write_IT
  i2c.writeByte( 0x00, command );
}

void LcdAndTouch::sendDataArrayToLcd( u16 data_sz, u8 data[] )
{
  i2c.writeBytes( 0x40, data, data_sz );
}

void LcdAndTouch::init_Ssd1306( int height, bool mirror_vert, bool mirror_horiz, bool inverse_colors )
{
  // Wait for the screen to boot
  HAL_Delay( 100 );

  // Init OLED
  sendLcdCommand( 0xAE ); // Turn display off

  sendLcdCommand( 0x20 ); // Set Memory Addressing Mode
  sendLcdCommand( 0x00 ); // 00b - Horizontal Addressing Mode
                           // 01b - Vertical Addressing Mode
                           // 10b - Page Addressing Mode (RESET)

  sendLcdCommand( 0xB0 ); // Set Page Start Address for Page Addressing Mode,0-7

  sendLcdCommand( mirror_vert ? 0xC0 : 0xC8 ); // Mirror vertically or not

  sendLcdCommand( 0x00 ); // Set low column address
  sendLcdCommand( 0x10 ); // Set high column address

  sendLcdCommand( 0x40 ); // Set start line address - CHECK

  // set max contrast
  sendLcdCommand( 0x81 );
  sendLcdCommand( 0xFF );

  sendLcdCommand( mirror_horiz ? 0xA0 : 0xA1 ); // Mirror horizontally or not

  sendLcdCommand( inverse_colors ? 0xA7 : 0xA6 ); // Inverse colors or not

  sendLcdCommand( height == 128 ? 0xFF : 0xA8 ); // Set multiplex ratio.
  sendLcdCommand( height == 32 ? 0x1F : 0x3F );

  sendLcdCommand( 0xA4 ); // 0xa4 - Output follows RAM content
                           // 0xa5 - Output ignores RAM content

  sendLcdCommand( 0xD3 ); // Set display offset
  sendLcdCommand( 0x00 ); // Not offset

  sendLcdCommand( 0xD5 ); // Set display clock divide ratio/oscillator frequency
  sendLcdCommand( 0xF0 ); // Set divide ratio

  sendLcdCommand( 0xD9 ); // Set pre-charge period
  sendLcdCommand( 0x22 );

  sendLcdCommand( 0xDA ); // Set com pins hardware configuration

  sendLcdCommand( height == 32 ? 0x02 : 0x12 );

  sendLcdCommand( 0xDB ); // Set vcomh
  sendLcdCommand( 0x20 ); // 0.77 VCC

  sendLcdCommand( 0x8D ); // Set DC-DC enable
  sendLcdCommand( 0x14 );
  sendLcdCommand( 0xAF ); // Turn display on
}

//void LcdAndTouch::scroll_Ssd1306( int height, bool mirror_vert, bool mirror_horiz, bool inverse_colors )

#endif // SSD_1306
