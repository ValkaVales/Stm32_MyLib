#include "fsmc_graphics.h"
#include "../LcdAndTouch/lcd_common_commands.h"
#include "Common/common.h"
#include "Dbg/dbg.h"
#include <math.h>
#include <string.h>


#ifdef USE_16BIT_PARALLEL_DISPLAY

FsmcGraphics::FsmcGraphics( LcdAndTouch & lcd )
  : lcd                     ( lcd )
  , screen_size             ( lcd.getScreenSize() )

#ifdef USE_SCREEN_BUFFERING
  , buf_size                ( 0 )
  , screen_buf              ( NULL )
#endif
{
#ifdef USE_SCREEN_BUFFERING
  buf_size = screen_size.width * screen_size.height;
  screen_buf = new u16[buf_size];

  logg( "screen_buf is created (buf_size %u)", buf_size );
#endif
}

FsmcGraphics::~FsmcGraphics()
{
#ifdef USE_SCREEN_BUFFERING
  delete [] screen_buf;
#endif
}

void FsmcGraphics::setAddressRect(
    u16 x0,
    u16 y0,
    u16 x1,
    u16 y1
    )
{
  // lcd should be selected already
/*!!!
  // column address set
  spi.sendCommandAnd2WordsOfData(
      CMD_COLUMN_ADRESS_SET, _TO_LITTLE_ENDIAN(x0), _TO_LITTLE_ENDIAN(x1)
      );

  // row address set
  spi.sendCommandAnd2WordsOfData(
      CMD_ROW_ADRESS_SET, _TO_LITTLE_ENDIAN(y0), _TO_LITTLE_ENDIAN(y1)
      );

  // write to RAM
  spi.sendCommand( CMD_MEMORY_WRITE );
*/
}

#ifdef USE_SCREEN_BUFFERING
void FsmcGraphics::drawPixelToBuf(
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

void FsmcGraphics::drawPixelDirect(
    i16 x,
    i16 y,
    MyColor color
    )
{
  if ( !checkPixelDirect( x, y ) )
    return;

  drawPixelDirect_NoCheck( x, y, color );
}

#ifdef USE_SCREEN_BUFFERING
void FsmcGraphics::drawPixelToBuf_NoCheck(
    i16 x,
    i16 y,
    MyColor color_le // already byte-swapped (LE)
    )
{
  screen_buf[ idxFromPoint( x, y ) ] = color_le;
}
#endif

void FsmcGraphics::drawPixelDirect_NoCheck(
    i16 x,
    i16 y,
    MyColor color
    )
{
  lcd.setCursor( x, y );
  lcd.writeRamStart();
  lcd.writeRam( color );
}

void FsmcGraphics::horizLine(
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

void FsmcGraphics::vertLine(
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
void FsmcGraphics::vertDottedBufferedLine(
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

void FsmcGraphics::drawLine(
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
}

void FsmcGraphics::hollowRect(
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
void FsmcGraphics::fillRectToBuf(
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

void FsmcGraphics::fillRectDirect(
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
  //u16 color_le = _TO_LITTLE_ENDIAN( color );
#endif

  // select target region
  lcd.setCursor( 0,  0 );
  lcd.writeRamStart();

  while ( sz-- )
    lcd.writeRam( color );
  //setAddressRect( x, y, (x + w - 1), (y + h - 1) );

#ifdef USE_18BIT_COLOR
  while ( sz-- )
    send18bitPixelDirect( color );
#else
  //!!!spi.fastTransmitOneWordAsArray( color_le, sz );
#endif
}

void FsmcGraphics::hollowCircle(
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

void FsmcGraphics::fillCircle(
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
void FsmcGraphics::fillBufferedScreen( MyColor color )
{
  fillRect( 0, 0, screen_size.width, max_height_for_buffered, color, true );
}
#endif

void FsmcGraphics::fillDirectScreen( MyColor color )
{
#ifdef USE_SCREEN_BUFFERING
  fillRect( 0, max_height_for_buffered, screen_size.width, screen_size.height - max_height_for_buffered, color, false );
#else
  fillRect( 0, 0, screen_size.width, screen_size.height, color, false );
#endif
}
/*
void FsmcGraphics::drawBitmapDirect(
    i16 x,
    i16 y,
    u16 w,
    u16 h,
    MyColor color,
    MyColor bk_color,
    u8 * bmp
    )
{
  if ( NULL == bmp )
    return;

  i16  _x = x, _y = y;
  u16 _w = w, _h = h;

  if ( !clipRect( _x, _y, _w, _h, false ) )
    return;

  i16 byteWidth = (w + 7) / 8;
  u8 byte = 0;

  u16 fg_le = _TO_LITTLE_ENDIAN( color );
  u16 bg_le = _TO_LITTLE_ENDIAN( bk_color );

  // select target region
  spi.selectLcd();
  setAddressRect( x, y, w, h );

  spi.setDataMode();

  for ( i16 j = 0; j < h; ++j, ++y )
  {
    u16 * pp = screen_buf + ((j&1) * w); // TODO: another buffer

    for ( i16 i = 0; i < w; ++i )
    {
      if ( i & 7 )
        byte <<= 1;
      else
        byte = bmp[j * byteWidth + i / 8];

      pp[i] = ( byte & 0x80 )
        ? fg_le
        : bg_le;
    }

    spi.waitForDMAtransmit();
    spi.fastTransmitWordsArray( w * 2, pp );
  }

  spi.releaseLcd();
  spi.waitForDMAtransmit();
}
*/

#ifdef USE_DIGITS_SUB_BUFFERING
void FsmcGraphics::cacheCharToBuf( TextAttr attr, char ch, u16 * buf, u8 w, u8 h )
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

void FsmcGraphics::drawCharDirect( TextAttr attr, char ch, u8 scale )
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
  setAddressRect(
      attr.origin_x,
      attr.origin_y,
      attr.origin_x + w - 1,
      attr.origin_y + h - 1
      );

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
        //!!!spi.fastTransmitWord( color );
        lcd.writeRam( color );
#endif
      }
    }
  }
}

#ifdef USE_SCREEN_BUFFERING
void FsmcGraphics::drawCharToBuf( TextAttr attr, char ch, u8 scale )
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

void FsmcGraphics::drawString(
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

i16 FsmcGraphics::printInRect(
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
  if ( was_str )
  {
    u16 was_len = strlen( was_str );
    if ( was_len != len )
      was_str = NULL;
  }

  u8 w0 = attr.font->width  * scale;
  u8 h0 = attr.font->height * scale;

  attr.origin_x = x + (w + 3*scale - len * w0) / 2; // TODO: what is 3??
  attr.origin_y = y + (h + 3*scale -       h0) / 2;

  drawString( attr, s, is_buffered, scale, was_str );

  return attr.origin_x + len * w0;
}

// ------------------------------------------------------- private functions --

MyFontStruct const * FsmcGraphics::fontStructFromFont( MyFont font )
{
  switch ( font )
  {
  case MyFont::FONT_7_10 : return &font_7x10;
  case MyFont::FONT_11_18: return &font_11x18;
  case MyFont::FONT_16_26: return &font_16x26;
  default:
    logErr( "Unknown font" );
    return NULL;
  }
}

#ifdef USE_SCREEN_BUFFERING
bool FsmcGraphics::checkPixelBuffered(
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

bool FsmcGraphics::checkPixelDirect(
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

bool FsmcGraphics::clipRect(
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

void FsmcGraphics::fillQuarterOfCircle(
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

#endif // USE_16BIT_PARALLEL_DISPLAY
