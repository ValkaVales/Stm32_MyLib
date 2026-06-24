#include "ui_graph_with_memory.h"
#include "Common/common.h"
#include "MyMath/Common/base.h"
#include "Dbg/dbg.h"
#include <memory.h>

#if defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)

UiGraphWithMemory::UiGraphWithMemory(
#ifdef USE_DISPLAY_SPI
    MyGraphics & gr,
#elif defined(USE_DISPLAY_I2C)
    I2cGraphics & gr,
#endif
    i16 x,
    i16 y,
    i16 w,
    i16 h,

    i16 limit1_min,
    i16 limit1_max,

    i16 limit2_min,
    i16 limit2_max,

#ifdef USE_DISPLAY_SPI
    MyColor color1,
    MyColor color2,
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

  , limit1_min ( limit1_min )
  , limit1_max ( limit1_max )

  , limit2_min ( limit2_min )
  , limit2_max ( limit2_max )

#ifdef USE_DISPLAY_SPI
  , color1      ( color1 )
  , color2      ( color2 )
  , bk_color    ( bk_color )
  , border_color( border_color )
#elif defined(USE_DISPLAY_I2C)
  , color     ( color )
  , bk_color  ( bk_color )
#endif

#ifndef SHIFTING_GRAPH
  , cur_idx ( 0 )
  //, last_x  ( x0 )
#endif

  , arr ( NULL )
{
  MyAssert( limit1_min != limit1_max );
  MyAssert( limit2_min != limit2_max );
  MyAssert( w > 1 );
  MyAssert( h > 1 );

  arr = new i16[w];
  memset( arr, 0, w * sizeof(i16) );
}

UiGraphWithMemory::~UiGraphWithMemory()
{
  delete [] arr;
}

void UiGraphWithMemory::drawBk()
{
  gr.fillRect( x0, y0, w, h, bk_color, true );
}

void UiGraphWithMemory::redrawEntireGraph( bool force_redraw_bk )
{
  if ( force_redraw_bk )
    drawBk();

  i16 const * p = arr;
  for ( u16 i = 0; i < w; ++i )
  {
    i16 value = *p++;
    drawOneValue( (i16)i, value, 0 );
  }

  cur_idx = 0;

#ifdef USE_DISPLAY_SPI
  if ( border_color != bk_color )
    gr.hollowRect( x0, y0, w, h, border_color, true );
#endif
}

i16 UiGraphWithMemory::addValueAndDraw( i16 value1, i16 value2 )
{
#ifdef SHIFTING_GRAPH
  for ( u16 i = 1; i < w; ++i )
    arr[i - 1] = arr[i];

  arr[ARR_SIZE - 1] = value1;

  drawGraph();
#else
  arr[cur_idx] = value1;
  i16 last_x = drawOneValue( cur_idx, value1, value2 );

  if ( ++cur_idx >= w )
    cur_idx = 0;
#endif

  //drawAxis();

  //if ( moment_arr )
  //  drawMomentGraph( moment_arr, moment_count );

  return last_x;
}

i16 UiGraphWithMemory::drawOneValue( i16 x, i16 value1, i16 value2 )
{
  //i16 k1 = interpolate( value1, limit1_min, limit1_max, h, 0 );
  //i16 k2 = interpolate( value2, limit2_min, limit2_max, h, 0 );
  i16 k1 = remapNumber( value1, limit1_min, limit1_max, (i16)(h), (i16)0 );
  i16 k2 = remapNumber( value2, limit2_min, limit2_max, (i16)(h), (i16)0 );

  i16 y1        = y0 + k1;
  i16 y2        = y0 + k2;
  i16 y_bottom  = y0 + h ;

  i16 last_x = x0 + x;

#ifdef USE_DISPLAY_SPI
  gr.vertLine( last_x, y0, y1      , bk_color, is_buffered );
  gr.vertLine( last_x, y1, y_bottom, color1  , is_buffered );

  gr.drawPixel( last_x, y2, color2, is_buffered );
#elif defined(USE_DISPLAY_I2C)
  gr.vertLine( last_x, y0, y_bottom, bk_color );

  gr.drawPixel( last_x, y1, color );
  gr.drawPixel( last_x, y2, color );
#endif

#ifdef USE_SCREEN_BUFFERING
  if ( x < w - 1 )
    gr.vertDottedBufferedLine( x0 + x + 1, y0, y_bottom, COLOR_ALMOSTWHITE );
#else
  if ( x < w - 1 )
    gr.vertLine( x0 + x + 1, y0, y_bottom, COLOR_ALMOSTWHITE, false );
#endif

  return last_x;
}
/*
void UiGraphWithMemory::drawMomentGraph( u16 const * moment_arr, u16 moment_count )
{
  u16 const * p = moment_arr;
  for ( u16 i = 0; i < moment_count; ++i )
  {
    i16 k = *p++;
    //i16 k1 = interpolate( k, 0, 4095, h, 0 );
    i16 k1 = remapNumber( k, 0, 4095, h, 0 );

    i16 x = x0 + i;// (i * w) / ARR_SIZE;
    i16 y = y0 + k1;

    gr.putPixel( x, y, 0xffffff );
  }
}
*/

#endif // defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)
