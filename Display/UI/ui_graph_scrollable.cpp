#include "ui_graph_scrollable.h"
#include <zygo/math/common/scalar.h>
#include "Dbg/dbg.h"

#if defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)

const float MIN_ZOOM = 1.0f;
const float MAX_ZOOM = 50.0f;
const float SHIFT_STEP = 0.05f;

UIGraphScrollable::UIGraphScrollable(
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
    MyColor border_color
#elif defined(USE_DISPLAY_I2C)
    I2cColor color,
    I2cColor bk_color
#endif
    )
  : gr ( gr )
  , is_buffered ( false )

  , x0 ( x )
  , y0 ( y )
  , w ( w )
  , h ( h )

#ifdef USE_DISPLAY_SPI
  , color       ( color )
  , bk_color    ( bk_color )
  , border_color( border_color )
#elif defined(USE_DISPLAY_I2C)
  , color     ( color )
  , bk_color  ( bk_color )
#endif

  , data      ( NULL )
  , data_size ( 0 )

  , scale_x ( MIN_ZOOM )
  , shift_x ( 0.0f )

  , cursor_value ( 0.0f )
{
  MyAssert( w > 1 );
  MyAssert( h > 1 );
}

UIGraphScrollable::~UIGraphScrollable()
{
}

void UIGraphScrollable::setData( float const * data, u16 data_size )
{
  MyAssert( data_size > 1 );
  MyAssert( data );

  this->data      = data;
  this->data_size = data_size;
}


void UIGraphScrollable::resetZoomShift()
{
  scale_x = MIN_ZOOM;
  shift_x = 0.0f;
}

void UIGraphScrollable::zoomIn( bool should_redraw )
{
  if ( scale_x >= MAX_ZOOM )
    return;

  scale_x *= 1.1f;
  if ( scale_x > MAX_ZOOM )
    scale_x = MAX_ZOOM;

  if ( should_redraw )
    redraw();
}

void UIGraphScrollable::zoomOut( bool should_redraw )
{
  if ( scale_x <= MIN_ZOOM )
    return;

  scale_x *= 0.9f;
  if ( scale_x < MIN_ZOOM )
    scale_x = MIN_ZOOM;

  if ( should_redraw )
    redraw();
}

void UIGraphScrollable::shiftLeft( bool should_redraw )
{
  shift_x -= SHIFT_STEP / scale_x;
  if ( shift_x < 0.0f )
    shift_x = 0.0f;

  if ( should_redraw )
    redraw();
}

void UIGraphScrollable::shiftRight( bool should_redraw )
{
  shift_x += SHIFT_STEP / scale_x;
  if ( shift_x > 1.0f )
    shift_x = 1.0f;

  if ( should_redraw )
    redraw();
}

void UIGraphScrollable::redraw()
{
  float xx = shift_x * scale_x - 0.5f;
  float clipped_shift = xx;
  toRange( clipped_shift, 0.0f, scale_x - MIN_ZOOM );

  float mapped_shift = 0.5f + clipped_shift;

  u16 k1 = (u16)(data_size * ((mapped_shift - 0.5f) / scale_x));
  u16 k2 = (u16)(data_size * ((mapped_shift + 0.5f) / scale_x));

  u16 ds1 = (u16)(data_size - 1);
  toRange( k1, (u16)0, ds1 );
  toRange( k2, (u16)0, ds1 );

  // draw cursor
  i16 cursor_x = w / 2;
  if ( isLess( xx, clipped_shift ) )
    cursor_x = (i16)remapNumber( xx, clipped_shift - 0.5f, clipped_shift, 0.0f, (float)cursor_x );
  else
  if ( isGreater( xx, clipped_shift ) )
    cursor_x = (i16)remapNumber( xx, clipped_shift, clipped_shift + 0.5f, (float)cursor_x, (float)w );

  logg( "shift_x %0.2f  clipped_shift %0.2f  mapped_shift %0.2f  cursor_x %d", shift_x, clipped_shift, mapped_shift, cursor_x );
  //if ( cursor_x < w - 1 )
    gr.vertLine( cursor_x, y0, y0 + h, COLOR_YELLOW, is_buffered );

  // calc min&max values
  const float* p = data + k1;
  float min_value = *p++;
  float max_value = min_value;

  if ( k2 > k1 )
  {
    for ( u16 k = k1 + 1; k <= k2; ++k )
    {
      float value = *p++;
      updMin( min_value, value );
      updMax( max_value, value );
    }
  }

  const float VALUE_EPSILON = 0.000001f;
  if ( max_value - min_value < VALUE_EPSILON )
    max_value = min_value + VALUE_EPSILON;

  //logg( "k1 %d  k2 %d  min %0.2f  max 0.2f", k1, k2, min_value, max_value );

  // draw
  for ( u16 i = 0; i < w; ++i )
  {
    u16 j1 = remapNumber(       i     , (u16)0, (u16)w, k1, k2 );
    u16 j2 = remapNumber( (u16)(i + 1), (u16)0, (u16)w, k1, k2 );

    float value;
    if ( j2 <= j1 )
      value = data[j1];
    else
    {
      value = 0.0f;
      const float* p = data + j1;
      for ( int j = j1; j < j2; ++j )
        value += *p++;

      value /= (j2 - j1);
    }

    if ( i == cursor_x )
    {
      cursor_value = value;
      continue;
    }

    i16 mapped_value = remapNumber( value, min_value, max_value, (float)(h), 0.0f );
    drawOneValue( (i16)i, mapped_value );
  }
}

void UIGraphScrollable::drawOneValue( i16 x, i16 mapped_value )
{
  i16 y1        = y0 + mapped_value;
  i16 y_bottom  = y0 + h           ;

  i16 x1 = x0 + x;

#ifdef USE_DISPLAY_SPI
  gr.vertLine( x1, y0, y1      , bk_color, is_buffered );
  gr.vertLine( x1, y1, y_bottom, color   , is_buffered );
#elif defined(USE_DISPLAY_I2C)
  gr.vertLine( x1, y0, y_bottom, bk_color );
  gr.drawPixel( x1, y1, color );
#endif
}

void UIGraphScrollable::drawBk()
{
  gr.fillRect( x0, y0, w, h, bk_color, true );
}

#endif // defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)
