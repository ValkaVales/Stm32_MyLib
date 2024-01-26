#include "lcd.h"
#include "Common/common.h"
#include "Dbg/dbg.h"
#include <math.h>


Vector2i LcdAndTouch::calcScreenSize( LcdType lcd_type, ScreenOrientation orientation )
{
  i16 w;
  i16 h;

  switch ( lcd_type )
  {
  // SPI displays
  case LCD_ILI9341_320x240: w = 320; h = 240; break;
  case LCD_ILI9488_480x320: w = 480; h = 320; break;
  case LCD_ST7735_160x128 : w = 160; h = 128; break;
  case LCD_ST7789_240x240 : w = 240; h = 240; break;
  case LCD_ST7789_240x320 : w = 320; h = 240; break;

  // I2C displays
  case LCD_Ssd1306_128x64 : w = 128; h =  64; break;

  // 16-bit parallel displays
  case LCD_ILI9341_320x240_16BIT_PARALLEL : w = 320; h = 240; break;
  case LCD_NT35310_480X320                : w = 480; h = 320; break;
  case LCD_NT35510_800X480                : w = 800; h = 480; break;

  default:
    logErr( "Unknown LCD" );
    return g_zero_point;
  }

  switch ( orientation )
  {
  case ScreenOrientation::PORTRAIT:
  case ScreenOrientation::PORTRAIT_2:
    return Vector2i( h, w );
  case ScreenOrientation::LANDSCAPE:
  case ScreenOrientation::LANDSCAPE_2:
    return Vector2i( w, h );
  default:
    logErr( "Unknown orientation" );
    return g_zero_point;
  }
}

u8 LcdAndTouch::screenRotation( LcdType lcd_type, ScreenOrientation orientation )
{
  switch ( lcd_type )
  {
  case LCD_ILI9341_320x240:
  case LCD_ILI9488_480x320:
    switch ( orientation )
    {
    case ScreenOrientation::PORTRAIT    : return 0x40 | 0x08;
    case ScreenOrientation::LANDSCAPE   : return 0x40 | 0x80 | 0x20 | 0x08;
    case ScreenOrientation::PORTRAIT_2  : return 0x80 | 0x08;
    case ScreenOrientation::LANDSCAPE_2 : return 0x20 | 0x08;
    default:
      logErr( "Unknown orientation" );
      return 0;
    }
    break;

  case LCD_ST7735_160x128:
  case LCD_ST7789_240x240:
  case LCD_ST7789_240x320:
  case LCD_NT35510_800X480: // TODO: check PORTRAIT and LANDSCAPE (without _2)
    switch ( orientation )
    {
    case ScreenOrientation::PORTRAIT    : return 0x40 | 0x80; // ST7735_MADCTL_MX | ST7735_MADCTL_MY | ST7735_MADCTL_RGB
    case ScreenOrientation::LANDSCAPE   : return 0x80 | 0x20; // ST7735_MADCTL_MY | ST7735_MADCTL_MV | ST7735_MADCTL_RGB
    case ScreenOrientation::PORTRAIT_2  : return 0x00;        // ST7735_MADCTL_RGB
    case ScreenOrientation::LANDSCAPE_2 : return 0x40 | 0x20; // ST7735_MADCTL_MX | ST7735_MADCTL_MV | ST7735_MADCTL_RGB
    default:
      logErr( "Unknown orientation" );
      return 0;
    }
    break;

  case LCD_Ssd1306_128x64:
    logErr( "LCD_Ssd1306_128x64 orientation NOT IMPLEMENTED" );
    return 0;

  default:
    logErr( "Unknown LCD" );
    return 0;
  }
}

void LcdAndTouch::calcXyShifts()
{
  has_xy_shifts = false;

  switch ( lcd_type )
  {
  case LCD_ILI9341_320x240:
  case LCD_ILI9488_480x320:
  case LCD_ST7735_160x128:
  case LCD_ST7789_240x320:
  case LCD_NT35510_800X480:
    break;

  case LCD_ST7789_240x240:
#ifndef USE_ST7789_V2
    switch ( orientation )
    {
    case ScreenOrientation::PORTRAIT    : has_xy_shifts = true;  shift_y = 80;  break;
    case ScreenOrientation::LANDSCAPE   : has_xy_shifts = true;  shift_x = 80;  break;
    case ScreenOrientation::PORTRAIT_2  : break;
    case ScreenOrientation::LANDSCAPE_2 : break;
    default:
      logErr( "Unknown orientation" );
      break;
    }
#endif
    break;

  default:
    logErr( "Unknown LCD" );
    break;
  }
}

#ifdef USE_TOUCH
Vector2i LcdAndTouch::clipTouchCoordinate(
    Vector2i coord,
    Vector2i p1,
    Vector2i p2
    )
{
  if ( coord.x < p1.x ) coord.x = p1.x; else
  if ( coord.x > p2.x ) coord.x = p2.x;

  if ( coord.y < p1.y ) coord.y = p1.y; else
  if ( coord.y > p2.y ) coord.y = p2.y;

  return coord;
}

Vector2i LcdAndTouch::projectScalar(
    u16 x,
    u16 y
    )
{
  Vector2i coord( x, y );
  i32 x_scaled = x;
  i32 y_scaled = y;

  switch ( orientation )
  {
  case ScreenOrientation::PORTRAIT:
  case ScreenOrientation::PORTRAIT_2:
    x_scaled = interpolate( coord.x,
        touch_scalar.p1.x, touch_scalar.p2.x,
        0U, screen_size.width
        );
    y_scaled = interpolate( coord.y,
        touch_scalar.p1.y, touch_scalar.p2.y,
        0U, screen_size.height
        );
    break;

  case ScreenOrientation::LANDSCAPE:
    x_scaled = interpolate( coord.y,
        touch_scalar.p1.y, touch_scalar.p2.y,
        0U, screen_size.width
        );
    y_scaled = interpolate( coord.x,
        touch_scalar.p1.x, touch_scalar.p2.x,
        0U, screen_size.height
        );
    break;

  case ScreenOrientation::LANDSCAPE_2:
    x_scaled = interpolate( coord.y,
        touch_scalar.p1.y, touch_scalar.p2.y,
        0U, screen_size.width
        );
    y_scaled = interpolate( coord.x,
        touch_scalar.p1.x, touch_scalar.p2.x,
        0U, screen_size.height
        );
    break;
  }

  coord = clipTouchCoordinate(
      Vector2i( x_scaled, y_scaled ),
      Vector2i( 0U, 0U ),
      Vector2i( screen_size.width, screen_size.height )
      );

  return coord;
}

Vector2i LcdAndTouch::projectThreePoints(
    u16 x,
    u16 y
    )
{
  Vector2i coord(
    __FROUND(
        u16,
        touch_3point.alpha_x * x +
        touch_3point.beta_x * y +
        touch_3point.delta_x
        ),
    __FROUND(
        u16,
        touch_3point.alpha_y * x +
        touch_3point.beta_y * y +
        touch_3point.delta_y
        )
    );

  Vector2i rotate;

  coord = clipTouchCoordinate(
      rotate,
      Vector2i( 0U, 0U ),
      touch_3point.scale
      );

  switch ( orientation )
  {
  case ScreenOrientation::PORTRAIT:
    rotate.x = touch_3point.scale.width - coord.y;
    rotate.y = coord.x;
    break;

  case ScreenOrientation::LANDSCAPE:
    rotate.x = coord.x;
    rotate.y = coord.y;
    break;

  case ScreenOrientation::PORTRAIT_2:
    rotate.x = coord.y;
    rotate.y = touch_3point.scale.height - coord.x;
    break;

  case ScreenOrientation::LANDSCAPE_2:
    rotate.x = touch_3point.scale.width  - coord.x;
    rotate.y = touch_3point.scale.height - coord.y;
    break;
  }

  return coord;
}

Vector2i LcdAndTouch::projectTouchCoordinate(
    u16 x,
    u16 y
    )
{
  Vector2i coord( x, y );

  switch ( touch_calibration )
  {
  case TouchCalibrationType::SCALAR:
    coord = projectScalar( x, y );
    break;

  case TouchCalibrationType::THREE_POINTS:
    coord = projectThreePoints( x, y );
    break;

  default:
    break;
  }

  return coord;
}

void LcdAndTouch::calibrateByTwoPoints(
    u16 x1,
    u16 y1,
    u16 x2,
    u16 y2
    )
{
  touch_calibration = TouchCalibrationType::SCALAR;
  touch_scalar.p1 = Vector2i( x1, y1 );
  touch_scalar.p2 = Vector2i( x2, y2 );
}

void LcdAndTouch::calibrateByThreePoints(
    u16 scale_width, u16 scale_height,
    i32 screen_a_x, i32 screen_a_y,
    i32 screen_b_x, i32 screen_b_y,
    i32 screen_c_x, i32 screen_c_y,
    i32 touch_a_x,  i32 touch_a_y,
    i32 touch_b_x,  i32 touch_b_y,
    i32 touch_c_x,  i32 touch_c_y
    )
{
  touch_calibration = TouchCalibrationType::THREE_POINTS;

  touch_3point.scale = Vector2i( scale_width, scale_height );

  i32 delta =
      ( (touch_a_x - touch_c_x) * (touch_b_y - touch_c_y) )
      -
      ( (touch_b_x - touch_c_x) * (touch_a_y - touch_c_y) );

  touch_3point.alpha_x =
      (float)
        ( ( (screen_a_x - screen_c_x) * (touch_b_y - touch_c_y) )
          -
          ( (screen_b_x - screen_c_x) * (touch_a_y - touch_c_y) ) )
      / delta;

  touch_3point.beta_x =
      (float)
        ( ( (touch_a_x - touch_c_x) * (screen_b_x - screen_c_x) )
          -
          ( (touch_b_x - touch_c_x) * (screen_a_x - screen_c_x) ) )
      / delta;

  touch_3point.delta_x =
      (float)(
        ( ( (int64_t)screen_a_x
              * ( (touch_b_x * touch_c_y) - (touch_c_x * touch_b_y) ) )
          -
          ( (int64_t)screen_b_x
              * ( (touch_a_x * touch_c_y) - (touch_c_x * touch_a_y) ) )
          +
          ( (int64_t)screen_c_x
              * ( (touch_a_x * touch_b_y) - (touch_b_x * touch_a_y) ) ) )
      ) / delta + 0.5;

  touch_3point.alpha_y =
      (float)
        ( ( (screen_a_y - screen_c_y) * (touch_b_y - touch_c_y) )
          -
          ( (screen_b_y - screen_c_y) * (touch_a_y - touch_c_y) ) )
      / delta;

  touch_3point.beta_y =
      (float)
        ( ( (touch_a_x - touch_c_x) * (screen_b_y - screen_c_y) )
          -
          ( (touch_b_x - touch_c_x) * (screen_a_y - screen_c_y) ) )
      / delta;

  touch_3point.delta_y =
      (float)(
        ( ( (int64_t)screen_a_y
              * (touch_b_x * touch_c_y - touch_c_x * touch_b_y) )
          -
          ( (int64_t)screen_b_y
              * (touch_a_x * touch_c_y - touch_c_x * touch_a_y) )
          +
          ( (int64_t)screen_c_y
              * (touch_a_x * touch_b_y - touch_b_x * touch_a_y) ) )
      ) / delta + 0.5;
}
#endif // USE_TOUCH

