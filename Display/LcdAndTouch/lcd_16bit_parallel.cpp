#include "lcd.h"
#include "lcd_common_commands.h"


#ifdef USE_16BIT_PARALLEL_DISPLAY

void LcdAndTouch::readAndCheckDisplayID()
{
  u16 id = 0;

  switch ( lcd_type )
  {
  case LCD_ILI9341_320x240_16BIT_PARALLEL:
    writeCommand( 0xD3 );
    id = readData(); // why three times??
    id = readData();
    id = readData();
    id <<= 8;
    id |= readData();
    MyAssert( id == 0x9341 );
    break;

  case LCD_NT35310_480X320:
    writeCommand( 0xD4 );
    id = readData();
    id = readData();
    id = readData();
    id <<= 8;
    id |= readData();
    MyAssert( id == 0x5310 );
    break;

  case LCD_NT35510_800X480:
    writeCommand( 0xDA00 );
    id = readData();
    writeCommand( 0xDB00 );
    id = readData();
    id <<= 8;
    writeCommand( 0xDC00 );
    id |= readData();
    MyAssert( id == 0x8000 );
    break;

  default:
    logerr( "readAndCheckDisplayID()  Unknown display type %d", lcd_type );
    break;
  }
}

void LcdAndTouch::turnDisplayOn()
{
  writeCommand( CMD_TURN_DISPLAY_ON );
}

void LcdAndTouch::turnDisplayOff()
{
  writeCommand( CMD_TURN_DISPLAY_OFF );
}

ScanDirection LcdAndTouch::convertScanDirectionUsingOrientation( ScanDirection scan_dir )
{
  switch ( orientation )
  {
  case ScreenOrientation::LANDSCAPE:
    return dir;

  case ScreenOrientation::PORTRAIT:
    switch ( scan_dir )
    {
    case ScanDirection::L2R_U2D:   return D2U_L2R;
    case ScanDirection::L2R_D2U:   return D2U_R2L;
    case ScanDirection::R2L_U2D:   return U2D_L2R;
    case ScanDirection::R2L_D2U:   return U2D_R2L;
    case ScanDirection::U2D_L2R:   return L2R_D2U;
    case ScanDirection::U2D_R2L:   return L2R_U2D;
    case ScanDirection::D2U_L2R:   return R2L_D2U;
    case ScanDirection::D2U_R2L:   return R2L_U2D;
    }
    break;

  case ScreenOrientation::LANDSCAPE_2:
  case ScreenOrientation::PORTRAIT_2:
    logerr( "Not implemented yet!" );
    break;
  }
}

void LcdAndTouch::setScanDirection( ScanDirection scan_dir )
{
  scan_dir = convertScanDirectionUsingOrientation( scan_dir );
  u16 regval = 0;
  u16 temp = 0;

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

  if ( id == 0x9341 )
    regval |= 0X08;

  writeCommand( CMD_MEMORY_DISPLAY_CONTROL );
  writeData( regval );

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

  if ( id == 0x5510 )
  {
    writeCommand( CMD_COLUMN_ADRESS_SET );
    writeData( 0 );
    writeCommand( CMD_COLUMN_ADRESS_SET + 1 );
    writeData( 0 );
    writeCommand( CMD_COLUMN_ADRESS_SET + 2 );
    writeData( (lcd_params.lcd_width - 1) >> 8 );
    writeCommand( CMD_COLUMN_ADRESS_SET + 3 );
    writeData( (lcd_params.lcd_width - 1) & 0xFF );

    writeCommand( CMD_ROW_ADRESS_SET );
    writeData( 0 );
    writeCommand( CMD_ROW_ADRESS_SET + 1 );
    writeData( 0 );
    writeCommand( CMD_ROW_ADRESS_SET + 2 );
    writeData( (lcd_params.lcd_height - 1) >> 8 );
    writeCommand( CMD_ROW_ADRESS_SET + 3 );
    writeData( (lcd_params.lcd_height - 1) & 0xFF );
  } else
  {
    writeCommand( CMD_COLUMN_ADRESS_SET );
    writeData( 0 );
    writeData( 0 );
    writeData( (lcd_params.lcd_width - 1) >> 8 );
    writeData( (lcd_params.lcd_width - 1) & 0xFF );

    writeCommand( CMD_ROW_ADRESS_SET );
    writeData( 0 );
    writeData( 0 );
    writeData( (lcd_params.lcd_height - 1) >> 8 );
    writeData( (lcd_params.lcd_height - 1) & 0xFF );
  }
}

void LcdAndTouch::setDisplayOrientation( ScreenOrientation dir )
{
  if ( dir == VERTICAL_DISP )
  {
    // Vertical orientation
    lcd_params.lcd_direction = 0;
  } else
  {
    // Horizontal orientation
    lcd_params.lcd_direction = 1;
  }

  setScanDirection( L2R_U2D );
}

void LcdAndTouch::setCursor( u16 x_pos, u16 y_pos )
{
  if ( id == 0x9341 || id == 0x5310 )
  {
    writeCommand( CMD_COLUMN_ADRESS_SET );
    writeData( x_pos >> 8 );
        writeData( x_pos & 0xFF );
    writeCommand( CMD_ROW_ADRESS_SET );
    writeData( y_pos >> 8 );
        writeData( y_pos & 0xFF );
  } else
  if ( id == 0x5510 )
  {
    writeCommand( CMD_COLUMN_ADRESS_SET );
        writeData( x_pos >> 8 );
    writeCommand( CMD_COLUMN_ADRESS_SET + 1 );
        writeData( x_pos & 0xFF );
    writeCommand( CMD_ROW_ADRESS_SET );
        writeData( y_pos >> 8 );
    writeCommand( CMD_ROW_ADRESS_SET + 1 );
        writeData( y_pos & 0xFF );
  }
}

void LcdAndTouch::writeRamStart()
{
  writeCommand( CMD_MEMORY_WRITE );
}

void LcdAndTouch::writeRam( u16 rgb_color )
{
  writeData( rgb_color );
}

void LcdAndTouch::fillDisplay( u16 color )
{
  u32 sz = lcd_params.lcd_width * lcd_params.lcd_height;

  setCursor( 0, 0 );
  writeRamStart();

  for ( u32 i = 0; i < sz; i++ )
    writeRam( color );
}

#endif
