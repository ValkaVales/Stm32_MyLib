#include "ui_graph_momentary.h"
#include "Common/common.h"
#include "Dbg/dbg.h"


UiGraphMomentary::UiGraphMomentary(
    MyGraphics & gr,
    i16 x,
    i16 y,
    i16 w,
    i16 h,

    i16 limit0,
    i16 limit1,
    i16 red_line_y,

    u16 color,
    u16 bk_color,
    u16 border_color
    )
  : gr  ( gr )
  , x0  ( x )
  , y0  ( y )
  , w   ( w )
  , h   ( h )

  , limit0 ( limit0 )
  , limit1 ( limit1 )
  , red_line_y ( red_line_y )

  , color         ( color )
  , bk_color      ( bk_color )
  , border_color  ( border_color )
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

  //gr.hollowRect( x0, y0, w, h + 1, border_color, true );
  gr.horizLine( x0, x0 + w, y0, border_color, true );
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

    //gr.drawPixel( x, y, color, true );
    gr.vertLine( x,  y,  y1,    color, true );
    gr.vertLine( x, y0, y-1, bk_color, true );
  }

  gr.horizLine( x0, x0 + w - 1, y1 - red_line_y, COLOR_RED, true );
#ifdef USE_SCREEN_BUFFERING
  gr.vertDottedBufferedLine( cur_arr_idx, y0, y1 + 1, COLOR_YELLOW );
#endif
  drawBorder();
}

