#include "ui_self_scrolling_text.h"


UiSelfScrollingText::UiSelfScrollingText(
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

    MyFont font,
    GrFlags flags,

    bool show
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
  , flags ( flags )

  , max_lines_count ( 0 )
  , font_height ( 1 )
  , redraw_bk ( true )
{
  MyFontStruct const * mfs = gr.fontStructFromFont( font );
  font_height = mfs->height;

  max_lines_count = h / font_height;

  if ( show )
    redraw();
}

UiSelfScrollingText::~UiSelfScrollingText()
{
}

void UiSelfScrollingText::drawBk()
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

void UiSelfScrollingText::redraw( bool force_redraw_bk )
{
  if ( redraw_bk || force_redraw_bk )
    drawBk();

  redraw_bk = false;
  u16 y = y0;

  for ( vector<string>::const_iterator it = lines.begin(); it != lines.end(); ++it )
  {
    char const * s = it->c_str();

#ifdef USE_DISPLAY_SPI
    gr.printInRect( x0, y, w, font_height, color, bk_color, s, font, isBuffered() );
#elif defined(USE_DISPLAY_I2C)
    gr.printInRect( x0, y, w, font_height, color, bk_color, s, font, true ); // TODO: use 'fast' parameter, if needed!
#endif

    y += font_height;
  }
}

void UiSelfScrollingText::addTextLine( char const * s )
{
  if ( lines.size() >= max_lines_count )
  {
    redraw_bk = true;
    lines.erase( lines.begin() );
  }

  lines.push_back( s );
}

