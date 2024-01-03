#include "ui_graph_momentary.h"
#include "Common/common.h"
#include "Dbg/dbg.h"

#if defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)

UiGraphMomentary::UiGraphMomentary(
#ifdef USE_DISPLAY_SPI
    MyGraphics & gr,
#elif defined(USE_DISPLAY_I2C)
    I2cGraphics & gr,
#endif
    i16 x,
    i16 y,
    i16 w,
    i16 h,

    i16 limit0,
    i16 limit1,
    i16 red_line_y,

#ifdef USE_DISPLAY_SPI
    MyColor color,
    MyColor bk_color,
    MyColor border_color
#elif defined(USE_DISPLAY_I2C)
    I2cColor color,
    I2cColor bk_color,
    I2cColor border_color
#endif
    )
  : gr          ( gr )
  , color       ( color )
  , bk_color    ( bk_color )
  , border_color( border_color )

  , x0  ( x )
  , y0  ( y )
  , w   ( w )
  , h   ( h )

  , limit0 ( limit0 )
  , limit1 ( limit1 )
  , red_line_y ( red_line_y )
{
  MyAssert( limit0 != limit1 );

  this->red_line_y = interpolate( red_line_y, limit0, limit1, 0, h-1 );
}

UiGraphMomentary::~UiGraphMomentary()
{
}

//void UiGraphMomentary::drawBk()
//{
  //gr.fillRect( x0, y0, w, h, bk_color, true );
//}

void UiGraphMomentary::drawBorder()
{
  if ( border_color == bk_color )
    return;

#ifdef USE_DISPLAY_SPI
  //gr.hollowRect( x0, y0, w, h + 1, border_color, true );
  gr.horizLine( x0, x0 + w, y0, border_color, true );
#elif defined(USE_DISPLAY_I2C)
  //gr.hollowRect( x0, y0, w, h + 1, border_color );
  gr.horizLine( x0, x0 + w, y0, border_color );
#endif
}

void UiGraphMomentary::draw( i16 * arr, i16 cnt, i16 cur_arr_idx )
{
  //drawBk();

  i16 const * p = arr;
  i16 y1 = y0 + h - 1;

  for ( u16 i = 0; i < cnt; ++i )
  {
    i16 k = *p++;
    i16 k1 = interpolate( k, limit0, limit1, 0, h-1 );

    //constrain( k1, 0, h - 1 );

    i16 x = x0 + i;
    i16 y = y1 - k1;

#ifdef USE_DISPLAY_SPI
    //gr.drawPixel( x, y, color, true );
    gr.vertLine( x,  y,  y1,    color, true );
    gr.vertLine( x, y0, y-1, bk_color, true );
#elif defined(USE_DISPLAY_I2C)
    //gr.drawPixel( x, y, color );
    gr.vertLine( x,  y,  y1,    color );
    gr.vertLine( x, y0, y-1, bk_color );
#endif
  }

#ifdef USE_DISPLAY_SPI
  gr.horizLine( x0, x0 + w - 1, y1 - red_line_y, COLOR_RED, true );
#ifdef USE_SCREEN_BUFFERING
  gr.vertDottedBufferedLine( cur_arr_idx, y0, y1 + 1, COLOR_YELLOW );
#endif
#elif defined(USE_DISPLAY_I2C)
  gr.horizLine( x0, x0 + w - 1, y1 - red_line_y, COLOR_RED );
  //gr.vertDottedBufferedLine( cur_arr_idx, y0, y1 + 1, COLOR_YELLOW );
#endif

  drawBorder();
}

#endif // defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)
