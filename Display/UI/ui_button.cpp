#include "ui_button.h"

#ifdef USE_DISPLAY_SPI
const MyColor BORDER_COLOR          = COLOR_NAVY;
const MyColor BORDER_PRESSED_COLOR  = COLOR_WHITE;
const MyColor TEXT_COLOR            = COLOR_BLACK;
const MyColor TEXT_PRESSED_COLOR    = COLOR_WHITE;
#elif defined(USE_DISPLAY_I2C)
const I2cColor BORDER_COLOR          = 0;
const I2cColor BORDER_PRESSED_COLOR  = 0;
const I2cColor TEXT_COLOR            = 1;
const I2cColor TEXT_PRESSED_COLOR    = 1;
#endif

#if defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)

UiButton::UiButton(
#ifdef USE_DISPLAY_SPI
    MyGraphics & gr,
#elif defined(USE_DISPLAY_I2C)
    I2cGraphics & gr,
#endif
    i16 x,
    i16 y,
    i16 w,
    i16 h,
#ifdef USE_DISPLAY_SPI
    MyColor color,
#elif defined(USE_DISPLAY_I2C)
    I2cColor color,
#endif
    char const * s,
    MyFont font,
    GrFlags flags,
    bool show
    )

  : gr ( gr )
  , color ( color )
  , x0 ( x )
  , y0 ( y )
  , w ( w )
  , h ( h )
  , s ( s )
  , font ( font )
  , is_pressed ( false )
  , flags ( flags )
{
  if ( show )
    redraw();
}

UiButton::~UiButton()
{
}

void UiButton::redraw()
{
#ifdef USE_DISPLAY_SPI
  gr.fillRect( x0, y0, w, h, color, isBuffered() );
#elif defined(USE_DISPLAY_I2C)
  gr.fillRect( x0, y0, w, h, color );
#endif

  drawText();
  drawBorder();
}

void UiButton::setText( char const * s )
{
  this->s = s;
  redraw();
}

void UiButton::drawText()
{
#ifdef USE_DISPLAY_SPI
  gr.printInRect( x0, y0, w, h, is_pressed ? TEXT_PRESSED_COLOR : TEXT_COLOR, color, s, font, isBuffered() );
#elif defined(USE_DISPLAY_I2C)
  gr.printInRect( x0, y0, w, h, is_pressed ? TEXT_PRESSED_COLOR : TEXT_COLOR, color, s, font, true ); // TODO: use 'fast' parameter, if needed!
#endif
}

void UiButton::drawBorder()
{
#ifdef USE_DISPLAY_SPI
  gr.hollowRect( x0, y0, w, h, is_pressed ? BORDER_PRESSED_COLOR : BORDER_COLOR, isBuffered() );
  //gr.hollowRect( x0+1, y0+1, w-2, h-2, is_pressed ? BORDER_PRESSED_COLOR : BORDER_COLOR, isBuffered() );
  gr.hollowRect( x0+3, y0+3, w-6, h-6, is_pressed ? BORDER_PRESSED_COLOR : BORDER_COLOR, isBuffered() );
#elif defined(USE_DISPLAY_I2C)
  gr.hollowRect( x0, y0, w, h, is_pressed ? BORDER_PRESSED_COLOR : BORDER_COLOR );
  //gr.hollowRect( x0+1, y0+1, w-2, h-2, is_pressed ? BORDER_PRESSED_COLOR : BORDER_COLOR );
  gr.hollowRect( x0+3, y0+3, w-6, h-6, is_pressed ? BORDER_PRESSED_COLOR : BORDER_COLOR );
#endif
}

// ------------------------------------------------------------------------------------- ITouchEventHandler
bool UiButton::onTouchEvent( TouchEvent event, u16 x, u16 y, u32 pressed_duration )
{
  const u32 MIN_PRESSED_DURATION = 10;

  if ( !isIn( x, y ) )
  {
    if ( is_pressed )
    {
#ifdef TOUCH_SCREEN_LOGGING
      logg( "UiButton::onTouchEvent( ev %d,  p %d,%d )   OUTSIDE,   is_pressed TRUE   (x0 %d, y0 %d, %s)", event, p.x, p.y, x0, y0, s );
#endif
      is_pressed = false;
      drawText();
      drawBorder();
    }
    return false;
  }

#ifdef TOUCH_SCREEN_LOGGING
  logg( "UiButton::onTouchEvent( ev %d,  p %d,%d )   INSIDE,   is_pressed %s   (x0 %d, y0 %d, %s)", event, p.x, p.y, B2STR(is_pressed), x0, y0, s );
#endif

  switch ( event )
  {
  case TouchEvent::Down:
    is_pressed = true;
    drawText();
    drawBorder();
    break;
  case TouchEvent::Up:
    if ( is_pressed )
    {
#ifdef TOUCH_SCREEN_LOGGING
      logg( "going to return TRUE\n" );
#endif
      is_pressed = false;
      drawText();
      drawBorder();
      return (pressed_duration >= MIN_PRESSED_DURATION); // button is correctly pressed
    }
    break;
  case TouchEvent::Move:
    break;
  default:
    break;
  }

  return false;
}

// -------------------------------------------------------------------------------------
bool UiButton::isIn( i16 x, i16 y ) const
{
  return x >= x0  &&  x <= x0 + w
     &&  y >= y0  &&  y <= y0 + h;
}

#endif // defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)
