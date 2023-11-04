#include "lcd.h"
#include "lcd_common_commands.h"


#ifdef USE_ILI9341_16BIT_PARALLEL

void LcdAndTouch::init_Ili9341_16bit_parallel()
{
  HAL_Delay( 50 );

  readAndCheckDisplayID();

  writeCommand( 0xCF );
  writeData( 0x00 );
  writeData( 0xC1 );
  writeData( 0X30 );
  writeCommand( 0xED );
  writeData( 0x64 );
  writeData( 0x03 );
  writeData( 0X12 );
  writeData( 0X81 );
  writeCommand( 0xE8 );
  writeData( 0x85 );
  writeData( 0x10 );
  writeData( 0x7A );
  writeCommand( 0xCB );
  writeData( 0x39 );
  writeData( 0x2C );
  writeData( 0x00 );
  writeData( 0x34 );
  writeData( 0x02 );
  writeCommand( 0xF7 );
  writeData( 0x20 );
  writeCommand( 0xEA );
  writeData( 0x00 );
  writeData( 0x00 );
  writeCommand( 0xC0 );
  writeData( 0x1B );
  writeCommand( 0xC1 );
  writeData( 0x01 );
  writeCommand( 0xC5 );
  writeData( 0x30 );
  writeData( 0x30 );
  writeCommand( 0xC7 );
  writeData( 0XB7 );
  writeCommand( 0x36 );
  writeData( 0x48 );
  writeCommand( 0x3A );
  writeData( 0x55 );
  writeCommand( 0xB1 );
  writeData( 0x00 );
  writeData( 0x1A );
  writeCommand( 0xB6 );
  writeData( 0x0A );
  writeData( 0xA2 );
  writeCommand( 0xF2 );
  writeData( 0x00 );
  writeCommand( 0x26 );
  writeData( 0x01 );
  writeCommand( 0xE0 );
  writeData( 0x0F );
  writeData( 0x2A );
  writeData( 0x28 );
  writeData( 0x08 );
  writeData( 0x0E );
  writeData( 0x08 );
  writeData( 0x54 );
  writeData( 0XA9 );
  writeData( 0x43 );
  writeData( 0x0A );
  writeData( 0x0F );
  writeData( 0x00 );
  writeData( 0x00 );
  writeData( 0x00 );
  writeData( 0x00 );
  writeCommand( 0XE1 );
  writeData( 0x00 );
  writeData( 0x15 );
  writeData( 0x17 );
  writeData( 0x07 );
  writeData( 0x11 );
  writeData( 0x06 );
  writeData( 0x2B );
  writeData( 0x56 );
  writeData( 0x3C );
  writeData( 0x05 );
  writeData( 0x10 );
  writeData( 0x0F );
  writeData( 0x3F );
  writeData( 0x3F );
  writeData( 0x0F );
  writeCommand( 0x2B );
  writeData( 0x00 );
  writeData( 0x00 );
  writeData( 0x01 );
  writeData( 0x3f );
  writeCommand( 0x2A );
  writeData( 0x00 );
  writeData( 0x00 );
  writeData( 0x00 );
  writeData( 0xef );
  writeCommand( 0x11 );

  HAL_Delay( 120 );

  setDefaultDisplayOrientation();
  writeCommand( CMD_TURN_DISPLAY_ON );
  lcd_backlight_ctrl( LCD_BACKLIGHT_ON );
}

#endif // USE_ILI9341_16BIT_PARALLEL

