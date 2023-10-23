#include "i2c_graphics.h"
#include "Common/common.h"
#include "Dbg/dbg.h"
#include <math.h>
#include <string.h>


#ifdef USE_I2C

I2cGraphics::I2cGraphics( LcdAndTouch & lcd )
  : lcd                     ( lcd )
  , i2c                     ( lcd.getI2c() )
  , screen_size             ( lcd.getScreenSize() )

  , buf_size                ( screen_size.width * screen_size.height / 8 + 1 )
  , screen_buf              ( NULL )

#ifdef USE_FAST_INVERSED_FONT_6X8
  , inversed_font_data_6x8  ( NULL )
#endif
{
  screen_buf = new u8[buf_size];
  logg( "screen_buf is created" );

#ifdef USE_FAST_INVERSED_FONT_6X8
  generateInversedFont6x8();
#endif

  //startDmaUpdating();
}

I2cGraphics::~I2cGraphics()
{
  delete [] screen_buf;
}

#define SSD1306_I2C_ADDR         0x78
/*
void I2cGraphics::startDmaUpdating()
{
  //DATA;
  DMA1_Channel6->CCR&=~(DMA_CCR1_EN);//Выключить DMA
  DMA1_Channel6->CPAR=SSD1306_I2C_ADDR;
  DMA1_Channel6->CMAR=(uint32_t)screen_buf;//Адрес данных
  DMA1_Channel6->CNDTR=buf_size;
  DMA1->IFCR&=~(DMA_IFCR_CGIF3);

  //CS_RES;//Выбор устройства на шине
  DMA1_Channel6->CCR|=DMA_CCR1_CIRC;//Циклический режим DMA
  DMA1_Channel6->CCR|=DMA_CCR1_EN;//Включить DMA
}

void I2cGraphics::stopDmaUpdating()
{
  //CS_SET;//Дезактивация устройства на шине
  DMA1_Channel6->CCR&=~(DMA_CCR1_EN);//Выключить DMA
  DMA1_Channel6->CCR&=~DMA_CCR1_CIRC;//Выключить циклический режим
}
*/
void I2cGraphics::flushBufferUsingDMA()
{
/*
  i16 hh = screen_size.height / 8;
  i16 shift = 0;

  for( i16 i = 0; i < hh; ++i )
  {
    i2c.sendCommand( 0xB0 + i ); // Set the current RAM page address.
    i2c.sendCommand( 0x00 );
    i2c.sendCommand( 0x10 );

    i2c.sendDataArray( screen_size.width, ((u8*)screen_buf) + shift );

    shift += screen_size.width;
  }
*/
  i32 status = HAL_I2C_IsDeviceReady( i2c.getI2cHal(), SSD1306_I2C_ADDR, 1, 20000 );
  logg( "HAL_I2C_IsDeviceReady()   status %ld   ", status );

  screen_buf[0] = 0x40;
  //i2c.sendCommand( 0xB0 + 0 ); // Set the current RAM page address.
  //i2c.sendCommand( 0x00 );
  //i2c.sendCommand( 0x10 );

  i2c.waitForDMAtransmit();
  status = HAL_I2C_Master_Transmit_DMA( i2c.getI2cHal(), SSD1306_I2C_ADDR, screen_buf, buf_size );
  logg( "HAL_I2C_Master_Transmit_DMA()   status %ld   ", status );

  //logg( "after wait" );
}

void I2cGraphics::waitForPreviousDMA()
{
  i2c.waitForDMAtransmit();
}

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

void I2cGraphics::drawPixel(
    i16 x,
    i16 y,
    I2cColor color
    )
{
  if ( !checkPixel( x, y ) )
    return;

  drawPixel_NoCheck( x, y, color );
}
/*
void I2cGraphics::clearPixelFromBuf(
    i16 x,
    i16 y
    )
{
  if ( !checkPixel( x, y ) )
    return;

  screen_buf[ xyToIdx(x, y) ] &= ~(1 << (y & 0x07));
}
*/
void I2cGraphics::horizLine(
    i16 x0,
    i16 x1,
    i16 y,
    I2cColor color
    )
{
  if ( x0 > x1 )
  {
    i16 tmp = x0;
    x0 = x1;
    x1 = tmp;
  }

  u16 w = x1 - x0 + 1;
  u16 h = 1;
  if ( !clipRect( x0, y, w, h ) )
    return;

  x1 = x0 + w;

  while ( x0 < x1 )
    drawPixel_NoCheck( x0++, y, color );
}

void I2cGraphics::vertLine(
    i16 x,
    i16 y0,
    i16 y1,
    I2cColor color
    )
{
  if ( y0 > y1 )
  {
    i16 tmp = y0;
    y0 = y1;
    y1 = tmp;
  }

  fillRect( x, y0, 1, y1 - y0 + 1, color );
}

void I2cGraphics::vertDottedLine(
    i16 x,
    i16 y0,
    i16 y1,
    I2cColor color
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
  if ( !clipRect( x, y0, w, h ) )
    return;

  y1 = y0 + h;

  const i16 STEP = 2;
  while ( true )
  {
    y0 += STEP;
    if ( y0 > y1 )
      break;

    drawPixel_NoCheck( x, y0, color ); // TODO: optimize
  }
}

void I2cGraphics::drawLine(
    i16 x0,
    i16 y0,
    i16 x1,
    i16 y1,
    I2cColor color
    )
{
  i16 dx = x1 - x0;
  i16 dy = y1 - y0;

  if ( 0 == dx )
  {
    // vertical line
    if ( 0 != dy )
      vertLine( x0, y0, y1, color );
    return;
  }

  if ( 0 == dy )
  {
    // horizontal line
    if ( 0 != dx )
      horizLine( x0, x1, y0, color );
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

  i16 err = dx >> 1;
  i16 step = (y0 < y1) ? 1 : -1;

  i16 ww = screen_size.width;
  i16 hh = screen_size.height;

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
    if ( (x >= 0) && (x < ww) &&
         (y >= 0) && (y < hh)
         )
    {
      drawPixel_NoCheck( x, y, color );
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
    I2cColor color
    )
{
  i16 x2 = x + w - 1;
  i16 y2 = y + h - 1;

  horizLine( x, x2, y , color );
  horizLine( x, x2, y2, color );

  vertLine( x , y, y2, color );
  vertLine( x2, y, y2, color );
}

#define FILLRECT_DRAW_PART1(pixel_func) \
  { \
    for ( j = (y1 << 3) - 1; j >= y; --j ) \
      pixel_func( i, j ); \
    \
    for ( j = y2 << 3; j < yy; ++j ) \
      pixel_func( i, j ); \
  }

#define FILLRECT_DRAW_PART2(pixel_func) \
  { \
    for ( i16 i = x; i < xx; ++i ) \
      for ( register i16 j = y; j < yy; ++j ) \
        pixel_func( i, j ); \
  }


void I2cGraphics::fillRect(
    i16 x,
    i16 y,
    u16 w,
    u16 h,
    I2cColor color
    )
{
  // verify we have something within screen dimensions to be drawn
  if ( !clipRect( x, y, w, h ) )
    return;

  i16 yy = y + h;
  i16 y1 = (y + 7) >> 3;
  i16 y2 = yy >> 3;

  i16 xx = x + w;

  if ( y2 > y1 )
  {
    for ( i16 i = x; i < xx; ++i )
    {
      register i16 j;

      if ( color )
        FILLRECT_DRAW_PART1( drawPixel_NoCheck )
      else
        FILLRECT_DRAW_PART1( clearPixel_NoCheck );

      if ( color )
      {
        for ( j = y1; j < y2; ++j )
          screen_buf[xyToIdx(i, j << 3)] = 0xff;
      } else
      {
        for ( j = y1; j < y2; ++j )
          screen_buf[xyToIdx(i, j << 3)] = 0x00;
      }

    }
  } else
  {
    if ( color )
      FILLRECT_DRAW_PART2( drawPixel_NoCheck )
    else
      FILLRECT_DRAW_PART2( clearPixel_NoCheck );
  }
}

void I2cGraphics::hollowCircle(
    i16 x,
    i16 y,
    i16 r,
    I2cColor color
    )
{
  i16 f  = 1 - r;
  i16 fx = 1;
  i16 fy = -2 * r;
  i16 ix = 0;
  i16 iy = r;

  drawPixel( x, y + r, color );
  drawPixel( x, y - r, color );
  drawPixel( x + r, y, color );
  drawPixel( x - r, y, color );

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

    drawPixel( x + ix, y + iy, color );
    drawPixel( x - ix, y + iy, color );
    drawPixel( x + ix, y - iy, color );
    drawPixel( x - ix, y - iy, color );
    drawPixel( x + iy, y + ix, color );
    drawPixel( x - iy, y + ix, color );
    drawPixel( x + iy, y - ix, color );
    drawPixel( x - iy, y - ix, color );
  }
}

void I2cGraphics::fillCircle(
    i16 x,
    i16 y,
    i16 r,
    I2cColor color
    )
{
  vertLine( x, y - r, (y - r) + (2 * r) + 1, color );
  fillQuarterOfCircle( x, y, r, 3, 0, color );
}

void I2cGraphics::fillScreen( I2cColor color )
{
  memset( screen_buf, color ? 0xFF : 0x00, buf_size );
  //fillRect( 0, 0, screen_size.width, screen_size.height, color );
}

#ifdef USE_FAST_INVERSED_FONT_6X8
void I2cGraphics::drawCharFast( TextAttr attr, char ch ) // only for 6x8 font, only when y%8 == 0
{
  if ( attr.font->font != MyFont::FONT_6_8 ) // Only this font is allowed to be used in this method (because of height == 8)
    return;

  // verify we have something within screen dimensions to be drawn
  i16 x = attr.origin_x;
  i16 y = attr.origin_y;
  u16 w = attr.font->width;
  u16 h = attr.font->height;

  y = (y >> 3) << 3;

  if ( !clipRect( x, y, w, h ) )
    return;

  // initialize the buffer with glyph from selected font
  u8 ch_index = glyphIndex( ch );
  u16 shift = ch_index * attr.font->width;

  i16 buf_idx = xyToIdx( x, y );

  for ( u16 xi = 0; xi < w; ++xi )
  {
    u8 k = inversed_font_data_6x8[shift + xi];
    screen_buf[buf_idx++] = k;
  }
}
#endif // USE_FAST_INVERSED_FONT_6X8

void I2cGraphics::drawChar( TextAttr attr, char ch )
{
  // verify we have something within screen dimensions to be drawn
  i16 x = attr.origin_x;
  i16 y = attr.origin_y;
  u16 w = attr.font->width;
  u16 h = attr.font->height;

  if ( !clipRect( x, y, w, h ) )
    return;

  // initialize the buffer with glyph from selected font
  u8 ch_index = glyphIndex( ch );
  u16 shift = ch_index * attr.font->height;

  for ( u16 yi = 0; yi < h; ++yi )
  {
    u32 gl = (u32)attr.font->glyph[shift + yi];

    for ( u16 xi = 0; xi < w; ++xi )
    {
      I2cColor color = ((gl << xi) & 0x8000)
        ? 1 : 0;

      drawPixel_NoCheck( x + xi, y + yi, color ); // TODO: optimize
    }
  }
}

void I2cGraphics::drawString(
    TextAttr attr,
    const char * str,
    bool fast,
    const char * was_str
    )
{
  i16 cur_x   = attr.origin_x;
  i16 cur_y   = attr.origin_y;
  i16 start_x = attr.origin_x;

  u8 w = attr.font->width;
  u8 h = attr.font->height;

  //logg( "drawString( '%s' )", str );

  //i16 h1 = 0;
  i16 h2 = screen_size.height;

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

        if ( fast )
          drawCharFast( attr, ch );
        else
          drawChar( attr, ch );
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
    I2cColor color,
    I2cColor bk_color,
    char const * s,
    MyFont font,
    bool fast,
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

  u8 w0 = attr.font->width;
  u8 h0 = attr.font->height;

  attr.origin_x = x + (w - len * w0) / 2;
  attr.origin_y = y + (h -       h0) / 2;

  drawString( attr, s, fast, was_str );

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

bool I2cGraphics::checkPixel(
    i16 x,
    i16 y
    )
{
  if ( x < 0 || y < 0 )
    return false;

  if ( x >= screen_size.width || y >= screen_size.height )
    return false;

  return true;
}

bool I2cGraphics::clipRect(
    i16 & x,
    i16 & y,
    u16 & w,
    u16 & h
    )
{
  i16 h1 = 0;
  i16 h2 = screen_size.height;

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
    I2cColor color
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
        vertLine( tx, ty, ty + 2 * iy + delta, color );
      }
      if ( corners & 2 )
      {
        tx = x - ix;
        ty = y - iy;
        vertLine( tx, ty, ty + 2 * iy + delta, color );
      }
    }

    if ( iy != py )
    {
      if ( corners & 1 )
      {
        tx = x + py;
        ty = y - px;
        vertLine( tx, ty, ty + 2 * px + delta, color );
      }
      if ( corners & 2 )
      {
        tx = x - py;
        ty = y - px;
        vertLine( tx, ty, ty + 2 * px + delta, color );
      }
      py = iy;
    }

    px = ix;
  }
}

#ifdef USE_FAST_INVERSED_FONT_6X8
void I2cGraphics::generateInversedFont6x8()
{
  const u8 FONT_WIDTH  = 6;
  const u8 FONT_HEIGHT = 8;

  MyFontStruct const & font = font_6x8;

  u16 gl_first = (u16)FONT_FIRST_GLYPH;
  u16 gl_last  = (u16)FONT_LAST_GLYPH;
  u16 glyphs_count = (gl_last - gl_first + 1);
  u16 font_buf_sz = glyphs_count * FONT_WIDTH;

  logg( "generateInversedFont6x8()    gl_first %u   gl_last %u   glyphs_count %u   font_buf_sz %u", gl_first, gl_last, glyphs_count, font_buf_sz );

  inversed_font_data_6x8 = new u8[font_buf_sz];

  u16 kk = 0;

  for ( u8 ch = FONT_FIRST_GLYPH; ch <= FONT_LAST_GLYPH; ++ch )
  {
    u8 ch_index = glyphIndex( ch );
    u16 shift = ch_index * FONT_HEIGHT;

    //logg( "   ch %u   '%c'   kk %u", ch, ch, kk );

    u8 glyph_buf[FONT_WIDTH] = {0};

    for ( u8 yi = 0; yi < FONT_HEIGHT; ++yi )
    {
      u32 gl = (u32)font.glyph[shift + yi];
      u8 mask = (1 << (yi & 0x07));

      for ( u8 xi = 0; xi < FONT_WIDTH; ++xi )
      {
        if ( (gl << xi) & 0x8000 )
          glyph_buf[xi] |=  mask;
      }
    }

    // cache it
    for ( u8 i = 0; i < FONT_WIDTH; ++i )
      inversed_font_data_6x8[kk++] = glyph_buf[i];
  }

  logg( "generateInversedFont6x8() FINISHED,   kk %d", kk );
}
#endif

#endif // USE_I2C
