#include "ui_self_scrolling_text.h"
#include "Dbg/dbg.h"

const u8 DELIMITER_WIDTH = 5;


#if defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)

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

  , max_lines_count         ( 0 )
  , cur_line_idx_on_screen  ( 0 )

  , max_str_len ( 0 )
  , font_height ( 1 )

  , prev_delimiter_y  ( 0 )
  , delimiter_width   ( DELIMITER_WIDTH )

  //, redraw_bk ( true )
{
  MyFontStruct const * mfs = fontStructFromFont( font );
  font_height = mfs->height;

  max_lines_count = h / font_height;
  max_str_len     = w / mfs->width;

  logg( "UiSelfScrollingText ctor()   max_lines_count %d   max_str_len %d   font_height %d", max_lines_count, max_str_len, font_height );

  if ( show )
    redraw();
}

UiSelfScrollingText::~UiSelfScrollingText()
{
}

void UiSelfScrollingText::drawBk()
{
  gr.fillRect( x0, y0, w, h, bk_color, isBuffered() );

  if ( border_color != bk_color )
    gr.hollowRect ( x0, y0, w, h, border_color, isBuffered() );
}

void UiSelfScrollingText::drawOneLine( int y, char const * s, char const * prev_s )
{
#ifdef USE_DISPLAY_SPI
  gr.printInRect( x0, y, w, font_height, color, bk_color, s, font, isBuffered(), 1, prev_s );
#elif defined(USE_DISPLAY_I2C)
  gr.printInRect( x0, y, w, font_height, color, bk_color, s, font, true           , prev_s );
#endif
}

void UiSelfScrollingText::drawCurLineDelimiter( int y )
{
  u16 x2 = x0 + w;

  gr.horizLine( x0, x0 + delimiter_width, prev_delimiter_y, bk_color, isBuffered() );
  gr.horizLine( x2 - delimiter_width, x2, prev_delimiter_y, bk_color, isBuffered() );

  prev_delimiter_y = y;

  gr.horizLine( x0, x0 + delimiter_width, y, color, isBuffered() );
  gr.horizLine( x2 - delimiter_width, x2, y, color, isBuffered() );
}

void UiSelfScrollingText::redraw( bool force_redraw_bk )
{
  if ( force_redraw_bk ) // || redraw_bk
  {
    drawBk();

    //redraw_bk = false;
    u16 y = y0;

    for ( vector<string>::const_iterator it = lines.begin(); it != lines.end(); ++it )
    {
      char const * s = it->c_str();
      drawOneLine( y, s );
      y += font_height;
    }

    drawCurLineDelimiter( y );
    return;
  }

  // redraw just one current line
  if ( !lines.size() )
    return;

  u16 y = y0 + cur_line_idx_on_screen * font_height;
  char const * s = lines.back().c_str();

  drawOneLine( y, s, prev_line_behind_cur_line.c_str() );
  drawCurLineDelimiter( y + font_height );
}

void UiSelfScrollingText::clear()
{
  lines.clear();
  redraw( true );
}

void UiSelfScrollingText::addTextLine( char const * s, bool should_redraw )
{
  //logg( "UiSelfScrollingText::addTextLine( %s )", s );
  logg( "%s", s );

  if ( lines.size() >= max_lines_count )
  {
    //redraw_bk = true;
    prev_line_behind_cur_line = *(lines.begin());
    lines.erase( lines.begin() ); // TODO: make it faster!
  }

  string str( s );
  if ( str.length() > max_str_len )
    str = str.substr( 0, max_str_len );

  lines.push_back( str );

  if ( should_redraw )
    redraw();

  if ( ++cur_line_idx_on_screen >= max_lines_count )
    cur_line_idx_on_screen = 0;
}

#endif // defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)
