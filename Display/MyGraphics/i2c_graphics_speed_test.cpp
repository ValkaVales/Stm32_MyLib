#include "i2c_graphics.h"
#include "Common/common.h"
#include "Dbg/dbg.h"
#include "Timer/cur_time.h"
#include "../Types/consts.h"
#include <math.h>

extern "C" {
//#include "../../../F103_Display/Core/CppCode/Libs/Display/St7735/st7735.h" // for DEBUG only!
}

#ifdef USE_DISPLAY_I2C
#ifdef USE_GRAPHICS_TESTS

//#define ONLY_ONE_EACH_FIGIRE

//#define USE_NOT_MY_LIBRARY

I2cColor randColor()
{
#ifdef ONLY_ONE_EACH_FIGIRE
  return 1;
#else
  return rand() & 1;
#endif
}

void I2cGraphics::runAllSpeedTests()
{
#ifdef ONLY_ONE_EACH_FIGIRE
  const u32 N  = 1;
  const u32 N2 = 1;
  const u32 N3 = 1;
#else
  const u32 N  = 200000;//5000;
  const u32 N2 = 100000;//1000;
  const u32 N3 =  50000;//1000;
#endif

  logg( "runAllSpeedTests()" );
/*
  HAL_Delay( 1000 );
  fillScreen( 1 );
  flushBufferUsingDMA();
  HAL_Delay( 5000 );

  fillScreen( 0 );
  flushBufferUsingDMA();
  HAL_Delay( 5000 );

  waitForPreviousDMA();
*/
  u16 ww = screen_size.width;
  u16 hh = screen_size.height;

#ifdef USE_NOT_MY_LIBRARY
  ST7735_SetRotation( 1 );
#endif

  testFPS( 10, ww, hh );

  while ( 1 )
  {
    fillScreen( 0 );
    testFilledCircles ( N3, ww, hh );
    flushBufferUsingDMA();

#ifdef ONLY_ONE_EACH_FIGIRE
    HAL_Delay( 2000 );
    fillScreen( 0 );
#endif

    testLines         ( N , ww, hh );
    flushBufferUsingDMA();

#ifdef ONLY_ONE_EACH_FIGIRE
    HAL_Delay( 2000 );
    fillScreen( 0 );
#endif

    testHollowCircles ( N2, ww, hh );
    flushBufferUsingDMA();

#ifdef ONLY_ONE_EACH_FIGIRE
    HAL_Delay( 2000 );
    fillScreen( 0 );
#endif

    testHollowRects   ( N , ww, hh );
    flushBufferUsingDMA();

#ifdef ONLY_ONE_EACH_FIGIRE
    HAL_Delay( 2000 );
    fillScreen( 0 );
#endif

    testFilledRects   ( N2, ww, hh );
    flushBufferUsingDMA();

#ifdef ONLY_ONE_EACH_FIGIRE
    HAL_Delay( 2000 );
    fillScreen( 0 );
#endif

    testTexts         ( N3, ww, hh, false );
    flushBufferUsingDMA();
    HAL_Delay( 3000 );

    testTexts         ( N3, ww, hh, true );

    u32 t1 = HAL_GetTick();

    flushBufferUsingDMA();

    u32 t2 = HAL_GetTick();
    u32 dt = t2 - t1;

    logg( "flushBufferUsingDMA:             dt %lu ms", dt );
    HAL_Delay( 5000 );
  }
}

void I2cGraphics::testFPS( u32 N, u16 ww, u16 hh )
{
  i16 x = ww / 2;
  i16 y = hh / 2;

  for ( u32 i = 0; i < N; ++i )
  {
    u32 t0 = HAL_GetTick();

    fillScreen( 0 );
    drawPixel( x, y, 1 );
    flushBufferUsingDMA();

    u32 t1 = HAL_GetTick();
    u32 dt = t1 - t0;
    u32 fps = 1000 / (dt + 1);

    logg( "dt %lu   FPS %lu", dt, fps );
  }
}

void I2cGraphics::testLines( u32 N, u16 ww, u16 hh )
{
  u32 t1 = HAL_GetTick();

  for( u32 i = 0; i < N; i++ )
  {
    i32 x1 = getRandWord( ww );
    i32 x2 = getRandWord( ww );

    i32 y1 = getRandWord( hh );
    i32 y2 = getRandWord( hh );

#ifdef USE_NOT_MY_LIBRARY
    ST7735_DrawLine(
        x1, y1,
        x2, y2,
        randColor()
        );
#else
    drawLine(
        x1, y1,
        x2, y2,
        randColor()
        );
#endif
  }

  u32 t2 = HAL_GetTick();
  u32 dt = t2 - t1;

  logg( "%lu LINES:             t1 %lu   t2 %lu   dt %lu ms", N, t1, t2, dt );
}

void I2cGraphics::testHollowCircles( u32 N, u16 ww, u16 hh )
{
  u32 t1 = HAL_GetTick();

  const i16 MIN_R = 5;
  const i16 MAX_R = 20;

  for( u32 i = 0; i < N; i++ )
  {
    i16 r = MIN_R + getRandWord( MAX_R - MIN_R );
    i16 x = r + 1 + getRandWord( ww - 2 * r - 2 );
    i16 y = r + 1 + getRandWord( hh - 2 * r - 2 );

#ifdef USE_NOT_MY_LIBRARY
    ST7735_DrawCircle(
        x, y,
        r,
        randColor()
        );
#else
    hollowCircle(
        x, y,
        r,
        randColor()
        );
#endif
  }

  u32 t2 = HAL_GetTick();
  u32 dt = t2 - t1;

  logg( "%lu HOLLOW CIRCLES:    t1 %lu   t2 %lu   dt %lu ms", N, t1, t2, dt );
}

void I2cGraphics::testFilledCircles( u32 N, u16 ww, u16 hh )
{
  u32 t1 = HAL_GetTick();

  const i16 MIN_R = 5;
  const i16 MAX_R = 20;

  for( u32 i = 0; i < N; i++ )
  {
    i16 r = MIN_R + getRandWord( MAX_R - MIN_R );
    i16 x = r + 1 + getRandWord( ww - 2 * r - 2 );
    i16 y = r + 1 + getRandWord( hh - 2 * r - 2 );

#ifdef USE_NOT_MY_LIBRARY
    ST7735_FillCircle(
        x, y,
        r,
        randColor()
        );
#else
    fillCircle(
        x, y,
        r,
        randColor()
        );
#endif
  }

  u32 t2 = HAL_GetTick();
  u32 dt = t2 - t1;

  logg( "%lu FILLED CIRCLES:    t1 %lu   t2 %lu   dt %lu ms", N, t1, t2, dt );
}

void I2cGraphics::testFilledRects( u32 N, u16 ww, u16 hh )
{
  u32 t1 = HAL_GetTick();

  for( u32 i = 0; i < N; i++ )
  {
    i16 x1 = getRandWord( ww );
    i16 x2 = getRandWord( ww );

    i16 y1 = getRandWord( hh );
    i16 y2 = getRandWord( hh );

    i16 xx1 = min2( x1, x2 );
    i16 yy1 = min2( y1, y2 );

    u16 w = abs( x2 - x1 );
    u16 h = abs( y2 - y1 );

#ifdef USE_NOT_MY_LIBRARY
    ST7735_FillRectangle(
        xx1, yy1,
        w, h,
        randColor()
        );
#else
    fillRect(
        xx1, yy1,
        w, h,
        randColor()
        );
#endif
  }

  u32 t2 = HAL_GetTick();
  u32 dt = t2 - t1;

  logg( "%lu FILLED RECTS:      t1 %lu   t2 %lu   dt %lu ms", N, t1, t2, dt );
}

void I2cGraphics::testHollowRects( u32 N, u16 ww, u16 hh )
{
  u32 t1 = HAL_GetTick();

  for( u32 i = 0; i < N; i++ )
  {
    i16 x1 = getRandWord( ww );
    i16 x2 = getRandWord( ww );

    i16 y1 = getRandWord( hh );
    i16 y2 = getRandWord( hh );

    i16 xx1 = min2( x1, x2 );
    i16 yy1 = min2( y1, y2 );

    u16 w = abs( x2 - x1 );
    u16 h = abs( y2 - y1 );

#ifdef USE_NOT_MY_LIBRARY
    ST7735_DrawRect(
        xx1, yy1,
        w, h,
        randColor()
        );
#else
    hollowRect(
        xx1, yy1,
        w, h,
        randColor()
        );
#endif
  }

  u32 t2 = HAL_GetTick();
  u32 dt = t2 - t1;

  logg( "%lu HOLLOW RECTS:      t1 %lu   t2 %lu   dt %lu ms", N, t1, t2, dt );
}

void I2cGraphics::testTexts( u32 N, u16 ww, u16 hh, bool fast )
{
  u32 t1 = HAL_GetTick();

  TextAttr text_attr;
  //text_attr.font      = &font_7x10;
  text_attr.font      = &font_6x8;
  text_attr.color     = 1;
  text_attr.bk_color  = 0;
  text_attr.origin_x  = 0;
  text_attr.origin_y  = 0;

  const u16 CHARS_COUNT = 10;
  const u16 TEXT_W = text_attr.font->width * CHARS_COUNT;
  const u16 TEXT_H = text_attr.font->height;

  for( u32 i = 0; i < N; i++ )
  {
    text_attr.origin_x = getRandWord( ww - TEXT_W );
    text_attr.origin_y = getRandWord( hh - TEXT_H );

#ifdef USE_NOT_MY_LIBRARY
    ST7735_DrawString( text_attr.origin_x, text_attr.origin_y, "0123456789",
        Font_7x10,
        text_attr.color, COLOR_BLACK );
#else
    drawString( text_attr, "0123456789", fast );
#endif
  }

  u32 t2 = HAL_GetTick();
  u32 dt = t2 - t1;

  logg( "%lu TEXTS:             t1 %lu   t2 %lu   dt %lu ms", N, t1, t2, dt );
}

#endif // USE_GRAPHICS_TESTS
#endif // USE_DISPLAY_I2C
