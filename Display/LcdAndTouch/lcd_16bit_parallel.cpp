#include "lcd.h"
#include "lcd_common_commands.h"
#include "Dbg/dbg.h"


#ifdef USE_16BIT_PARALLEL_DISPLAY

LcdAndTouch::LcdAndTouch(
      LcdType lcd_type,
      ScreenOrientation orientation
      )
  : lcd_type              ( lcd_type )

  , orientation           ( orientation )
  , screen_size           ( calcScreenSize( lcd_type, orientation ) )

#ifdef USE_TOUCH
  , touch_calibration     ( TouchCalibrationType::SCALAR )

  , touch_pressed_begin   ( NULL )
  , touch_pressed_end     ( NULL )
  , touch_move            ( NULL )

  , touch_irq_port        ( touch_irq_port )
  , touch_irq_pin         ( touch_irq_pin )

  , touch_normalize       ( touch_normalize )
  , touch_pressed         ( false )

  , touch_pressed_start_time  ( 0U )
  , touch_released_start_time ( 0U )
#endif

  , has_xy_shifts ( false )
  , shift_x       ( 0U )
  , shift_y       ( 0U )
{
  switch ( lcd_type )
  {
  // ---------------------------------------------- 16-bit parallel displays
#ifdef USE_ILI9341_16BIT_PARALLEL
  case LCD_ILI9341_320x240_16BIT_PARALLEL:
    init_Ili9341_16bit_parallel();
    break;
#endif

#ifdef USE_NT35310
  case LCD_NT35310_480X320:
    init_Nt35310();
    break;
#endif

#ifdef USE_NT35510
  case LCD_NT35510_800X480:
    init_Nt35510();
    break;
#endif

  default:
    logErr( "LcdAndTouch(16-bit parallel)  Unknown lcd_type" );
  }
}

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

ScanDirection LcdAndTouch::scanDirectionFromCurOrientation()
{
  switch ( orientation )
  {
  case ScreenOrientation::PORTRAIT    : return ScanDirection::L2R_U2D;
  case ScreenOrientation::LANDSCAPE   : return ScanDirection::D2U_L2R;
  case ScreenOrientation::PORTRAIT_2  : return ScanDirection::R2L_D2U;
  case ScreenOrientation::LANDSCAPE_2 : return ScanDirection::U2D_R2L;
  }

  return ScanDirection::D2U_L2R;
}

void LcdAndTouch::setScanDirection( ScanDirection scan_dir )
{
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

  MyFsmc::writeReg( CMD_MEMORY_DISPLAY_CONTROL, regval );

  u16 ww = screen_size.width;
  u16 hh = screen_size.height;
/*
  if ( regval & 0x20 )
  {
    if ( ww < hh )
    {
      u16 t = ww;
      ww = hh;
      hh = t;
    }
  } else
  {
    if ( ww > hh )
    {
      u16 t = ww;
      ww = hh;
      hh = t;
    }
  }
*/
  if ( lcd_type == LCD_NT35510_800X480 )
  {
    MyFsmc::writeReg( CMD_COLUMN_ADRESS_SET    , 0 );
    MyFsmc::writeReg( CMD_COLUMN_ADRESS_SET + 1, 0 );
    MyFsmc::writeReg( CMD_COLUMN_ADRESS_SET + 2, (ww - 1) >> 8   );
    MyFsmc::writeReg( CMD_COLUMN_ADRESS_SET + 3, (ww - 1) & 0xFF );

    MyFsmc::writeReg( CMD_ROW_ADRESS_SET    , 0 );
    MyFsmc::writeReg( CMD_ROW_ADRESS_SET + 1, 0 );
    MyFsmc::writeReg( CMD_ROW_ADRESS_SET + 2, (hh - 1) >> 8   );
    MyFsmc::writeReg( CMD_ROW_ADRESS_SET + 3, (hh - 1) & 0xFF );
  } else
  {
    MyFsmc::writeCommand( CMD_COLUMN_ADRESS_SET );
    MyFsmc::writeData( 0 );
    MyFsmc::writeData( 0 );
    MyFsmc::writeData( (ww - 1) >> 8   );
    MyFsmc::writeData( (ww - 1) & 0xFF );

    MyFsmc::writeCommand( CMD_ROW_ADRESS_SET );
    MyFsmc::writeData( 0 );
    MyFsmc::writeData( 0 );
    MyFsmc::writeData( (hh - 1) >> 8   );
    MyFsmc::writeData( (hh - 1) & 0xFF );
  }
}

void LcdAndTouch::turnBackLight( bool on )
{
  HAL_GPIO_WritePin( LCD_FSMC_BACKLIGHT_GPIO_Port, LCD_FSMC_BACKLIGHT_Pin, on ? GPIO_PIN_RESET : GPIO_PIN_SET );
}

void LcdAndTouch::setDefaultDisplayOrientation() // TODO: remove this
{
  setScanDirection( scanDirectionFromCurOrientation() );
}

void LcdAndTouch::setCursor( u16 x, u16 y )
{
  if ( lcd_type == LCD_NT35510_800X480 )
  {
    MyFsmc::writeReg( CMD_COLUMN_ADRESS_SET     , x >> 8   );
    MyFsmc::writeReg( CMD_COLUMN_ADRESS_SET + 1 , x & 0xFF );
    MyFsmc::writeReg( CMD_ROW_ADRESS_SET        , y >> 8   );
    MyFsmc::writeReg( CMD_ROW_ADRESS_SET + 1    , y & 0xFF );
  } else
  {
    MyFsmc::writeCommand( CMD_COLUMN_ADRESS_SET );
    MyFsmc::writeData( x >> 8   );
    MyFsmc::writeData( x & 0xFF );

    MyFsmc::writeCommand( CMD_ROW_ADRESS_SET );
    MyFsmc::writeData( y >> 8   );
    MyFsmc::writeData( y & 0xFF );
  }
}

void LcdAndTouch::setWindow( u16 x0, u16 y0, u16 x1, u16 y1 )
{
  if ( lcd_type == LCD_NT35510_800X480 )
  {
    MyFsmc::writeReg( CMD_COLUMN_ADRESS_SET    , x0 >> 8   );
    MyFsmc::writeReg( CMD_COLUMN_ADRESS_SET + 1, x0 & 0xFF );
    MyFsmc::writeReg( CMD_COLUMN_ADRESS_SET + 2, x1 >> 8   );
    MyFsmc::writeReg( CMD_COLUMN_ADRESS_SET + 3, x1 & 0xFF );

    MyFsmc::writeReg( CMD_ROW_ADRESS_SET    , y0 >> 8   );
    MyFsmc::writeReg( CMD_ROW_ADRESS_SET + 1, y0 & 0xFF );
    MyFsmc::writeReg( CMD_ROW_ADRESS_SET + 2, y1 >> 8   );
    MyFsmc::writeReg( CMD_ROW_ADRESS_SET + 3, y1 & 0xFF );
  } else
  {
    MyFsmc::writeCommand( CMD_COLUMN_ADRESS_SET );
    MyFsmc::writeData( x0 >> 8   );
    MyFsmc::writeData( x0 & 0xFF );
    MyFsmc::writeData( x1 >> 8   );
    MyFsmc::writeData( x1 & 0xFF );

    MyFsmc::writeCommand( CMD_ROW_ADRESS_SET );
    MyFsmc::writeData( y0 >> 8   );
    MyFsmc::writeData( y0 & 0xFF );
    MyFsmc::writeData( y1 >> 8   );
    MyFsmc::writeData( y1 & 0xFF );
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
