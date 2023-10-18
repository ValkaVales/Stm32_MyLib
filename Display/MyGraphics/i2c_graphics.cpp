#include "i2c_graphics.h"
#include "Common/common.h"
#include "Dbg/dbg.h"
#include <math.h>
#include <string.h>


#ifdef USE_I2C

I2cGraphics::I2cGraphics(
      LcdAndTouch & lcd
#ifdef USE_DIGITS_SUB_BUFFERING
    , MyColor text_bk_color
    , MyColor text_caching_color_1
    , MyColor text_caching_color_2
#endif
    )

  : lcd                     ( lcd )
  , i2c                     ( lcd.getI2c() )
  , screen_size             ( lcd.getScreenSize() )

  , buf_height_for_spi      ( 0 )
  , spi_buf_size            ( 0 )

#ifdef USE_SCREEN_BUFFERING
  , max_height_for_buffered ( 0 )
  , buf_size                ( 0 )
  , screen_buf              ( NULL )
#endif

  , font1_buf_for_direct    ( NULL )

#ifdef USE_DIGITS_SUB_BUFFERING
  , font3_buf               ( NULL )
  , text_caching_color_2    ( text_caching_color_2 )
#endif
{
#ifdef USE_SCREEN_BUFFERING
  calcMaxBufferedHeight();
  screen_buf = new u16[buf_size];

  logg( "screen_buf is created" );
#endif

  font1_buf_for_direct = new u16[FONT1_CHAR_SIZE];

#ifdef USE_DIGITS_SUB_BUFFERING
  font3_buf = new u16[FONT_BUFFERED_CHARS_COUNT * FONT3_CHAR_SIZE];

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
#endif
}

I2cGraphics::~I2cGraphics()
{
#ifdef USE_DIGITS_SUB_BUFFERING
  delete [] font3_buf;
#endif

  delete [] font1_buf_for_direct;

#ifdef USE_SCREEN_BUFFERING
  delete [] screen_buf;
#endif
}

#ifdef USE_SCREEN_BUFFERING
void I2cGraphics::flushBufferUsingDMA()
{
  static bool first_half = true;

  u32 block_sz;

  i2c.selectLcd();

  //
  u16 * pp = screen_buf;

  if ( max_height_for_buffered <= buf_height_for_spi ) // do not need to split the buffer to two parts
  {
    //logg( "flush entire screen.  buf_size %u   screen_size.width %d   max_height_for_buffered %u", buf_size, screen_size.width, max_height_for_buffered );
    setAddressRect( 0, 0, screen_size.width - 1, max_height_for_buffered - 1 );
    block_sz = buf_size;
  } else
  {
    if ( first_half )
    {
      setAddressRect( 0, 0, screen_size.width - 1, buf_height_for_spi - 1 );
      block_sz = spi_buf_size;
    } else
    {
      setAddressRect( 0, buf_height_for_spi, screen_size.width - 1, max_height_for_buffered - 1 );

      pp += spi_buf_size;
      block_sz = buf_size - spi_buf_size;
    }

    first_half = !first_half;
  }

  i2c.setDataMode();

  transmitColorsArray( block_sz, pp, false, true );

  //!!??i2c.releaseLcd();
}

void I2cGraphics::waitForPreviousDMA()
{
  i2c.waitForDMAtransmit();
}
#endif

// ------------------------------------------------------- exported functions --
/*
color_rgb_t I2cGraphics::rgb_wheel( u8 * pos )
{
  color_rgb_t rgb;
  u8 cur = *pos;
  *pos += 1;

  cur = 0xFF - cur;

  if ( cur < 0x55 )
  {
    rgb.red   = 0x03 * cur;
    rgb.green = 0xFF - cur * 0x03;
    rgb.blue  = 0x00;
  } else
  if ( cur < 0xAA )
  {
    cur -= 0x55;
    rgb.red   = 0xFF - cur * 0x03;
    rgb.green = 0x00;
    rgb.blue  = 0x03 * cur;
  } else
  {
    cur -= 0xAA;
    rgb.red   = 0x00;
    rgb.green = 0x03 * cur;
    rgb.blue  = 0xFF - cur * 0x03;
  }

  return rgb;
}

my_color_t I2cGraphics::color_wheel( u8 * pos )
{
  color_rgb_t rgb = rgb_wheel( pos );
  return __ILI9341_COLOR565_RGB( rgb );
}
*/
void I2cGraphics::setAddressRect(
    u16 x0,
    u16 y0,
    u16 x1,
    u16 y1
    )
{
  // lcd should be selected already

  //
  if ( lcd.hasXyShifts() )
  {
    register u16 shift_x = lcd.shiftX();
    register u16 shift_y = lcd.shiftY();

    x0 += shift_x;
    x1 += shift_x;

    y0 += shift_y;
    y1 += shift_y;
  }

  // column address set
  i2c.sendCommandAnd2WordsOfData(
      0x2A, _TO_LITTLE_ENDIAN(x0), _TO_LITTLE_ENDIAN(x1)
      );

  // row address set
  i2c.sendCommandAnd2WordsOfData(
      0x2B, _TO_LITTLE_ENDIAN(y0), _TO_LITTLE_ENDIAN(y1)
      );

  // write to RAM
  i2c.sendCommand( 0x2C );
}

void I2cGraphics::transmitColorsArray(
    u32 size,
    u16 * buf, // already byte-swapped (LE)
    bool wait,
    bool is_buffered
    )
{
  if ( 0 == size  ||  NULL == buf )
    return;

#ifdef USE_SCREEN_BUFFERING
  if ( is_buffered )
  {
    //if ( wait )
    //  i2c.waitForDMAtransmit();

    HAL_StatusTypeDef res = HAL_SPI_Transmit_DMA( i2c.getSpiHal(), (u8 *)buf, size * 2 );
    if ( res != HAL_OK )
      logg( "ERROR res %d", res );

    //HAL_DMA_GetState( i2c.getSpiHal()->hdmatx );

    if ( wait )
      i2c.waitForDMAtransmit();
  } else
#endif
  {
    i2c.fastTransmitWordsArray( buf, size );
    //HAL_SPI_Transmit( i2c.getSpiHal(), (u8*)buf, size * 2, 1000 );
  }
}

void I2cGraphics::transmitOneColorAsArray(
    u32 size,
    u16 color_le // already byte-swapped (LE)
    )
{
  if ( 0 == size )
    return;

  i2c.fastTransmitOneWordAsArray( color_le, size );
}

#ifdef USE_SCREEN_BUFFERING
void I2cGraphics::drawPixelToBuf(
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

void I2cGraphics::drawPixelDirect(
    i16 x,
    i16 y,
    MyColor color
    )
{
  if ( !checkPixelDirect( x, y ) )
    return;

  u16 color_le = _TO_LITTLE_ENDIAN( color );

  i2c.selectLcd();
  drawPixelDirect_NoCheck( x, y, color_le );
  i2c.releaseLcd();
}

#ifdef USE_SCREEN_BUFFERING
void I2cGraphics::drawPixelToBuf_NoCheck(
    i16 x,
    i16 y,
    MyColor color_le // already byte-swapped (LE)
    )
{
  screen_buf[ idxFromPoint( x, y ) ] = color_le;
}
#endif

void I2cGraphics::drawPixelDirect_NoCheck(
    i16 x,
    i16 y,
    MyColor color_le // already byte-swapped (LE)
    )
{
  setAddressRect( x, y, x + 1, y + 1 );

  i2c.sendDataWord( color_le );
}

void I2cGraphics::horizLine(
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

  fillRect( x0, y, x1 - x0, 1, color, is_buffered );
}

void I2cGraphics::vertLine(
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
    u16 h = y1 - y0;
    if ( !clipRect( x, y0, w, h, true ) )
      return;

    y1 = y0 + h;

    u16 color_le = _TO_LITTLE_ENDIAN( color );

    u16 * pp = screen_buf + idxFromPoint( x, y0 );

    while ( y0++ <= y1 )
    {
      *pp = color_le;
      pp += screen_size.width;
    }
  } else
#endif
  {
    fillRect( x, y0, 1, y1 - y0, color, false );
  }
}

#ifdef USE_SCREEN_BUFFERING
void I2cGraphics::vertDottedBufferedLine(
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

void I2cGraphics::drawLine(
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

  i2c.selectLcd();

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

  i2c.releaseLcd();
}

void I2cGraphics::hollowRect(
    i16 x,
    i16 y,
    u16 w,
    u16 h,
    MyColor color,
    bool is_buffered
    )
{
  horizLine( x,  x+w,     y, color, is_buffered );
  horizLine( x,  x+w, y+h-1, color, is_buffered );

  vertLine(     x,  y, y+h, color, is_buffered );
  vertLine( x+w-1,  y, y+h, color, is_buffered );
}

#ifdef USE_SCREEN_BUFFERING
void I2cGraphics::fillRectToBuf(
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

void I2cGraphics::fillRectDirect(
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

  u32 pixels_left = w * h;

  u32 block_sz = pixels_left;
  constrain_hi_u32( block_sz, MAX_SPI_TX_FILL_SIZE );

  // fill entire block with ordered color data
  u16 color_le = _TO_LITTLE_ENDIAN( color );

  // select target region
  i2c.selectLcd();
  setAddressRect( x, y, (x + w - 1), (y + h - 1) );

  i2c.setDataMode();

  // repeatedly send MIN(remaining-words, block-words) words of color data until
  // all rect words have been sent.
  while ( pixels_left > 0 )
  {
    constrain_hi_u32( block_sz, pixels_left );

    transmitOneColorAsArray( block_sz, color_le );

    pixels_left -= block_sz;
  }

  i2c.releaseLcd();
}

void I2cGraphics::hollowCircle(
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

void I2cGraphics::fillCircle(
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
void I2cGraphics::fillBufferedScreen( MyColor color )
{
  fillRect( 0, 0, screen_size.width, max_height_for_buffered, color, true );
}
#endif

void I2cGraphics::fillDirectScreen( MyColor color )
{
#ifdef USE_SCREEN_BUFFERING
  fillRect( 0, max_height_for_buffered, screen_size.width, screen_size.height - max_height_for_buffered, color, false );
#else
  fillRect( 0, 0, screen_size.width, screen_size.height, color, false );
#endif
}
/*
void I2cGraphics::drawBitmapDirect(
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
  i2c.selectLcd();
  setAddressRect( x, y, w, h );

  i2c.setDataMode();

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

    i2c.waitForDMAtransmit();
    transmitColorsArray( w * 2, pp, false );
  }

  i2c.releaseLcd();
  i2c.waitForDMAtransmit();
}
*/

#ifdef USE_DIGITS_SUB_BUFFERING
void I2cGraphics::cacheCharToBuf( TextAttr attr, char ch, u16 * buf, u8 w, u8 h )
{
  u16 fg_le = _TO_LITTLE_ENDIAN( attr.color );
  u16 bg_le = _TO_LITTLE_ENDIAN( attr.bk_color );

  // initialize the buffer with glyph from selected font
  u8 ch_index = glyph_index( ch );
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

void I2cGraphics::drawCharDirect( TextAttr attr, char ch, u8 scale )
{
  if ( attr.font->font != MyFont::FONT_7_10 ) // Only FONT1 is allowed to be used in DIRECT (because of the buffer size)
    return;

  // verify we have something within screen dimensions to be drawn
  i16 x = attr.origin_x;
  i16 y = attr.origin_y;
  u16 w = attr.font->width  * scale;
  u16 h = attr.font->height * scale;

  if ( !clipRect( x, y, w, h, false ) )
    return;

  u16 fg_le = _TO_LITTLE_ENDIAN( attr.color );
  u16 bg_le = _TO_LITTLE_ENDIAN( attr.bk_color );

  // initialize the buffer with glyph from selected font
  u8 ch_index = glyph_index( ch );
  u16 shift = ch_index * attr.font->height;

  u16 * pp = font1_buf_for_direct; // NOTE! Only FONT1 is allowed to be used in DIRECT

#ifdef USE_DIGITS_SUB_BUFFERING
  if ( isCachedChar( ch, attr.font->font ) )
  {
    i8 k = (ch - '0') % 10;
    if ( attr.color == text_caching_color_2 )
      k += 10;

    pp = font3_buf + (k * FONT3_CHAR_SIZE);
  } else
#endif
  {
    for ( u16 yi = 0; yi < h; ++yi )
    {
      u32 gl = (u32)attr.font->glyph[shift + (yi / scale)];

      for ( u16 xi = 0; xi < w; ++xi )
      {
        *pp++ = ((gl << (xi / scale)) & 0x8000)
          ? fg_le
          : bg_le;
      }
    }

    pp = font1_buf_for_direct;
  }

  // select target region
  i2c.selectLcd();

  setAddressRect(
      attr.origin_x,
      attr.origin_y,
      attr.origin_x + w - 1,
      attr.origin_y + h - 1
      );

  //
  u32 pixels_left = w * h;

  u32 block_sz = pixels_left;
  constrain_hi_u32( block_sz, MAX_SPI_TX_FILL_SIZE );

  //
  i2c.setDataMode();

  while ( pixels_left > 0 )
  {
    constrain_hi_u32( block_sz, pixels_left );

    transmitColorsArray( block_sz, pp, true, false );

    pixels_left -= block_sz;
    pp += block_sz;
  }

  i2c.releaseLcd();
}

#ifdef USE_SCREEN_BUFFERING
void I2cGraphics::drawCharToBuf( TextAttr attr, char ch, u8 scale )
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
  u8 ch_index = glyph_index( ch );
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

void I2cGraphics::drawString(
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

  while ( 1 )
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

i16 I2cGraphics::printInRect(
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

  attr.origin_x = x + (w + 3*scale - len * w0) / 2;
  attr.origin_y = y + (h + 3*scale -       h0) / 2;

  drawString( attr, s, is_buffered, scale, was_str );

  return attr.origin_x + len * w0;
}

// ------------------------------------------------------- private functions --

MyFontStruct const * I2cGraphics::fontStructFromFont( MyFont font )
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
bool I2cGraphics::checkPixelBuffered(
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

bool I2cGraphics::checkPixelDirect(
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

bool I2cGraphics::clipRect(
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

void I2cGraphics::fillQuarterOfCircle(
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

#ifdef USE_SCREEN_BUFFERING
void I2cGraphics::calcMaxBufferedHeight()
{
  u16 h = 35u;//!!! 190u; // TODO
  max_height_for_buffered = min2( screen_size.height, h );

  u16 h_spi = MAX_SPI_TX_FILL_SIZE / screen_size.width;
  buf_height_for_spi = min2( screen_size.height, h_spi );

  buf_size = screen_size.width * max_height_for_buffered;
  spi_buf_size = screen_size.width * buf_height_for_spi;

  logg( "max_height_for_buffered %u   buf_size     %u", max_height_for_buffered, buf_size     );
  logg( "buf_height_for_spi      %u   spi_buf_size %u", buf_height_for_spi     , spi_buf_size );
}
#endif

#endif // USE_I2C
