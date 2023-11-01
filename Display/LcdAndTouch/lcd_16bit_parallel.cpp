#include "lcd.h"
#include "lcd_common_commands.h"


#ifdef USE_16BIT_PARALLEL_DISPLAY

u16 LcdAndTouch::readID()
{
  u16 id = 0;

  // ILI9341
  writeCommand( 0xD3 );
  id = readData(); // why three times??
  id = readData();
  id = readData();
  id <<= 8;
  id |= readData();
  if ( id == 0x9341 )
    return id;

  // NT35310
  writeCommand( 0xD4 );
  id = readData();
  id = readData();
  id = readData();
  id <<= 8;
  id |= readData();
  if ( id == 0x5310 )
    return id;

  // NT35510
  writeCommand( 0xDA00 );
  id = readData();
  writeCommand( 0xDB00 );
  id = readData();
  id <<= 8;
  writeCommand( 0xDC00 );
  id |= readData();
  if ( id == 0x8000 )
    return 0x5510;

  return 0;
}

void turnDisplayOn()
{
  if ( id == 0x9341 || id == 0x5310 )
  {
    writeCommand( 0x29 );
    return;
  }

  if ( id == 0x5510 )
  {
    writeCommand( 0x2900 );
  }
}

void turnDisplayOff()
{
  if ( id == 0x9341 || id == 0x5310 )
  {
    writeCommand( 0x28 );
    return;
  }

  if ( id == 0x5510 )
  {
    writeCommand( 0x2800 );
    return;
  }
}

void setScanDirection( ScanDirection dir )
{
  u16 regval = 0;
  u16 dirreg = 0;
  u16 temp = 0;

  /* 横屏时，只有1963驱动器不改变扫描方向，其余都要变 */
  if ( lcd_params.lcd_direction == 1 )
  {
    switch (dir)
    {
    case L2R_U2D:   dir = D2U_L2R;    break;
    case L2R_D2U:   dir = D2U_R2L;    break;
    case R2L_U2D:   dir = U2D_L2R;    break;
    case R2L_D2U:   dir = U2D_R2L;    break;
    case U2D_L2R:   dir = L2R_D2U;    break;
    case U2D_R2L:   dir = L2R_U2D;    break;
    case D2U_L2R:   dir = R2L_D2U;    break;
    case D2U_R2L:   dir = R2L_U2D;    break;
    }
  }

  if ( id != 0x9341 && id != 0x5310 && id != 0x5510 )
    return;

  switch ( dir )
  {
  case L2R_U2D:   regval |= (0<<7)|(0<<6)|(0<<5 );   break;
  case L2R_D2U:   regval |= (1<<7)|(0<<6)|(0<<5 );   break;
  case R2L_U2D:   regval |= (0<<7)|(1<<6)|(0<<5 );   break;
  case R2L_D2U:   regval |= (1<<7)|(1<<6)|(0<<5 );   break;
  case U2D_L2R:   regval |= (0<<7)|(0<<6)|(1<<5 );   break;
  case U2D_R2L:   regval |= (0<<7)|(1<<6)|(1<<5 );   break;
  case D2U_L2R:   regval |= (1<<7)|(0<<6)|(1<<5 );   break;
  case D2U_R2L:   regval |= (1<<7)|(1<<6)|(1<<5 );   break;
  }

  if ( id == 0x5510 )
    dirreg = 0x3600;
  else
    dirreg = 0x36;

  if ( id == 0x9341 )
    regval |= 0X08;

  writeCommand( dirreg );
  writeData( regval );

  if ( regval & 0x20 )
  {
    if( lcd_params.lcd_width < lcd_params.lcd_height )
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
    writeCommand( lcd_params.set_x_cmd );
          writeData( 0 );
    writeCommand( lcd_params.set_x_cmd + 1 );
          writeData( 0 );
    writeCommand( lcd_params.set_x_cmd + 2 );
          writeData( (lcd_params.lcd_width - 1) >> 8 );
    writeCommand( lcd_params.set_x_cmd + 3 );
          writeData( (lcd_params.lcd_width - 1) & 0xFF );
    writeCommand( lcd_params.set_y_cmd );
          writeData( 0 );
    writeCommand( lcd_params.set_y_cmd + 1 );
          writeData( 0 );
    writeCommand( lcd_params.set_y_cmd + 2 );
          writeData( (lcd_params.lcd_height - 1) >> 8 );
    writeCommand( lcd_params.set_y_cmd + 3 );
          writeData( (lcd_params.lcd_height - 1) & 0xFF );
  } else
  {
    writeCommand( lcd_params.set_x_cmd );
    writeData( 0 );
          writeData( 0 );
    writeData( (lcd_params.lcd_width - 1) >> 8 );
          writeData( (lcd_params.lcd_width - 1) & 0xFF );
    writeCommand( lcd_params.set_y_cmd );
    writeData( 0 );
          writeData( 0 );
    writeData( (lcd_params.lcd_height - 1) >> 8 );
          writeData( (lcd_params.lcd_height - 1) & 0xFF );
  }
}

void setDisplayOrientation( ScreenOrientation dir )
{
  if ( dir == VERTICAL_DISP )
  {
    // Vertical orientation
    lcd_params.lcd_direction = 0;
    lcd_params.lcd_width     = LCD_WIDTH;
    lcd_params.lcd_height    = LCD_HEIGHT;

    if ( id==0X9341 || id==0X6804 || id==0X5310 )
    {
      lcd_params.wram_cmd=0X2C;
      lcd_params.set_x_cmd=0X2A;
      lcd_params.set_y_cmd=0X2B;

      if ( id==0X6804 || id==0X5310 )
      {
        lcd_params.lcd_width=LCD_WIDTH;
        lcd_params.lcd_height=LCD_HEIGHT;
      }
    } else
    if ( id==0x5510 )
    {
      lcd_params.wram_cmd=0X2C00;
      lcd_params.set_x_cmd=0X2A00;
      lcd_params.set_y_cmd=0X2B00;
      lcd_params.lcd_width=480;
      lcd_params.lcd_height=800;
    }
  } else
  {
    // Horizontal orientation
    lcd_params.lcd_direction = 1;
    lcd_params.lcd_width     = LCD_HEIGHT;
    lcd_params.lcd_height    = LCD_WIDTH;

    if ( id==0X9341 || id==0X6804 || id==0X5310 )
    {
      lcd_params.wram_cmd=0X2C;
      lcd_params.set_x_cmd=0X2A;
      lcd_params.set_y_cmd=0X2B;
      if( id==0X6804 || id==0X5310 )
      {
        lcd_params.lcd_width=LCD_WIDTH;
        lcd_params.lcd_height=LCD_HEIGHT;
      }
    } else
    if ( id==0x5510 )
    {
      lcd_params.wram_cmd=0X2C00;
      lcd_params.set_x_cmd=0X2A00;
      lcd_params.set_y_cmd=0X2B00;
      lcd_params.lcd_width=800;
      lcd_params.lcd_height=480;
    }
  }

  setScanDirection( L2R_U2D );
}

void setCursor( u16 x_pos, u16 y_pos )
{
  if ( id == 0x9341 || id == 0x5310 )
  {
    writeCommand( lcd_params.set_x_cmd );
    writeData( x_pos >> 8 );
        writeData( x_pos & 0xFF );
    writeCommand( lcd_params.set_y_cmd );
    writeData( y_pos >> 8 );
        writeData( y_pos & 0xFF );
  } else
  if ( id == 0x5510 )
  {
    writeCommand( lcd_params.set_x_cmd );
        writeData( x_pos >> 8 );
    writeCommand( lcd_params.set_x_cmd + 1 );
        writeData( x_pos & 0xFF );
    writeCommand( lcd_params.set_y_cmd );
        writeData( y_pos >> 8 );
    writeCommand( lcd_params.set_y_cmd + 1 );
        writeData( y_pos & 0xFF );
  }
}

void writeRamStart()
{
  writeCommand( lcd_params.wram_cmd );
}

void writeRam( u16 rgb_color )
{
  writeData( rgb_color );
}

void fillDisplay( u16 color )
{
  u32 sz = lcd_params.lcd_width * lcd_params.lcd_height;

  setCursor( 0, 0 );
  writeRamStart();

  for ( u32 i = 0; i < sz; i++ )
    writeRam( color );
}



void init()
{
  HAL_Delay( 50 );

  if ( readID() == 0 )
  {
    logg( "ERROR: LCD %x is NOT supported!", id );
    return;
  } else
  {
    logg( "LCD ID: %x", id );
  }

if (id == 0x9341) {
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
    HAL_Delay(120 );
    writeCommand( 0x29 );
} else if (id == 0x5310) {
    writeCommand( 0xED );
    writeData( 0x01 );
    writeData( 0xFE );

    writeCommand( 0xEE );
    writeData( 0xDE );
    writeData( 0x21 );

    writeCommand( 0xF1 );
    writeData( 0x01 );
    writeCommand( 0xDF );
    writeData( 0x10 );

    writeCommand( 0xC4 );
    writeData( 0x8F );

    writeCommand( 0xC6 );
    writeData( 0x00 );
    writeData( 0xE2 );
    writeData( 0xE2 );
    writeData( 0xE2 );
    writeCommand( 0xBF );
    writeData( 0xAA );

    writeCommand( 0xB0 );
    writeData( 0x0D );
    writeData( 0x00 );
    writeData( 0x0D );
    writeData( 0x00 );
    writeData( 0x11 );
    writeData( 0x00 );
    writeData( 0x19 );
    writeData( 0x00 );
    writeData( 0x21 );
    writeData( 0x00 );
    writeData( 0x2D );
    writeData( 0x00 );
    writeData( 0x3D );
    writeData( 0x00 );
    writeData( 0x5D );
    writeData( 0x00 );
    writeData( 0x5D );
    writeData( 0x00 );

    writeCommand( 0xB1 );
    writeData( 0x80 );
    writeData( 0x00 );
    writeData( 0x8B );
    writeData( 0x00 );
    writeData( 0x96 );
    writeData( 0x00 );

    writeCommand( 0xB2 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x02 );
    writeData( 0x00 );
    writeData( 0x03 );
    writeData( 0x00 );

    writeCommand( 0xB3 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );

    writeCommand( 0xB4 );
    writeData( 0x8B );
    writeData( 0x00 );
    writeData( 0x96 );
    writeData( 0x00 );
    writeData( 0xA1 );
    writeData( 0x00 );

    writeCommand( 0xB5 );
    writeData( 0x02 );
    writeData( 0x00 );
    writeData( 0x03 );
    writeData( 0x00 );
    writeData( 0x04 );
    writeData( 0x00 );

    writeCommand( 0xB6 );
    writeData( 0x00 );
    writeData( 0x00 );

    writeCommand( 0xB7 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x3F );
    writeData( 0x00 );
    writeData( 0x5E );
    writeData( 0x00 );
    writeData( 0x64 );
    writeData( 0x00 );
    writeData( 0x8C );
    writeData( 0x00 );
    writeData( 0xAC );
    writeData( 0x00 );
    writeData( 0xDC );
    writeData( 0x00 );
    writeData( 0x70 );
    writeData( 0x00 );
    writeData( 0x90 );
    writeData( 0x00 );
    writeData( 0xEB );
    writeData( 0x00 );
    writeData( 0xDC );
    writeData( 0x00 );

    writeCommand( 0xB8 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );

    writeCommand( 0xBA );
    writeData( 0x24 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );

    writeCommand( 0xC1 );
    writeData( 0x20 );
    writeData( 0x00 );
    writeData( 0x54 );
    writeData( 0x00 );
    writeData( 0xFF );
    writeData( 0x00 );

    writeCommand( 0xC2 );
    writeData( 0x0A );
    writeData( 0x00 );
    writeData( 0x04 );
    writeData( 0x00 );

    writeCommand( 0xC3 );
    writeData( 0x3C );
    writeData( 0x00 );
    writeData( 0x3A );
    writeData( 0x00 );
    writeData( 0x39 );
    writeData( 0x00 );
    writeData( 0x37 );
    writeData( 0x00 );
    writeData( 0x3C );
    writeData( 0x00 );
    writeData( 0x36 );
    writeData( 0x00 );
    writeData( 0x32 );
    writeData( 0x00 );
    writeData( 0x2F );
    writeData( 0x00 );
    writeData( 0x2C );
    writeData( 0x00 );
    writeData( 0x29 );
    writeData( 0x00 );
    writeData( 0x26 );
    writeData( 0x00 );
    writeData( 0x24 );
    writeData( 0x00 );
    writeData( 0x24 );
    writeData( 0x00 );
    writeData( 0x23 );
    writeData( 0x00 );
    writeData( 0x3C );
    writeData( 0x00 );
    writeData( 0x36 );
    writeData( 0x00 );
    writeData( 0x32 );
    writeData( 0x00 );
    writeData( 0x2F );
    writeData( 0x00 );
    writeData( 0x2C );
    writeData( 0x00 );
    writeData( 0x29 );
    writeData( 0x00 );
    writeData( 0x26 );
    writeData( 0x00 );
    writeData( 0x24 );
    writeData( 0x00 );
    writeData( 0x24 );
    writeData( 0x00 );
    writeData( 0x23 );
    writeData( 0x00 );

    writeCommand( 0xC4 );
    writeData( 0x62 );
    writeData( 0x00 );
    writeData( 0x05 );
    writeData( 0x00 );
    writeData( 0x84 );
    writeData( 0x00 );
    writeData( 0xF0 );
    writeData( 0x00 );
    writeData( 0x18 );
    writeData( 0x00 );
    writeData( 0xA4 );
    writeData( 0x00 );
    writeData( 0x18 );
    writeData( 0x00 );
    writeData( 0x50 );
    writeData( 0x00 );
    writeData( 0x0C );
    writeData( 0x00 );
    writeData( 0x17 );
    writeData( 0x00 );
    writeData( 0x95 );
    writeData( 0x00 );
    writeData( 0xF3 );
    writeData( 0x00 );
    writeData( 0xE6 );
    writeData( 0x00 );

    writeCommand( 0xC5 );
    writeData( 0x32 );
    writeData( 0x00 );
    writeData( 0x44 );
    writeData( 0x00 );
    writeData( 0x65 );
    writeData( 0x00 );
    writeData( 0x76 );
    writeData( 0x00 );
    writeData( 0x88 );
    writeData( 0x00 );

    writeCommand( 0xC6 );
    writeData( 0x20 );
    writeData( 0x00 );
    writeData( 0x17 );
    writeData( 0x00 );
    writeData( 0x01 );
    writeData( 0x00 );

    writeCommand( 0xC7 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );

    writeCommand( 0xC8 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );

    writeCommand( 0xC9 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );

    writeCommand( 0xE0 );
    writeData( 0x16 );
    writeData( 0x00 );
    writeData( 0x1C );
    writeData( 0x00 );
    writeData( 0x21 );
    writeData( 0x00 );
    writeData( 0x36 );
    writeData( 0x00 );
    writeData( 0x46 );
    writeData( 0x00 );
    writeData( 0x52 );
    writeData( 0x00 );
    writeData( 0x64 );
    writeData( 0x00 );
    writeData( 0x7A );
    writeData( 0x00 );
    writeData( 0x8B );
    writeData( 0x00 );
    writeData( 0x99 );
    writeData( 0x00 );
    writeData( 0xA8 );
    writeData( 0x00 );
    writeData( 0xB9 );
    writeData( 0x00 );
    writeData( 0xC4 );
    writeData( 0x00 );
    writeData( 0xCA );
    writeData( 0x00 );
    writeData( 0xD2 );
    writeData( 0x00 );
    writeData( 0xD9 );
    writeData( 0x00 );
    writeData( 0xE0 );
    writeData( 0x00 );
    writeData( 0xF3 );
    writeData( 0x00 );

    writeCommand( 0xE1 );
    writeData( 0x16 );
    writeData( 0x00 );
    writeData( 0x1C );
    writeData( 0x00 );
    writeData( 0x22 );
    writeData( 0x00 );
    writeData( 0x36 );
    writeData( 0x00 );
    writeData( 0x45 );
    writeData( 0x00 );
    writeData( 0x52 );
    writeData( 0x00 );
    writeData( 0x64 );
    writeData( 0x00 );
    writeData( 0x7A );
    writeData( 0x00 );
    writeData( 0x8B );
    writeData( 0x00 );
    writeData( 0x99 );
    writeData( 0x00 );
    writeData( 0xA8 );
    writeData( 0x00 );
    writeData( 0xB9 );
    writeData( 0x00 );
    writeData( 0xC4 );
    writeData( 0x00 );
    writeData( 0xCA );
    writeData( 0x00 );
    writeData( 0xD2 );
    writeData( 0x00 );
    writeData( 0xD8 );
    writeData( 0x00 );
    writeData( 0xE0 );
    writeData( 0x00 );
    writeData( 0xF3 );
    writeData( 0x00 );

    writeCommand( 0xE2 );
    writeData( 0x05 );
    writeData( 0x00 );
    writeData( 0x0B );
    writeData( 0x00 );
    writeData( 0x1B );
    writeData( 0x00 );
    writeData( 0x34 );
    writeData( 0x00 );
    writeData( 0x44 );
    writeData( 0x00 );
    writeData( 0x4F );
    writeData( 0x00 );
    writeData( 0x61 );
    writeData( 0x00 );
    writeData( 0x79 );
    writeData( 0x00 );
    writeData( 0x88 );
    writeData( 0x00 );
    writeData( 0x97 );
    writeData( 0x00 );
    writeData( 0xA6 );
    writeData( 0x00 );
    writeData( 0xB7 );
    writeData( 0x00 );
    writeData( 0xC2 );
    writeData( 0x00 );
    writeData( 0xC7 );
    writeData( 0x00 );
    writeData( 0xD1 );
    writeData( 0x00 );
    writeData( 0xD6 );
    writeData( 0x00 );
    writeData( 0xDD );
    writeData( 0x00 );
    writeData( 0xF3 );
    writeData( 0x00 );
    writeCommand( 0xE3 );
    writeData( 0x05 );
    writeData( 0x00 );
    writeData( 0xA );
    writeData( 0x00 );
    writeData( 0x1C );
    writeData( 0x00 );
    writeData( 0x33 );
    writeData( 0x00 );
    writeData( 0x44 );
    writeData( 0x00 );
    writeData( 0x50 );
    writeData( 0x00 );
    writeData( 0x62 );
    writeData( 0x00 );
    writeData( 0x78 );
    writeData( 0x00 );
    writeData( 0x88 );
    writeData( 0x00 );
    writeData( 0x97 );
    writeData( 0x00 );
    writeData( 0xA6 );
    writeData( 0x00 );
    writeData( 0xB7 );
    writeData( 0x00 );
    writeData( 0xC2 );
    writeData( 0x00 );
    writeData( 0xC7 );
    writeData( 0x00 );
    writeData( 0xD1 );
    writeData( 0x00 );
    writeData( 0xD5 );
    writeData( 0x00 );
    writeData( 0xDD );
    writeData( 0x00 );
    writeData( 0xF3 );
    writeData( 0x00 );

    writeCommand( 0xE4 );
    writeData( 0x01 );
    writeData( 0x00 );
    writeData( 0x01 );
    writeData( 0x00 );
    writeData( 0x02 );
    writeData( 0x00 );
    writeData( 0x2A );
    writeData( 0x00 );
    writeData( 0x3C );
    writeData( 0x00 );
    writeData( 0x4B );
    writeData( 0x00 );
    writeData( 0x5D );
    writeData( 0x00 );
    writeData( 0x74 );
    writeData( 0x00 );
    writeData( 0x84 );
    writeData( 0x00 );
    writeData( 0x93 );
    writeData( 0x00 );
    writeData( 0xA2 );
    writeData( 0x00 );
    writeData( 0xB3 );
    writeData( 0x00 );
    writeData( 0xBE );
    writeData( 0x00 );
    writeData( 0xC4 );
    writeData( 0x00 );
    writeData( 0xCD );
    writeData( 0x00 );
    writeData( 0xD3 );
    writeData( 0x00 );
    writeData( 0xDD );
    writeData( 0x00 );
    writeData( 0xF3 );
    writeData( 0x00 );
    writeCommand( 0xE5 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x02 );
    writeData( 0x00 );
    writeData( 0x29 );
    writeData( 0x00 );
    writeData( 0x3C );
    writeData( 0x00 );
    writeData( 0x4B );
    writeData( 0x00 );
    writeData( 0x5D );
    writeData( 0x00 );
    writeData( 0x74 );
    writeData( 0x00 );
    writeData( 0x84 );
    writeData( 0x00 );
    writeData( 0x93 );
    writeData( 0x00 );
    writeData( 0xA2 );
    writeData( 0x00 );
    writeData( 0xB3 );
    writeData( 0x00 );
    writeData( 0xBE );
    writeData( 0x00 );
    writeData( 0xC4 );
    writeData( 0x00 );
    writeData( 0xCD );
    writeData( 0x00 );
    writeData( 0xD3 );
    writeData( 0x00 );
    writeData( 0xDC );
    writeData( 0x00 );
    writeData( 0xF3 );
    writeData( 0x00 );

    writeCommand( 0xE6 );
    writeData( 0x11 );
    writeData( 0x00 );
    writeData( 0x34 );
    writeData( 0x00 );
    writeData( 0x56 );
    writeData( 0x00 );
    writeData( 0x76 );
    writeData( 0x00 );
    writeData( 0x77 );
    writeData( 0x00 );
    writeData( 0x66 );
    writeData( 0x00 );
    writeData( 0x88 );
    writeData( 0x00 );
    writeData( 0x99 );
    writeData( 0x00 );
    writeData( 0xBB );
    writeData( 0x00 );
    writeData( 0x99 );
    writeData( 0x00 );
    writeData( 0x66 );
    writeData( 0x00 );
    writeData( 0x55 );
    writeData( 0x00 );
    writeData( 0x55 );
    writeData( 0x00 );
    writeData( 0x45 );
    writeData( 0x00 );
    writeData( 0x43 );
    writeData( 0x00 );
    writeData( 0x44 );
    writeData( 0x00 );

    writeCommand( 0xE7 );
    writeData( 0x32 );
    writeData( 0x00 );
    writeData( 0x55 );
    writeData( 0x00 );
    writeData( 0x76 );
    writeData( 0x00 );
    writeData( 0x66 );
    writeData( 0x00 );
    writeData( 0x67 );
    writeData( 0x00 );
    writeData( 0x67 );
    writeData( 0x00 );
    writeData( 0x87 );
    writeData( 0x00 );
    writeData( 0x99 );
    writeData( 0x00 );
    writeData( 0xBB );
    writeData( 0x00 );
    writeData( 0x99 );
    writeData( 0x00 );
    writeData( 0x77 );
    writeData( 0x00 );
    writeData( 0x44 );
    writeData( 0x00 );
    writeData( 0x56 );
    writeData( 0x00 );
    writeData( 0x23 );
    writeData( 0x00 );
    writeData( 0x33 );
    writeData( 0x00 );
    writeData( 0x45 );
    writeData( 0x00 );

    writeCommand( 0xE8 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x99 );
    writeData( 0x00 );
    writeData( 0x87 );
    writeData( 0x00 );
    writeData( 0x88 );
    writeData( 0x00 );
    writeData( 0x77 );
    writeData( 0x00 );
    writeData( 0x66 );
    writeData( 0x00 );
    writeData( 0x88 );
    writeData( 0x00 );
    writeData( 0xAA );
    writeData( 0x00 );
    writeData( 0xBB );
    writeData( 0x00 );
    writeData( 0x99 );
    writeData( 0x00 );
    writeData( 0x66 );
    writeData( 0x00 );
    writeData( 0x55 );
    writeData( 0x00 );
    writeData( 0x55 );
    writeData( 0x00 );
    writeData( 0x44 );
    writeData( 0x00 );
    writeData( 0x44 );
    writeData( 0x00 );
    writeData( 0x55 );
    writeData( 0x00 );

    writeCommand( 0xE9 );
    writeData( 0xAA );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );

    writeCommand( 0x00 );
    writeData( 0xAA );

    writeCommand( 0xCF );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );

    writeCommand( 0xF0 );
    writeData( 0x00 );
    writeData( 0x50 );
    writeData( 0x00 );
    writeData( 0x00 );
    writeData( 0x00 );

    writeCommand( 0xF3 );
    writeData( 0x00 );

    writeCommand( 0xF9 );
    writeData( 0x06 );
    writeData( 0x10 );
    writeData( 0x29 );
    writeData( 0x00 );

    writeCommand( 0x3A );
    writeData( 0x55 );

    writeCommand( 0x11 );
    HAL_Delay(100 );
    writeCommand( 0x29 );
    writeCommand( 0x35 );
    writeData( 0x00 );

    writeCommand( 0x51 );
    writeData( 0xFF );
    writeCommand( 0x53 );
    writeData( 0x2C );
    writeCommand( 0x55 );
    writeData( 0x82 );
    writeCommand( 0x2c );
} else if (id == 0x5510) {
    writeReg( 0xF000,0x55 );
    writeReg( 0xF001,0xAA );
    writeReg( 0xF002,0x52 );
    writeReg( 0xF003,0x08 );
    writeReg( 0xF004,0x01 );
    writeReg( 0xB000,0x0D );
    writeReg( 0xB001,0x0D );
    writeReg( 0xB002,0x0D );
    writeReg( 0xB600,0x34 );
    writeReg( 0xB601,0x34 );
    writeReg( 0xB602,0x34 );
    writeReg( 0xB100,0x0D );
    writeReg( 0xB101,0x0D );
    writeReg( 0xB102,0x0D );
    writeReg( 0xB700,0x34 );
    writeReg( 0xB701,0x34 );
    writeReg( 0xB702,0x34 );
    writeReg( 0xB200,0x00 );
    writeReg( 0xB201,0x00 );
    writeReg( 0xB202,0x00 );
    writeReg( 0xB800,0x24 );
    writeReg( 0xB801,0x24 );
    writeReg( 0xB802,0x24 );
    writeReg( 0xBF00,0x01 );
    writeReg( 0xB300,0x0F );
    writeReg( 0xB301,0x0F );
    writeReg( 0xB302,0x0F );
    writeReg( 0xB900,0x34 );
    writeReg( 0xB901,0x34 );
    writeReg( 0xB902,0x34 );
    writeReg( 0xB500,0x08 );
    writeReg( 0xB501,0x08 );
    writeReg( 0xB502,0x08 );
    writeReg( 0xC200,0x03 );
    writeReg( 0xBA00,0x24 );
    writeReg( 0xBA01,0x24 );
    writeReg( 0xBA02,0x24 );
    writeReg( 0xBC00,0x00 );
    writeReg( 0xBC01,0x78 );
    writeReg( 0xBC02,0x00 );
    writeReg( 0xBD00,0x00 );
    writeReg( 0xBD01,0x78 );
    writeReg( 0xBD02,0x00 );
    writeReg( 0xBE00,0x00 );
    writeReg( 0xBE01,0x64 );
    writeReg( 0xD100,0x00 );
    writeReg( 0xD101,0x33 );
    writeReg( 0xD102,0x00 );
    writeReg( 0xD103,0x34 );
    writeReg( 0xD104,0x00 );
    writeReg( 0xD105,0x3A );
    writeReg( 0xD106,0x00 );
    writeReg( 0xD107,0x4A );
    writeReg( 0xD108,0x00 );
    writeReg( 0xD109,0x5C );
    writeReg( 0xD10A,0x00 );
    writeReg( 0xD10B,0x81 );
    writeReg( 0xD10C,0x00 );
    writeReg( 0xD10D,0xA6 );
    writeReg( 0xD10E,0x00 );
    writeReg( 0xD10F,0xE5 );
    writeReg( 0xD110,0x01 );
    writeReg( 0xD111,0x13 );
    writeReg( 0xD112,0x01 );
    writeReg( 0xD113,0x54 );
    writeReg( 0xD114,0x01 );
    writeReg( 0xD115,0x82 );
    writeReg( 0xD116,0x01 );
    writeReg( 0xD117,0xCA );
    writeReg( 0xD118,0x02 );
    writeReg( 0xD119,0x00 );
    writeReg( 0xD11A,0x02 );
    writeReg( 0xD11B,0x01 );
    writeReg( 0xD11C,0x02 );
    writeReg( 0xD11D,0x34 );
    writeReg( 0xD11E,0x02 );
    writeReg( 0xD11F,0x67 );
    writeReg( 0xD120,0x02 );
    writeReg( 0xD121,0x84 );
    writeReg( 0xD122,0x02 );
    writeReg( 0xD123,0xA4 );
    writeReg( 0xD124,0x02 );
    writeReg( 0xD125,0xB7 );
    writeReg( 0xD126,0x02 );
    writeReg( 0xD127,0xCF );
    writeReg( 0xD128,0x02 );
    writeReg( 0xD129,0xDE );
    writeReg( 0xD12A,0x02 );
    writeReg( 0xD12B,0xF2 );
    writeReg( 0xD12C,0x02 );
    writeReg( 0xD12D,0xFE );
    writeReg( 0xD12E,0x03 );
    writeReg( 0xD12F,0x10 );
    writeReg( 0xD130,0x03 );
    writeReg( 0xD131,0x33 );
    writeReg( 0xD132,0x03 );
    writeReg( 0xD133,0x6D );
    writeReg( 0xD200,0x00 );
    writeReg( 0xD201,0x33 );
    writeReg( 0xD202,0x00 );
    writeReg( 0xD203,0x34 );
    writeReg( 0xD204,0x00 );
    writeReg( 0xD205,0x3A );
    writeReg( 0xD206,0x00 );
    writeReg( 0xD207,0x4A );
    writeReg( 0xD208,0x00 );
    writeReg( 0xD209,0x5C );
    writeReg( 0xD20A,0x00 );

    writeReg( 0xD20B,0x81 );
    writeReg( 0xD20C,0x00 );
    writeReg( 0xD20D,0xA6 );
    writeReg( 0xD20E,0x00 );
    writeReg( 0xD20F,0xE5 );
    writeReg( 0xD210,0x01 );
    writeReg( 0xD211,0x13 );
    writeReg( 0xD212,0x01 );
    writeReg( 0xD213,0x54 );
    writeReg( 0xD214,0x01 );
    writeReg( 0xD215,0x82 );
    writeReg( 0xD216,0x01 );
    writeReg( 0xD217,0xCA );
    writeReg( 0xD218,0x02 );
    writeReg( 0xD219,0x00 );
    writeReg( 0xD21A,0x02 );
    writeReg( 0xD21B,0x01 );
    writeReg( 0xD21C,0x02 );
    writeReg( 0xD21D,0x34 );
    writeReg( 0xD21E,0x02 );
    writeReg( 0xD21F,0x67 );
    writeReg( 0xD220,0x02 );
    writeReg( 0xD221,0x84 );
    writeReg( 0xD222,0x02 );
    writeReg( 0xD223,0xA4 );
    writeReg( 0xD224,0x02 );
    writeReg( 0xD225,0xB7 );
    writeReg( 0xD226,0x02 );
    writeReg( 0xD227,0xCF );
    writeReg( 0xD228,0x02 );
    writeReg( 0xD229,0xDE );
    writeReg( 0xD22A,0x02 );
    writeReg( 0xD22B,0xF2 );
    writeReg( 0xD22C,0x02 );
    writeReg( 0xD22D,0xFE );
    writeReg( 0xD22E,0x03 );
    writeReg( 0xD22F,0x10 );
    writeReg( 0xD230,0x03 );
    writeReg( 0xD231,0x33 );
    writeReg( 0xD232,0x03 );
    writeReg( 0xD233,0x6D );
    writeReg( 0xD300,0x00 );
    writeReg( 0xD301,0x33 );
    writeReg( 0xD302,0x00 );
    writeReg( 0xD303,0x34 );
    writeReg( 0xD304,0x00 );
    writeReg( 0xD305,0x3A );
    writeReg( 0xD306,0x00 );
    writeReg( 0xD307,0x4A );
    writeReg( 0xD308,0x00 );
    writeReg( 0xD309,0x5C );
    writeReg( 0xD30A,0x00 );

    writeReg( 0xD30B,0x81 );
    writeReg( 0xD30C,0x00 );
    writeReg( 0xD30D,0xA6 );
    writeReg( 0xD30E,0x00 );
    writeReg( 0xD30F,0xE5 );
    writeReg( 0xD310,0x01 );
    writeReg( 0xD311,0x13 );
    writeReg( 0xD312,0x01 );
    writeReg( 0xD313,0x54 );
    writeReg( 0xD314,0x01 );
    writeReg( 0xD315,0x82 );
    writeReg( 0xD316,0x01 );
    writeReg( 0xD317,0xCA );
    writeReg( 0xD318,0x02 );
    writeReg( 0xD319,0x00 );
    writeReg( 0xD31A,0x02 );
    writeReg( 0xD31B,0x01 );
    writeReg( 0xD31C,0x02 );
    writeReg( 0xD31D,0x34 );
    writeReg( 0xD31E,0x02 );
    writeReg( 0xD31F,0x67 );
    writeReg( 0xD320,0x02 );
    writeReg( 0xD321,0x84 );
    writeReg( 0xD322,0x02 );
    writeReg( 0xD323,0xA4 );
    writeReg( 0xD324,0x02 );
    writeReg( 0xD325,0xB7 );
    writeReg( 0xD326,0x02 );
    writeReg( 0xD327,0xCF );
    writeReg( 0xD328,0x02 );
    writeReg( 0xD329,0xDE );
    writeReg( 0xD32A,0x02 );
    writeReg( 0xD32B,0xF2 );
    writeReg( 0xD32C,0x02 );
    writeReg( 0xD32D,0xFE );
    writeReg( 0xD32E,0x03 );
    writeReg( 0xD32F,0x10 );
    writeReg( 0xD330,0x03 );
    writeReg( 0xD331,0x33 );
    writeReg( 0xD332,0x03 );
    writeReg( 0xD333,0x6D );
    writeReg( 0xD400,0x00 );
    writeReg( 0xD401,0x33 );
    writeReg( 0xD402,0x00 );
    writeReg( 0xD403,0x34 );
    writeReg( 0xD404,0x00 );
    writeReg( 0xD405,0x3A );
    writeReg( 0xD406,0x00 );
    writeReg( 0xD407,0x4A );
    writeReg( 0xD408,0x00 );
    writeReg( 0xD409,0x5C );
    writeReg( 0xD40A,0x00 );
    writeReg( 0xD40B,0x81 );

    writeReg( 0xD40C,0x00 );
    writeReg( 0xD40D,0xA6 );
    writeReg( 0xD40E,0x00 );
    writeReg( 0xD40F,0xE5 );
    writeReg( 0xD410,0x01 );
    writeReg( 0xD411,0x13 );
    writeReg( 0xD412,0x01 );
    writeReg( 0xD413,0x54 );
    writeReg( 0xD414,0x01 );
    writeReg( 0xD415,0x82 );
    writeReg( 0xD416,0x01 );
    writeReg( 0xD417,0xCA );
    writeReg( 0xD418,0x02 );
    writeReg( 0xD419,0x00 );
    writeReg( 0xD41A,0x02 );
    writeReg( 0xD41B,0x01 );
    writeReg( 0xD41C,0x02 );
    writeReg( 0xD41D,0x34 );
    writeReg( 0xD41E,0x02 );
    writeReg( 0xD41F,0x67 );
    writeReg( 0xD420,0x02 );
    writeReg( 0xD421,0x84 );
    writeReg( 0xD422,0x02 );
    writeReg( 0xD423,0xA4 );
    writeReg( 0xD424,0x02 );
    writeReg( 0xD425,0xB7 );
    writeReg( 0xD426,0x02 );
    writeReg( 0xD427,0xCF );
    writeReg( 0xD428,0x02 );
    writeReg( 0xD429,0xDE );
    writeReg( 0xD42A,0x02 );
    writeReg( 0xD42B,0xF2 );
    writeReg( 0xD42C,0x02 );
    writeReg( 0xD42D,0xFE );
    writeReg( 0xD42E,0x03 );
    writeReg( 0xD42F,0x10 );
    writeReg( 0xD430,0x03 );
    writeReg( 0xD431,0x33 );
    writeReg( 0xD432,0x03 );
    writeReg( 0xD433,0x6D );
    writeReg( 0xD500,0x00 );
    writeReg( 0xD501,0x33 );
    writeReg( 0xD502,0x00 );
    writeReg( 0xD503,0x34 );
    writeReg( 0xD504,0x00 );
    writeReg( 0xD505,0x3A );
    writeReg( 0xD506,0x00 );
    writeReg( 0xD507,0x4A );
    writeReg( 0xD508,0x00 );
    writeReg( 0xD509,0x5C );
    writeReg( 0xD50A,0x00 );
    writeReg( 0xD50B,0x81 );

    writeReg( 0xD50C,0x00 );
    writeReg( 0xD50D,0xA6 );
    writeReg( 0xD50E,0x00 );
    writeReg( 0xD50F,0xE5 );
    writeReg( 0xD510,0x01 );
    writeReg( 0xD511,0x13 );
    writeReg( 0xD512,0x01 );
    writeReg( 0xD513,0x54 );
    writeReg( 0xD514,0x01 );
    writeReg( 0xD515,0x82 );
    writeReg( 0xD516,0x01 );
    writeReg( 0xD517,0xCA );
    writeReg( 0xD518,0x02 );
    writeReg( 0xD519,0x00 );
    writeReg( 0xD51A,0x02 );
    writeReg( 0xD51B,0x01 );
    writeReg( 0xD51C,0x02 );
    writeReg( 0xD51D,0x34 );
    writeReg( 0xD51E,0x02 );
    writeReg( 0xD51F,0x67 );
    writeReg( 0xD520,0x02 );
    writeReg( 0xD521,0x84 );
    writeReg( 0xD522,0x02 );
    writeReg( 0xD523,0xA4 );
    writeReg( 0xD524,0x02 );
    writeReg( 0xD525,0xB7 );
    writeReg( 0xD526,0x02 );
    writeReg( 0xD527,0xCF );
    writeReg( 0xD528,0x02 );
    writeReg( 0xD529,0xDE );
    writeReg( 0xD52A,0x02 );
    writeReg( 0xD52B,0xF2 );
    writeReg( 0xD52C,0x02 );
    writeReg( 0xD52D,0xFE );
    writeReg( 0xD52E,0x03 );
    writeReg( 0xD52F,0x10 );
    writeReg( 0xD530,0x03 );
    writeReg( 0xD531,0x33 );
    writeReg( 0xD532,0x03 );
    writeReg( 0xD533,0x6D );
    writeReg( 0xD600,0x00 );
    writeReg( 0xD601,0x33 );
    writeReg( 0xD602,0x00 );
    writeReg( 0xD603,0x34 );
    writeReg( 0xD604,0x00 );
    writeReg( 0xD605,0x3A );
    writeReg( 0xD606,0x00 );
    writeReg( 0xD607,0x4A );
    writeReg( 0xD608,0x00 );
    writeReg( 0xD609,0x5C );
    writeReg( 0xD60A,0x00 );
    writeReg( 0xD60B,0x81 );

    writeReg( 0xD60C,0x00 );
    writeReg( 0xD60D,0xA6 );
    writeReg( 0xD60E,0x00 );
    writeReg( 0xD60F,0xE5 );
    writeReg( 0xD610,0x01 );
    writeReg( 0xD611,0x13 );
    writeReg( 0xD612,0x01 );
    writeReg( 0xD613,0x54 );
    writeReg( 0xD614,0x01 );
    writeReg( 0xD615,0x82 );
    writeReg( 0xD616,0x01 );
    writeReg( 0xD617,0xCA );
    writeReg( 0xD618,0x02 );
    writeReg( 0xD619,0x00 );
    writeReg( 0xD61A,0x02 );
    writeReg( 0xD61B,0x01 );
    writeReg( 0xD61C,0x02 );
    writeReg( 0xD61D,0x34 );
    writeReg( 0xD61E,0x02 );
    writeReg( 0xD61F,0x67 );
    writeReg( 0xD620,0x02 );
    writeReg( 0xD621,0x84 );
    writeReg( 0xD622,0x02 );
    writeReg( 0xD623,0xA4 );
    writeReg( 0xD624,0x02 );
    writeReg( 0xD625,0xB7 );
    writeReg( 0xD626,0x02 );
    writeReg( 0xD627,0xCF );
    writeReg( 0xD628,0x02 );
    writeReg( 0xD629,0xDE );
    writeReg( 0xD62A,0x02 );
    writeReg( 0xD62B,0xF2 );
    writeReg( 0xD62C,0x02 );
    writeReg( 0xD62D,0xFE );
    writeReg( 0xD62E,0x03 );
    writeReg( 0xD62F,0x10 );
    writeReg( 0xD630,0x03 );
    writeReg( 0xD631,0x33 );
    writeReg( 0xD632,0x03 );
    writeReg( 0xD633,0x6D );

    writeReg( 0xF000,0x55 );
    writeReg( 0xF001,0xAA );
    writeReg( 0xF002,0x52 );
    writeReg( 0xF003,0x08 );
    writeReg( 0xF004,0x00 );

    writeReg( 0xB100, 0xCC );
    writeReg( 0xB101, 0x00 );

    writeReg( 0xB600,0x05 );

    writeReg( 0xB700,0x70 );
    writeReg( 0xB701,0x70 );

    writeReg( 0xB800,0x01 );
    writeReg( 0xB801,0x03 );
    writeReg( 0xB802,0x03 );
    writeReg( 0xB803,0x03 );

    writeReg( 0xBC00,0x02 );
    writeReg( 0xBC01,0x00 );
    writeReg( 0xBC02,0x00 );

    writeReg( 0xC900,0xD0 );
    writeReg( 0xC901,0x02 );
    writeReg( 0xC902,0x50 );
    writeReg( 0xC903,0x50 );
    writeReg( 0xC904,0x50 );
    writeReg( 0x3500,0x00 );
    writeReg( 0x3A00,0x55 );
    writeCommand( 0x1100 );
    HAL_Delay(1 );
    writeCommand( 0x2900 );
  } else
  {
    logg( "Not find LCD Init Code, LCD ID is:%#x", id );
  }

  logg( "LCD Init Success" );

  setScreenOrientation( LCD_DEFAULT_DISPLAY_DIR );

  turnDisplayOn();

  lcd_backlight_ctrl( LCD_BACKLIGHT_ON );
}

#endif
