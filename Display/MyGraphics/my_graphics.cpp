#include "my_graphics.h"
#include "../LcdAndTouch/lcd_common_commands.h"
#include "Common/common.h"
#include "Dbg/dbg.h"
#include <math.h>
#include <string.h>


#ifdef USE_DISPLAY_SPI

MyGraphics::MyGraphics(
      LcdAndTouch & lcd
#ifdef USE_DIGITS_SUB_BUFFERING
    , MyColor text_bk_color
    , MyColor text_caching_color_1
    , MyColor text_caching_color_2
#endif
    )

  : lcd                     ( lcd )
  , spi                     ( lcd.getSpi() )
  , screen_size             ( lcd.getScreenSize() )

  , buf_height_for_spi      ( 0 )
  , spi_buf_size            ( 0 )

#ifdef USE_SCREEN_BUFFERING
  , max_height_for_buffered ( 0 )
  , buf_size                ( 0 )
  , screen_buf              ( NULL )
#endif

#ifdef USE_DIGITS_SUB_BUFFERING
  , font3_buf               ( NULL )
  , text_caching_color_2    ( text_caching_color_2 )
#endif
{
#ifdef USE_SCREEN_BUFFERING
  calcMaxBufferedHeight();
  screen_buf = new u16[buf_size];

  logg( "screen_buf is created (buf_size %u)", buf_size );
#endif

#ifdef USE_DIGITS_SUB_BUFFERING
  u16 sz = FONT_BUFFERED_CHARS_COUNT * FONT3_CHAR_SIZE;
  logg( "sz %u", sz );
  font3_buf = new u16[sz];
  logg( "font3_buf is created" );

  for ( i8 i = 0; i < FONT_BUFFERED_CHARS_COUNT; ++i )
  {
    char c = '0' + (i % 10);

    TextAttr attr;
    attr.font     = fontStructFromFont( MyFont::FONT_16_26 );
    attr.bk_color = text_bk_color;
    attr.color    = (i / 10) ? text_caching_color_2 : text_caching_color_1;

    attr.origin_x = 0;
    attr.origin_y = 0;

    cacheCharToBuf( attr, c, font3_buf + (i * FONT3_CHAR_SIZE), 16, 26 );
  }
  logg( "chars are cached" );
#endif
}

MyGraphics::~MyGraphics()
{
#ifdef USE_DIGITS_SUB_BUFFERING
  delete [] font3_buf;
#endif

#ifdef USE_SCREEN_BUFFERING
  delete [] screen_buf;
#endif
}

#ifdef USE_SCREEN_BUFFERING
void MyGraphics::flushBufferUsingDMA()
{
  static bool first_half = true;

  u32 block_sz;

  spi.selectLcd();

  //
  u16 * pp = screen_buf;

  if ( max_height_for_buffered <= buf_height_for_spi ) // do not need to split the buffer to two parts
  {
    //logg( "flush entire screen.  buf_size %u   screen_size.width %d   max_height_for_buffered %u", buf_size, screen_size.width, max_height_for_buffered );
    lcd.setWindow( 0, 0, screen_size.width - 1, max_height_for_buffered - 1 );
    block_sz = buf_size;
  } else
  {
    if ( first_half )
    {
      lcd.setWindow( 0, 0, screen_size.width - 1, buf_height_for_spi - 1 );
      block_sz = spi_buf_size;
    } else
    {
      lcd.setWindow( 0, buf_height_for_spi, screen_size.width - 1, max_height_for_buffered - 1 );

      pp += spi_buf_size;
      block_sz = buf_size - spi_buf_size;
    }

    first_half = !first_half;
  }

  spi.setDataMode();
  spi.transmitDMA( block_sz, pp );

  //!!??spi.releaseLcd();
}

void MyGraphics::waitForPreviousDMA()
{
  spi.waitForDMAtransmit();
}
#endif

#ifdef USE_SCREEN_BUFFERING
void MyGraphics::drawPixelToBuf(
    i16 x,
    i16 y,
    MyColor color
    )
{
  if ( !checkPixelBuffered( x, y ) )
    return;

  u16 color_le = _TO_LITTLE_ENDIAN( color );

  screen_buf[ idxFromPoint( x, y ) ] = color_le;
}
#endif

void MyGraphics::drawPixelDirect(
    i16 x,
    i16 y,
    MyColor color
    )
{
  if ( !checkPixelDirect( x, y ) )
    return;

  u16 color_le = _TO_LITTLE_ENDIAN( color );

  spi.selectLcd();
  drawPixelDirect_NoCheck( x, y, color_le );
  spi.releaseLcd();
}

#ifdef USE_SCREEN_BUFFERING
void MyGraphics::drawPixelToBuf_NoCheck(
    i16 x,
    i16 y,
    MyColor color_le // already byte-swapped (LE)
    )
{
  screen_buf[ idxFromPoint( x, y ) ] = color_le;
}
#endif

void MyGraphics::drawPixelDirect_NoCheck(
    i16 x,
    i16 y,
    MyColor color_le // already byte-swapped (LE)
    )
{
  //lcd.setCursor( x, y );
  lcd.setWindow( x, y, x + 1, y + 1 );

#ifdef USE_18BIT_COLOR
  u16 color = _TO_LITTLE_ENDIAN( color_le ); // TODO: optimize

  spi.setDataMode();
  send18bitPixelDirect( color );
#else
  spi.sendDataWord( color_le );
#endif
}

#ifdef USE_18BIT_COLOR
void MyGraphics::send18bitPixelDirect( MyColor color )
{
  u8 r = (color & 0xF800) >> 11;
  u8 g = (color & 0x07E0) >> 5;
  u8 b =  color & 0x001F;

  r = (r * 255) / 31;
  g = (g * 255) / 63;
  b = (b * 255) / 31;

  spi.fastTransmitThreeBytes( r, g, b );
}
#endif

void MyGraphics::horizLine(
    i16 x0,
    i16 x1,
    i16 y,
    MyColor color,
    bool is_buffered
    )
{
  if ( x0 > x1 )
  {
    i16 tmp = x0;
    x0 = x1;
    x1 = tmp;
  }

  fillRect( x0, y, x1 - x0 + 1, 1, color, is_buffered );
}

void MyGraphics::vertLine(
    i16 x,
    i16 y0,
    i16 y1,
    MyColor color,
    bool is_buffered
    )
{
  if ( y0 > y1 )
  {
    i16 tmp = y0;
    y0 = y1;
    y1 = tmp;
  }

#ifdef USE_SCREEN_BUFFERING
  if ( is_buffered )
  {
    u16 w = 1;
    u16 h = y1 - y0 + 1;
    if ( !clipRect( x, y0, w, h, true ) )
      return;

    y1 = y0 + h;

    u16 color_le = _TO_LITTLE_ENDIAN( color );

    u16 * pp = screen_buf + idxFromPoint( x, y0 );

    while ( y0++ < y1 )
    {
      *pp = color_le;
      pp += screen_size.width;
    }
  } else
#endif
  {
    fillRect( x, y0, 1, y1 - y0 + 1, color, false );
  }
}

#ifdef USE_SCREEN_BUFFERING
void MyGraphics::vertDottedBufferedLine(
    i16 x,
    i16 y0,
    i16 y1,
    MyColor color
    )
{
  if ( y0 > y1 )
  {
    i16 tmp = y0;
    y0 = y1;
    y1 = tmp;
  }

  u16 w = 1;
  u16 h = y1 - y0;
  if ( !clipRect( x, y0, w, h, true ) )
    return;

  y1 = y0 + h;

  u16 color_le = _TO_LITTLE_ENDIAN( color );

  u16 * pp = screen_buf + idxFromPoint( x, y0 );

  const i16 STEP = 2;
  while ( true )
  {
    y0 += STEP;
    if ( y0 > y1 )
      break;

    *pp = color_le;
    pp += screen_size.width * STEP;
  }
}
#endif

void MyGraphics::drawLine(
    i16 x0,
    i16 y0,
    i16 x1,
    i16 y1,
    MyColor color,
    bool is_buffered
    )
{
  i16 dx = x1 - x0;
  i16 dy = y1 - y0;

  if ( 0 == dx )
  {
    // vertical line
    if ( 0 != dy )
      vertLine( x0, y0, y1, color, is_buffered );
    return;
  }

  if ( 0 == dy )
  {
    // horizontal line
    if ( 0 != dx )
      horizLine( x0, x1, y0, color, is_buffered );
    return;
  }

  bool is_steep = abs(dy) > abs(dx);
  if ( is_steep )
  {
    __SWAP( i16, x0, y0 );
    __SWAP( i16, x1, y1 );
  }

  if ( x0 > x1 )
  {
    __SWAP( i16, x0, x1 );
    __SWAP( i16, y0, y1 );
  }

  dx = x1 - x0;
  dy = abs( y1 - y0 );

  u16 color_le = _TO_LITTLE_ENDIAN( color );

  i16 err = dx >> 1;
  i16 step = (y0 < y1) ? 1 : -1;

  i16 ww = screen_size.width;
#ifdef USE_SCREEN_BUFFERING
  i16 h1 = is_buffered ?                       0 : max_height_for_buffered;
  i16 h2 = is_buffered ? max_height_for_buffered : screen_size.height;
#else
  i16 h1 = 0;
  i16 h2 = screen_size.height;// SCREEN_H2;
#endif

  spi.selectLcd();

  register i16 curx = x0;
  register i16 cury = y0;

  while ( curx <= x1 )
  {
    register i16 x;
    register i16 y;

    if ( is_steep )
    {
      x = cury;
      y = curx;
    } else
    {
      x = curx;
      y = cury;
    }

    // continue algorithm even if current pixel is outside of screen
    // bounds, so that the line is drawn at correct position once
    // it actually enters screen bounds (if ever).
    if ( (x >=  0) && (x < ww) &&
         (y >= h1) && (y < h2)
         )
    {
#ifdef USE_SCREEN_BUFFERING
      if ( is_buffered )
        drawPixelToBuf_NoCheck( x, y, color_le );
      else
#endif
        drawPixelDirect_NoCheck( x, y, color_le );
    }

    err -= dy;
    if ( err < 0 )
    {
      cury += step;
      err += dx;
    }

    ++curx;
  }

  spi.releaseLcd();
}

void MyGraphics::hollowRect(
    i16 x,
    i16 y,
    u16 w,
    u16 h,
    MyColor color,
    bool is_buffered
    )
{
  i16 x2 = x + w - 1;
  i16 y2 = y + h - 1;

  horizLine( x, x2, y , color, is_buffered );
  horizLine( x, x2, y2, color, is_buffered );

  vertLine( x , y, y2, color, is_buffered );
  vertLine( x2, y, y2, color, is_buffered );
}

#ifdef USE_SCREEN_BUFFERING
void MyGraphics::fillRectToBuf(
    i16 x,
    i16 y,
    u16 w,
    u16 h,
    MyColor color
    )
{
  // verify we have something within screen dimensions to be drawn
  if ( !clipRect( x, y, w, h, true ) )
    return;

  i16 y2 = y + h;

  u16 color_le = _TO_LITTLE_ENDIAN( color );

  while ( y < y2 )
  {
    u16 * pp = screen_buf + idxFromPoint( x, y++ );

    for ( i16 i = 0; i < w; ++i )
      *pp++ = color_le;
  }
}
#endif

void MyGraphics::fillRectDirect(
    i16 x,
    i16 y,
    u16 w,
    u16 h,
    MyColor color
    )
{
  // verify we have something within screen dimensions to be drawn
  if ( !clipRect( x, y, w, h, false ) )
    return;

  u32 sz = w * h;

  // fill entire block with ordered color data
#ifndef USE_18BIT_COLOR
  u16 color_le = _TO_LITTLE_ENDIAN( color );
#endif

  // select target region
  spi.selectLcd();
  lcd.setWindow( x, y, (x + w - 1), (y + h - 1) );

  spi.setDataMode();

#ifdef USE_18BIT_COLOR
  while ( sz-- )
    send18bitPixelDirect( color );
#else
  spi.fastTransmitOneWordAsArray( color_le, sz );
#endif

  spi.releaseLcd();
}

void MyGraphics::hollowCircle(
    i16 x,
    i16 y,
    i16 r,
    MyColor color,
    bool is_buffered
    )
{
  i16 f  = 1 - r;
  i16 fx = 1;
  i16 fy = -2 * r;
  i16 ix = 0;
  i16 iy = r;

  drawPixel( x, y + r, color, is_buffered );
  drawPixel( x, y - r, color, is_buffered );
  drawPixel( x + r, y, color, is_buffered );
  drawPixel( x - r, y, color, is_buffered );

  while ( ix < iy )
  {
    if ( f >= 0 )
    {
      iy--;
      fy += 2;
      f += fy;
    }

    ix++;
    fx += 2;
    f += fx;

    drawPixel( x + ix, y + iy, color, is_buffered );
    drawPixel( x - ix, y + iy, color, is_buffered );
    drawPixel( x + ix, y - iy, color, is_buffered );
    drawPixel( x - ix, y - iy, color, is_buffered );
    drawPixel( x + iy, y + ix, color, is_buffered );
    drawPixel( x - iy, y + ix, color, is_buffered );
    drawPixel( x + iy, y - ix, color, is_buffered );
    drawPixel( x - iy, y - ix, color, is_buffered );
  }
}

void MyGraphics::fillCircle(
    i16 x,
    i16 y,
    i16 r,
    MyColor color,
    bool is_buffered
    )
{
  vertLine( x, y - r, (y - r) + (2 * r) + 1, color, is_buffered );
  fillQuarterOfCircle( x, y, r, 3, 0, color, is_buffered );
}

#ifdef USE_SCREEN_BUFFERING
void MyGraphics::fillBufferedScreen( MyColor color )
{
  fillRectToBuf( 0, 0, screen_size.width, max_height_for_buffered, color );
}
#endif

void MyGraphics::fillDirectScreen( MyColor color )
{
#ifdef USE_SCREEN_BUFFERING
  fillRectDirect( 0, max_height_for_buffered, screen_size.width, screen_size.height - max_height_for_buffered, color );
#else
  fillRectDirect( 0, 0, screen_size.width, screen_size.height, color );
#endif
}

void MyGraphics::drawBitmapDirect(
    i16 x,
    i16 y,
    u16 w,
    u16 h,
    u8 * bmp
    )
{
  if ( NULL == bmp )
    return;

  i16 _x = x;
  i16 _y = y;
  u16 _w = w;
  u16 _h = h;

  if ( !clipRect( _x, _y, _w, _h, false ) )
    return;

  // select target region
  spi.selectLcd();
  lcd.setWindow( x, y, w, h );

  spi.setDataMode();

  spi.sendDataArray( w * h * 2, bmp );
/*
  u8 * pp = bmp;
  for ( i16 j = 0; j < h; ++j )
  {
    //u16 * pp = screen_buf + ((j&1) * w); // TODO: another buffer
    spi.sendDataArray( w * 2, pp );
    pp += w * 2;
*/
/*
    for ( i16 i = 0; i < w; ++i )
#ifdef USE_18BIT_COLOR
      send18bitPixelDirect( color );
#else
      spi.fastTransmitWord( color );
#endif
*/
//  }

  spi.releaseLcd();
}


#ifdef USE_DIGITS_SUB_BUFFERING
void MyGraphics::cacheCharToBuf( TextAttr attr, char ch, u16 * buf, u8 w, u8 h )
{
  u16 fg_le = _TO_LITTLE_ENDIAN( attr.color );
  u16 bg_le = _TO_LITTLE_ENDIAN( attr.bk_color );

  // initialize the buffer with glyph from selected font
  u8 ch_index = glyphIndex( ch );
  u16 shift = ch_index * attr.font->height;

  const i8 scale = 1;

  for ( u8 yi = 0; yi < h; ++yi )
  {
    u32 gl = (u32)attr.font->glyph[shift + (yi / scale)];

    for ( u8 xi = 0; xi < w; ++xi )
    {
      *buf++ = ((gl << (xi / scale)) & 0x8000)
        ? fg_le
        : bg_le;
    }
  }
}

bool isCachedChar( char ch, MyFont font )
{
  return ch >= '0' && ch <= '9' && font == MyFont::FONT_16_26;
}
#endif

void MyGraphics::drawCharDirect( TextAttr attr, char ch, u8 scale )
{
  // verify we have something within screen dimensions to be drawn
  i16 x = attr.origin_x;
  i16 y = attr.origin_y;
  u16 w = attr.font->width  * scale;
  u16 h = attr.font->height * scale;

  if ( !clipRect( x, y, w, h, false ) )
    return;

#ifdef USE_18BIT_COLOR
  u16 fg_le = attr.color;
  u16 bg_le = attr.bk_color;
#else
  u16 fg_le = _TO_LITTLE_ENDIAN( attr.color );
  u16 bg_le = _TO_LITTLE_ENDIAN( attr.bk_color );
#endif

  // initialize the buffer with glyph from selected font
  u8 ch_index = glyphIndex( ch );
  u16 shift = ch_index * attr.font->height;

  // select target region
  spi.selectLcd();

  lcd.setWindow(
      attr.origin_x,
      attr.origin_y,
      attr.origin_x + w - 1,
      attr.origin_y + h - 1
      );

  spi.setDataMode();

#ifdef USE_DIGITS_SUB_BUFFERING
  if ( isCachedChar( ch, attr.font->font ) )
  {
    i8 k = (ch - '0') % 10;
    if ( attr.color == text_caching_color_2 )
      k += 10;

    u8 * pp = (u8*)(font3_buf + (k * FONT3_CHAR_SIZE));
    spi.sendDataArray( w * h * 2, pp );
  } else
#endif
  {

    for ( u16 yi = 0; yi < h; ++yi )
    {
      u32 gl = (u32)attr.font->glyph[shift + (yi / scale)];

      for ( u16 xi = 0; xi < w; ++xi )
      {
        u16 color = ((gl << (xi / scale)) & 0x8000)
                ? fg_le
                : bg_le;

#ifdef USE_18BIT_COLOR
        send18bitPixelDirect( color );
#else
        spi.fastTransmitWord( color );
#endif
      }
    }
  }

  spi.releaseLcd();
}

#ifdef USE_SCREEN_BUFFERING
void MyGraphics::drawCharToBuf( TextAttr attr, char ch, u8 scale )
{
  // verify we have something within screen dimensions to be drawn
  i16 x = attr.origin_x;
  i16 y = attr.origin_y;
  u16 w = attr.font->width  * scale;
  u16 h = attr.font->height * scale;

  if ( !clipRect( x, y, w, h, true ) )
    return;

  u16 fg_le = _TO_LITTLE_ENDIAN( attr.color );
  u16 bg_le = _TO_LITTLE_ENDIAN( attr.bk_color );

  // initialize the buffer with glyph from selected font
  u8 ch_index = glyphIndex( ch );
  u16 shift = ch_index * attr.font->height;

  u16 * pp = screen_buf + idxFromPoint( x, y );

  for ( u16 yi = 0; yi < h; ++yi )
  {
    u32 gl = (u32)attr.font->glyph[shift + (yi / scale)];

    for ( u16 xi = 0; xi < w; ++xi )
    {
      *pp++ = ((gl << (xi / scale)) & 0x8000)
        ? fg_le
        : bg_le;
    }

    pp += (screen_size.width - w);
  }
}
#endif

void MyGraphics::drawString(
    TextAttr attr,
    const char * str,
    bool is_buffered,
    u8 scale,
    const char * was_str
    )
{
  i16 cur_x   = attr.origin_x;
  i16 cur_y   = attr.origin_y;
  i16 start_x = attr.origin_x;

  u8 w = attr.font->width  * scale;
  u8 h = attr.font->height * scale;

  //logg( "drawString( '%s' )", str );

#ifdef USE_SCREEN_BUFFERING
  //i16 h1 = is_buffered ?                     0 : max_height_for_buffered;
  i16 h2 = is_buffered ? max_height_for_buffered : screen_size.height;
#else
  //i16 h1 = 0;
  i16 h2 = screen_size.height;
#endif

  while ( true )
  {
    char ch = *str++;
    if ( !ch )
      break;

    switch ( ch )
    {
    case '\r':
      cur_x = start_x;
      break;
    case '\n':
      cur_y += h;
      cur_x = start_x;
      break;
    default:
      if ( cur_x >= screen_size.width - w )
        continue;

      if ( cur_y >= h2 - h )
        return;

      bool draw_char = true;
      if ( was_str )
      {
        char was_ch = *was_str++;
        if ( was_ch == ch )
          draw_char = false;
      }

      if ( draw_char )
      {
        attr.origin_x = cur_x;
        attr.origin_y = cur_y;

        drawChar( attr, ch, scale, is_buffered );
      }

      cur_x += w;
      break;
    }
  }
}

i16 MyGraphics::printInRect(
    i16 x,
    i16 y,
    i16 w,
    i16 h,
    MyColor color,
    MyColor bk_color,
    char const * s,
    MyFont font,
    bool is_buffered,
    u8 scale,
    char const * was_str
    )
{
  TextAttr attr;
  attr.font     = fontStructFromFont( font );
  attr.bk_color = bk_color;
  attr.color    = color;

  u16 len = strlen( s );

  u8 w0 = attr.font->width  * scale;
  u8 h0 = attr.font->height * scale;
  u16 str_width = len * w0;

  u16 strange_const = 3*scale; // TODO: what is 3??
  attr.origin_x = x + (w + strange_const - str_width) / 2;
  attr.origin_y = y + (h + strange_const -        h0) / 2;

  if ( was_str )
  {
    u16 was_len = strlen( was_str );
    if ( was_len != len )
    {
      // fill extra background, if needed
      if ( was_len > len )
      {
        i16 was_x  = x + (w + strange_const - was_len * w0) / 2;
        u16 mini_w = attr.origin_x - was_x;

        //logg( "MyGraphics::printInRect( x %u, y %u, w %u, h %u )   len %u   was_len %u   str_width %u    attr.origin_x %d   was_x %d   mini_w %u", x, y, w, h,  len, was_len, str_width,  attr.origin_x, was_x, mini_w );

        fillRect( was_x                    , y, mini_w, h0, bk_color, is_buffered );
        fillRect( attr.origin_x + str_width, y, mini_w, h0, bk_color, is_buffered );
      }

      //
      was_str = NULL;
    }
  }

  drawString( attr, s, is_buffered, scale, was_str );

  return attr.origin_x + str_width;
}

// ------------------------------------------------------- private functions --

MyFontStruct const * MyGraphics::fontStructFromFont( MyFont font )
{
  switch ( font )
  {
#ifdef USE_FONT_6X8
  case MyFont::FONT_6_8  : return &font_6x8;
#endif
#ifdef USE_FONT_7x10
  case MyFont::FONT_7_10 : return &font_7x10;
#endif
#ifdef USE_FONT_11x18
  case MyFont::FONT_11_18: return &font_11x18;
#endif
#ifdef USE_FONT_16x24
  case MyFont::FONT_16_24: return &font_16x24;
#endif
#ifdef USE_FONT_16x26
  case MyFont::FONT_16_26: return &font_16x26;
#endif
  default:
    logErr( "Unknown font" );
    return NULL;
  }
}

#ifdef USE_SCREEN_BUFFERING
bool MyGraphics::checkPixelBuffered(
    i16 x,
    i16 y
    )
{
  if ( x < 0 || y < 0 )
    return false;

  if ( x >= screen_size.width || y >= max_height_for_buffered )
    return false;

  return true;
}
#endif

bool MyGraphics::checkPixelDirect(
    i16 x,
    i16 y
    )
{
#ifdef USE_SCREEN_BUFFERING
  if ( x < 0 || y < max_height_for_buffered )
    return false;
#else
  if ( x < 0 || y < 0 )
    return false;
#endif

  if ( x >= screen_size.width || y >= screen_size.height )
    return false;

  return true;
}

bool MyGraphics::clipRect(
    i16 & x,
    i16 & y,
    u16 & w,
    u16 & h,
    bool is_buffered
    )
{
#ifdef USE_SCREEN_BUFFERING
  i16 h1 = is_buffered ?                       0 : max_height_for_buffered;
  i16 h2 = is_buffered ? max_height_for_buffered : screen_size.height;
#else
  i16 h1 = 0;
  i16 h2 = screen_size.height;
#endif

  if ( x >= screen_size.width || y >= h2 )
    return false;

  if ( !w || !h )
    return false;

  if ( x < 0 )
  {
    w += x;
    x = 0;
  }

  if ( y < h1 )
  {
    h -= h1 - y;
    y = h1;
  }

  if ( x + w > screen_size.width )
    w = screen_size.width - x;

  if ( y + h > h2 )
    h = h2 - y;

  return true;
}

void MyGraphics::fillQuarterOfCircle(
    i16 x,
    i16 y,
    i16 r,
    u8 corners,
    i16 delta,
    MyColor color,
    bool is_buffered
    )
{
  i16 f = 1 - r;
  i16 fx = 1;
  i16 fy = -2 * r;
  i16 ix = 0;
  i16 iy = r;
  i16 px = ix;
  i16 py = iy;
  i16 tx;
  i16 ty;

  delta += 1;

  while ( ix < iy )
  {
    if ( f >= 0 )
    {
      iy--;
      fy += 2;
      f += fy;
    }

    ix++;
    fx += 2;
    f += fx;

    if ( ix < (iy + 1) )
    {
      if ( corners & 1 )
      {
        tx = x + ix;
        ty = y - iy;
        vertLine( tx, ty, ty + 2 * iy + delta, color, is_buffered );
      }
      if ( corners & 2 )
      {
        tx = x - ix;
        ty = y - iy;
        vertLine( tx, ty, ty + 2 * iy + delta, color, is_buffered );
      }
    }

    if ( iy != py )
    {
      if ( corners & 1 )
      {
        tx = x + py;
        ty = y - px;
        vertLine( tx, ty, ty + 2 * px + delta, color, is_buffered );
      }
      if ( corners & 2 )
      {
        tx = x - py;
        ty = y - px;
        vertLine( tx, ty, ty + 2 * px + delta, color, is_buffered );
      }
      py = iy;
    }

    px = ix;
  }
}

/* TODO:
void setScrollArea( u16 topFixedArea, u16 bottomFixedArea )
{
  ILI9488_SendCommand(0x33); // Vertical scroll definition
  ILI9488_SendData(topFixedArea >> 8);
  ILI9488_SendData(topFixedArea);
  ILI9488_SendData((height - topFixedArea - bottomFixedArea) >> 8);
  ILI9488_SendData(height - topFixedArea - bottomFixedArea);
  ILI9488_SendData(bottomFixedArea >> 8);
  ILI9488_SendData(bottomFixedArea);
}

void scroll( u16 pixels )
{
  ILI9488_SendCommand(0x37); // Vertical scrolling start address
  ILI9488_SendData(pixels >> 8);
  ILI9488_SendData(pixels);
}
*/

#ifdef USE_SCREEN_BUFFERING
void MyGraphics::calcMaxBufferedHeight()
{
  max_height_for_buffered = min2( screen_size.height, MAX_BUFFERED_HEIGHT );

  u16 h_spi = MAX_SPI_TX_FILL_SIZE / screen_size.width;
  buf_height_for_spi = min2( screen_size.height, h_spi );

  buf_size     = screen_size.width * max_height_for_buffered;
  spi_buf_size = screen_size.width * buf_height_for_spi;

  logg( "max_height_for_buffered %u   buf_size     %u", max_height_for_buffered, buf_size     );
  logg( "buf_height_for_spi      %u   spi_buf_size %u", buf_height_for_spi     , spi_buf_size );
}
#endif

#endif // USE_DISPLAY_SPI
