#include "lcd.h"
#include "lcd_common_commands.h"


#ifdef USE_SSD_1306

void LcdAndTouch::init_Ssd1306( int height, bool mirror_vert, bool mirror_horiz, bool inverse_colors )
{
  // Wait for the screen to boot
  HAL_Delay( 100 );

  // Init OLED
  i2c.sendLcdCommand( 0xAE ); // Turn display off

  i2c.sendLcdCommand( 0x20 ); // Set Memory Addressing Mode
  i2c.sendLcdCommand( 0x00 ); // 00b - Horizontal Addressing Mode
                           // 01b - Vertical Addressing Mode
                           // 10b - Page Addressing Mode (RESET)

  i2c.sendLcdCommand( 0xB0 ); // Set Page Start Address for Page Addressing Mode,0-7

  i2c.sendLcdCommand( mirror_vert ? 0xC0 : 0xC8 ); // Mirror vertically or not

  i2c.sendLcdCommand( 0x00 ); // Set low column address
  i2c.sendLcdCommand( 0x10 ); // Set high column address

  i2c.sendLcdCommand( 0x40 ); // Set start line address - CHECK

  // set max contrast
  i2c.sendLcdCommand( 0x81 );
  i2c.sendLcdCommand( 0xFF );

  i2c.sendLcdCommand( mirror_horiz ? 0xA0 : 0xA1 ); // Mirror horizontally or not

  i2c.sendLcdCommand( inverse_colors ? 0xA7 : 0xA6 ); // Inverse colors or not

  i2c.sendLcdCommand( height == 128 ? 0xFF : 0xA8 ); // Set multiplex ratio.
  i2c.sendLcdCommand( height == 32 ? 0x1F : 0x3F );

  i2c.sendLcdCommand( 0xA4 ); // 0xa4 - Output follows RAM content
                           // 0xa5 - Output ignores RAM content

  i2c.sendLcdCommand( 0xD3 ); // Set display offset
  i2c.sendLcdCommand( 0x00 ); // Not offset

  i2c.sendLcdCommand( 0xD5 ); // Set display clock divide ratio/oscillator frequency
  i2c.sendLcdCommand( 0xF0 ); // Set divide ratio

  i2c.sendLcdCommand( 0xD9 ); // Set pre-charge period
  i2c.sendLcdCommand( 0x22 );

  i2c.sendLcdCommand( 0xDA ); // Set com pins hardware configuration

  i2c.sendLcdCommand( height == 32 ? 0x02 : 0x12 );

  i2c.sendLcdCommand( 0xDB ); // Set vcomh
  i2c.sendLcdCommand( 0x20 ); // 0.77 VCC

  i2c.sendLcdCommand( 0x8D ); // Set DC-DC enable
  i2c.sendLcdCommand( 0x14 );
  i2c.sendLcdCommand( 0xAF ); // Turn display on
}

//void LcdAndTouch::scroll_Ssd1306( int height, bool mirror_vert, bool mirror_horiz, bool inverse_colors )

#endif // SSD_1306
