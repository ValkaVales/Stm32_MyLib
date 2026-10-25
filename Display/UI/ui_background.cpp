#include "ui_background.h"

#if defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)


UiBackground::UiBackground(
#ifdef USE_DISPLAY_SPI
    MyGraphics & gr,
    MyColor color,
#elif defined(USE_DISPLAY_I2C)
    I2cGraphics & gr,
    I2cColor color,
#endif
    bool show
    )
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
#ifdef USE_DISPLAY_SPI
#ifdef USE_SCREEN_BUFFERING
  gr.fillBufferedScreen( color );
#else
  gr.fillDirectScreen( color );
#endif
#elif defined(USE_DISPLAY_I2C)
  gr.fillScreen( color );
#endif
}

void UiBackground::redrawDirect()
{
#ifdef USE_DISPLAY_SPI
  gr.fillDirectScreen( color );
#elif defined(USE_DISPLAY_I2C)
  gr.fillScreen( color );
#endif
}

void UiBackground::redrawDirect( i16 y0 )
{
#ifdef USE_DISPLAY_SPI
  gr.fillRectDirect( 0, y0, gr.screenW(), gr.screenH() - y0, color );
#elif defined(USE_DISPLAY_I2C)
  gr.fillRect( 0, y0, gr.screenW(), gr.screenH() - y0, color );
#endif
}

#endif // defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)
