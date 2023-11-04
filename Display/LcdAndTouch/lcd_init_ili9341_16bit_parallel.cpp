#include "lcd.h"
#include "lcd_common_commands.h"


#ifdef USE_ILI9341_16BIT_PARALLEL

void LcdAndTouch::init_Ili9341_16bit_parallel()
{
  HAL_Delay( 50 );

  readAndCheckDisplayID();

  MyFsmc::writeCommand( 0xCF );
  MyFsmc::writeData( 0x00 );
  MyFsmc::writeData( 0xC1 );
  MyFsmc::writeData( 0X30 );
  MyFsmc::writeCommand( 0xED );
  MyFsmc::writeData( 0x64 );
  MyFsmc::writeData( 0x03 );
  MyFsmc::writeData( 0X12 );
  MyFsmc::writeData( 0X81 );
  MyFsmc::writeCommand( 0xE8 );
  MyFsmc::writeData( 0x85 );
  MyFsmc::writeData( 0x10 );
  MyFsmc::writeData( 0x7A );
  MyFsmc::writeCommand( 0xCB );
  MyFsmc::writeData( 0x39 );
  MyFsmc::writeData( 0x2C );
  MyFsmc::writeData( 0x00 );
  MyFsmc::writeData( 0x34 );
  MyFsmc::writeData( 0x02 );
  MyFsmc::writeCommand( 0xF7 );
  MyFsmc::writeData( 0x20 );
  MyFsmc::writeCommand( 0xEA );
  MyFsmc::writeData( 0x00 );
  MyFsmc::writeData( 0x00 );
  MyFsmc::writeCommand( 0xC0 );
  MyFsmc::writeData( 0x1B );
  MyFsmc::writeCommand( 0xC1 );
  MyFsmc::writeData( 0x01 );
  MyFsmc::writeCommand( 0xC5 );
  MyFsmc::writeData( 0x30 );
  MyFsmc::writeData( 0x30 );
  MyFsmc::writeCommand( 0xC7 );
  MyFsmc::writeData( 0XB7 );
  MyFsmc::writeCommand( 0x36 );
  MyFsmc::writeData( 0x48 );
  MyFsmc::writeCommand( 0x3A );
  MyFsmc::writeData( 0x55 );
  MyFsmc::writeCommand( 0xB1 );
  MyFsmc::writeData( 0x00 );
  MyFsmc::writeData( 0x1A );
  MyFsmc::writeCommand( 0xB6 );
  MyFsmc::writeData( 0x0A );
  MyFsmc::writeData( 0xA2 );
  MyFsmc::writeCommand( 0xF2 );
  MyFsmc::writeData( 0x00 );
  MyFsmc::writeCommand( 0x26 );
  MyFsmc::writeData( 0x01 );
  MyFsmc::writeCommand( 0xE0 );
  MyFsmc::writeData( 0x0F );
  MyFsmc::writeData( 0x2A );
  MyFsmc::writeData( 0x28 );
  MyFsmc::writeData( 0x08 );
  MyFsmc::writeData( 0x0E );
  MyFsmc::writeData( 0x08 );
  MyFsmc::writeData( 0x54 );
  MyFsmc::writeData( 0XA9 );
  MyFsmc::writeData( 0x43 );
  MyFsmc::writeData( 0x0A );
  MyFsmc::writeData( 0x0F );
  MyFsmc::writeData( 0x00 );
  MyFsmc::writeData( 0x00 );
  MyFsmc::writeData( 0x00 );
  MyFsmc::writeData( 0x00 );
  MyFsmc::writeCommand( 0XE1 );
  MyFsmc::writeData( 0x00 );
  MyFsmc::writeData( 0x15 );
  MyFsmc::writeData( 0x17 );
  MyFsmc::writeData( 0x07 );
  MyFsmc::writeData( 0x11 );
  MyFsmc::writeData( 0x06 );
  MyFsmc::writeData( 0x2B );
  MyFsmc::writeData( 0x56 );
  MyFsmc::writeData( 0x3C );
  MyFsmc::writeData( 0x05 );
  MyFsmc::writeData( 0x10 );
  MyFsmc::writeData( 0x0F );
  MyFsmc::writeData( 0x3F );
  MyFsmc::writeData( 0x3F );
  MyFsmc::writeData( 0x0F );
  MyFsmc::writeCommand( 0x2B );
  MyFsmc::writeData( 0x00 );
  MyFsmc::writeData( 0x00 );
  MyFsmc::writeData( 0x01 );
  MyFsmc::writeData( 0x3f );
  MyFsmc::writeCommand( 0x2A );
  MyFsmc::writeData( 0x00 );
  MyFsmc::writeData( 0x00 );
  MyFsmc::writeData( 0x00 );
  MyFsmc::writeData( 0xef );
  MyFsmc::writeCommand( 0x11 );

  HAL_Delay( 120 );

  setDefaultDisplayOrientation();
  MyFsmc::writeCommand( CMD_TURN_DISPLAY_ON );
  lcd_backlight_ctrl( LCD_BACKLIGHT_ON );
}

#endif // USE_ILI9341_16BIT_PARALLEL

