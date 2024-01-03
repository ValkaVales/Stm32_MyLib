#include "ui_text.h"
#include "Dbg/dbg.h"
#include <string.h>

#if defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)

UiText::UiText(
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
    MyColor bk_color,
    MyColor border_color,
#elif defined(USE_DISPLAY_I2C)
    I2cColor color,
    I2cColor bk_color,
    I2cColor border_color,
#endif
    char const * s,
    MyFont font,
    u8 scale,
    bool show,
    u8 max_len,
    GrFlags flags
  )
  : gr          ( gr )
  , color       ( color )
  , bk_color    ( bk_color )
  , border_color( border_color )

  , x0  ( x )
  , y0  ( y )
  , w   ( w )
  , h   ( h )

  , font  ( font )
  , scale ( scale )

  , rightest_x        ( 0 )
  , symbol_underlined ( -1 )

  , str     ( (char*)s )
  , was_str ( NULL )

  , was_str_len ( 255 )
  , max_len     ( max_len )

  , flags ( flags )
{
  if ( max_len )
  {
    str = new char[max_len];
    strcpy( str, s );

    was_str = new char[max_len];
    memset( was_str, 0, max_len );
  }

  //logg( "UiText::ctor( s '%s', max_len %d )  str '%s'", s, max_len, str );

  if ( show )
    redraw();
}

UiText::~UiText()
{
  if ( was_str )
  {
    delete [] was_str;
    delete [] str;
  }
}

void UiText::drawBk()
{
#ifdef USE_DISPLAY_SPI
  gr.fillRect( x0, y0, w, h, bk_color, isBuffered() );

  if ( border_color != bk_color )
    gr.hollowRect ( x0, y0, w, h, border_color, isBuffered() );
#elif defined(USE_DISPLAY_I2C)
  gr.fillRect( x0, y0, w, h, bk_color );

  if ( border_color != bk_color )
    gr.hollowRect ( x0, y0, w, h, border_color );
#endif
}

void UiText::redraw( bool force_redraw_bk )
{
  u8 new_str_len = strlen( str );
  if ( force_redraw_bk || new_str_len < was_str_len )
    drawBk();

  was_str_len = new_str_len;

  //logg( "UiText::redraw( str '%s' )  was_str '%s'", str, was_str ? was_str : "NULL" );

#ifdef USE_DISPLAY_SPI
  rightest_x = gr.printInRect( x0, y0, w, h, color, bk_color, str, font, isBuffered(), scale, force_redraw_bk ? NULL : was_str );
#elif defined(USE_DISPLAY_I2C)
  rightest_x = gr.printInRect( x0, y0, w, h, color, bk_color, str, font, true, force_redraw_bk ? NULL : was_str ); // TODO: use 'fast' parameter, if needed!
#endif
  underlineSymbol( symbol_underlined );

  if ( was_str )
    strcpy( was_str, str );
}

void UiText::updateText( char const * s )
{
  //logg( "updateText( %s )  [%s]", s, (name?name:NULL) );

  if ( max_len )
    strcpy( str, s );
  else
    this->str = (char*)s;

  redraw();
}

void UiText::setColor( MyColor color )
{
  this->color = color;
}

void UiText::setBkColor( MyColor color )
{
  this->bk_color = color;
  drawBk();
}

void UiText::underlineSymbol( i8 symbol_idx, i8 decimal_point_idx )
{
  if ( symbol_underlined < 0  &&  symbol_idx < 0 )
    return;

  MyFontStruct const * fs =
#ifdef USE_DISPLAY_SPI
      MyGraphics::fontStructFromFont( font );
#elif defined(USE_DISPLAY_I2C)
      I2cGraphics::fontStructFromFont( font );
#endif

  if ( decimal_point_idx > 0  &&  symbol_idx >= decimal_point_idx )
    symbol_idx ++;

  symbol_underlined = symbol_idx;

  u8 w0 = fs->width * scale;
  u8 h0 = fs->height * scale;

//  i16 rightest_x = attr.origin_x + len * w0;

  i16 x2 = rightest_x - w0 * symbol_idx;
  i16 x1 = x2 - w0;

  i16 y = y0 + (h + 3 * scale + h0) / 2;

#ifdef USE_DISPLAY_SPI
  gr.horizLine( x0, x0 + w, y, bk_color, isBuffered() );

  if ( symbol_idx >= 0 )
    gr.horizLine( x1, x2, y, color, isBuffered() );
#elif defined(USE_DISPLAY_I2C)
  gr.horizLine( x0, x0 + w, y, bk_color );

  if ( symbol_idx >= 0 )
    gr.horizLine( x1, x2, y, color );
#endif
}

#endif // defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)
