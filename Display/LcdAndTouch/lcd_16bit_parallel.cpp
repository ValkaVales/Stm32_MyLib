#include "lcd.h"
#include "lcd_common_commands.h"
#include "Dbg/dbg.h"


#ifdef USE_16BIT_PARALLEL_DISPLAY

void LcdAndTouch::readAndCheckDisplayID()
{
  u16 id = 0;

  switch ( lcd_type )
  {
  case LCD_ILI9341_320x240_16BIT_PARALLEL:
    MyFsmc::writeCommand( 0xD3 );
    id = MyFsmc::readData(); // why three times??
    id = MyFsmc::readData();
    id = MyFsmc::readData();
    id <<= 8;
    id |= MyFsmc::readData();
    MyAssert( id == 0x9341 );
    break;

  case LCD_NT35310_480X320:
    MyFsmc::writeCommand( 0xD4 );
    id = MyFsmc::readData();
    id = MyFsmc::readData();
    id = MyFsmc::readData();
    id <<= 8;
    id |= MyFsmc::readData();
    MyAssert( id == 0x5310 );
    break;

  case LCD_NT35510_800X480:
    MyFsmc::writeCommand( 0xDA00 );
    id = MyFsmc::readData();
    MyFsmc::writeCommand( 0xDB00 );
    id = MyFsmc::readData();
    id <<= 8;
    MyFsmc::writeCommand( 0xDC00 );
    id |= MyFsmc::readData();
    MyAssert( id == 0x8000 );
    break;

  default:
    logErr( "readAndCheckDisplayID()  Unknown display type %d", lcd_type );
    break;
  }
}

ScanDirection LcdAndTouch::convertScanDirectionUsingOrientation( ScanDirection scan_dir )
{
  switch ( orientation )
  {
  case ScreenOrientation::LANDSCAPE:
    return scan_dir;

  case ScreenOrientation::PORTRAIT:
    switch ( scan_dir )
    {
    case ScanDirection::L2R_U2D:   return ScanDirection::D2U_L2R;
    case ScanDirection::L2R_D2U:   return ScanDirection::D2U_R2L;
    case ScanDirection::R2L_U2D:   return ScanDirection::U2D_L2R;
    case ScanDirection::R2L_D2U:   return ScanDirection::U2D_R2L;
    case ScanDirection::U2D_L2R:   return ScanDirection::L2R_D2U;
    case ScanDirection::U2D_R2L:   return ScanDirection::L2R_U2D;
    case ScanDirection::D2U_L2R:   return ScanDirection::R2L_D2U;
    case ScanDirection::D2U_R2L:   return ScanDirection::R2L_U2D;
    }
    break;

  case ScreenOrientation::LANDSCAPE_2:
  case ScreenOrientation::PORTRAIT_2:
    logErr( "Not implemented yet!" );
    break;
  }

  return ScanDirection::L2R_U2D;
}

void LcdAndTouch::setScanDirection( ScanDirection scan_dir )
{
  scan_dir = convertScanDirectionUsingOrientation( scan_dir );

  u16 regval = 0;

  switch ( scan_dir )
  {
  case ScanDirection::L2R_U2D:   regval |= (0<<7)|(0<<6)|(0<<5);   break;
  case ScanDirection::L2R_D2U:   regval |= (1<<7)|(0<<6)|(0<<5);   break;
  case ScanDirection::R2L_U2D:   regval |= (0<<7)|(1<<6)|(0<<5);   break;
  case ScanDirection::R2L_D2U:   regval |= (1<<7)|(1<<6)|(0<<5);   break;
  case ScanDirection::U2D_L2R:   regval |= (0<<7)|(0<<6)|(1<<5);   break;
  case ScanDirection::U2D_R2L:   regval |= (0<<7)|(1<<6)|(1<<5);   break;
  case ScanDirection::D2U_L2R:   regval |= (1<<7)|(0<<6)|(1<<5);   break;
  case ScanDirection::D2U_R2L:   regval |= (1<<7)|(1<<6)|(1<<5);   break;
  }

  switch ( lcd_type )
  {
  case LCD_ILI9341_320x240:
  case LCD_ILI9341_320x240_16BIT_PARALLEL:
  case LCD_ILI9488_480x320:
    regval |= 0X08;
    break;

  default:
    break;
  }

  MyFsmc::writeCommand( CMD_MEMORY_DISPLAY_CONTROL );
  MyFsmc::writeData( regval );
/*
  if ( regval & 0x20 )
  {
    if ( lcd_params.lcd_width < lcd_params.lcd_height )
    {
      temp = lcd_params.lcd_width;
      lcd_params.lcd_width = lcd_params.lcd_height;
      lcd_params.lcd_height = temp;
    }
  } else
  {
    if ( lcd_params.lcd_width > lcd_params.lcd_height )
    {
      temp = lcd_params.lcd_width;
      lcd_params.lcd_width = lcd_params.lcd_height;
      lcd_params.lcd_height = temp;
    }
  }
*/

  u16 ww = screen_size.width;
  u16 hh = screen_size.height;

  if ( lcd_type == LCD_NT35510_800X480 )
  {
    MyFsmc::writeCommand( CMD_COLUMN_ADRESS_SET );
    MyFsmc::writeData( 0 );
    MyFsmc::writeCommand( CMD_COLUMN_ADRESS_SET + 1 );
    MyFsmc::writeData( 0 );
    MyFsmc::writeCommand( CMD_COLUMN_ADRESS_SET + 2 );
    MyFsmc::writeData( (ww - 1) >> 8 );
    MyFsmc::writeCommand( CMD_COLUMN_ADRESS_SET + 3 );
    MyFsmc::writeData( (ww - 1) & 0xFF );

    MyFsmc::writeCommand( CMD_ROW_ADRESS_SET );
    MyFsmc::writeData( 0 );
    MyFsmc::writeCommand( CMD_ROW_ADRESS_SET + 1 );
    MyFsmc::writeData( 0 );
    MyFsmc::writeCommand( CMD_ROW_ADRESS_SET + 2 );
    MyFsmc::writeData( (hh - 1) >> 8 );
    MyFsmc::writeCommand( CMD_ROW_ADRESS_SET + 3 );
    MyFsmc::writeData( (hh - 1) & 0xFF );
  } else
  {
    MyFsmc::writeCommand( CMD_COLUMN_ADRESS_SET );
    MyFsmc::writeData( 0 );
    MyFsmc::writeData( 0 );
    MyFsmc::writeData( (ww - 1) >> 8 );
    MyFsmc::writeData( (ww - 1) & 0xFF );

    MyFsmc::writeCommand( CMD_ROW_ADRESS_SET );
    MyFsmc::writeData( 0 );
    MyFsmc::writeData( 0 );
    MyFsmc::writeData( (hh - 1) >> 8 );
    MyFsmc::writeData( (hh - 1) & 0xFF );
  }
}

void LcdAndTouch::turnBackLight( bool on )
{
  HAL_GPIO_WritePin( LCD_FSMC_BACKLIGHT_GPIO_Port, LCD_FSMC_BACKLIGHT_Pin, on ? GPIO_PIN_SET : GPIO_PIN_RESET );
}

void LcdAndTouch::setDefaultDisplayOrientation() // TODO: remove this
{
  setScanDirection( ScanDirection::L2R_U2D );
}

void LcdAndTouch::setCursor( u16 x_pos, u16 y_pos ) // TODO: remove this
{
  if ( lcd_type == LCD_NT35510_800X480 )
  {
    MyFsmc::writeCommand( CMD_COLUMN_ADRESS_SET );
        MyFsmc::writeData( x_pos >> 8 );
    MyFsmc::writeCommand( CMD_COLUMN_ADRESS_SET + 1 );
        MyFsmc::writeData( x_pos & 0xFF );
    MyFsmc::writeCommand( CMD_ROW_ADRESS_SET );
        MyFsmc::writeData( y_pos >> 8 );
    MyFsmc::writeCommand( CMD_ROW_ADRESS_SET + 1 );
        MyFsmc::writeData( y_pos & 0xFF );
  } else
  {
    MyFsmc::writeCommand( CMD_COLUMN_ADRESS_SET );
    MyFsmc::writeData( x_pos >> 8 );
        MyFsmc::writeData( x_pos & 0xFF );
    MyFsmc::writeCommand( CMD_ROW_ADRESS_SET );
    MyFsmc::writeData( y_pos >> 8 );
        MyFsmc::writeData( y_pos & 0xFF );
  }
}

void LcdAndTouch::writeRamStart()
{
  MyFsmc::writeCommand( CMD_MEMORY_WRITE );
}

void LcdAndTouch::writeRam( u16 rgb_color )
{
  MyFsmc::writeData( rgb_color );
}

void LcdAndTouch::fillDisplay( u16 color )
{
  u32 sz = screen_size.width * screen_size.height;

  setCursor( 0, 0 );
  writeRamStart();

  for ( u32 i = 0; i < sz; i++ )
    writeRam( color );
}

#endif
