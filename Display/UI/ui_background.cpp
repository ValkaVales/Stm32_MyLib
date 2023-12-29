#include "ui_background.h"


UiBackground::UiBackground( MyGraphics & gr, MyColor color, bool show )
  : gr ( gr )
  , color ( color )
{
  if ( show )
    redraw();
}

UiBackground::~UiBackground()
{
}

void UiBackground::redraw()
{
#ifdef USE_SCREEN_BUFFERING
  gr.fillBufferedScreen( color );
#endif
}

void UiBackground::redrawDirect()
{
  gr.fillDirectScreen( color );
}
