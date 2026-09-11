#include "my_graphics.h"
#include "Dbg/dbg.h"
#include "Timer/cur_time.h"
#include "../Types/consts.h"
#include <zygo/random/random.h>
#include <zygo/math/common/scalar.h>
#include <math.h>
#include <stdio.h> // for sprintf


extern "C" {
//#include "../../../F103_Display/Core/CppCode/Libs/Display/St7735/st7735.h" // for DEBUG only!
}

#ifdef USE_DISPLAY_SPI
#ifdef USE_GRAPHICS_TESTS

//#define USE_NOT_MY_LIBRARY


#define FLUSH_FULL_SCREEN_BUFFER \
  do \
  { \
    flushBufferUsingDMA(); \
    waitForPreviousDMA(); \
  } while ( !isEntireScreen_transmittedToDMA() );


static u16 randColor()
{
  return Random::randWord( 0xffff );
}

void MyGraphics::runAllSpeedTests()
{
#ifdef TEST_RANDOM_IN_GRAPHICS_TESTS
  const u32 N0 = 1000000;
#endif

#ifdef USE_SCREEN_BUFFERING
  const u32 N  =   50000;
  const u32 N2 =   10000;
  const u32 N3 =    3000;
#else
  const u32 N  =   5000;
  const u32 N2 =   1000;
  const u32 N3 =    300;
#endif

  bool is_buffered =
#ifdef USE_SCREEN_BUFFERING
      true;
#else
      false;
#endif

#ifdef USE_SCREEN_BUFFERING
  u32 t01 = HAL_GetTick();
  fillScreen( COLOR_RED, is_buffered );
  FLUSH_FULL_SCREEN_BUFFER
  u32 t02 = HAL_GetTick();
  u32 dt0 = t02 - t01;
  logg( "fillScreeen with buffering:             dt %lu ms", dt0 );
  HAL_Delay( 1000 );

  fillScreen( COLOR_GREEN, is_buffered );
  FLUSH_FULL_SCREEN_BUFFER
  HAL_Delay( 1000 );

  fillScreen( COLOR_BLUE, is_buffered );
  FLUSH_FULL_SCREEN_BUFFER
  HAL_Delay( 1000 );

  fillScreen( COLOR_BLACK, is_buffered );
  FLUSH_FULL_SCREEN_BUFFER
#else
  u32 t01 = HAL_GetTick();
  fillScreen( COLOR_RED, is_buffered );
  u32 t02 = HAL_GetTick();
  u32 dt0 = t02 - t01;
  logg( "fillScreeen without buffering:             dt %lu ms", dt0 );
  HAL_Delay( 1000 );

  fillScreen( COLOR_GREEN, is_buffered );
  HAL_Delay( 1000 );

  fillScreen( COLOR_BLUE, is_buffered );
  HAL_Delay( 1000 );

  fillScreen( COLOR_BLACK, is_buffered );
#endif

  u16 ww = screen_size.width;
#ifdef USE_SCREEN_BUFFERING
  u16 hh = max_height_for_buffered;
#else
  u16 hh = screen_size.height;
#endif


#ifdef USE_NOT_MY_LIBRARY
  ST7735_SetRotation( 1 );
#endif
/*
  while ( 1 )
  {
    fillDirectScreen( COLOR_BLACK );

    for ( int i = 0; i < 100; ++i )
    {
      i32 x = Random::randWord( ww );
      i32 y = Random::randWord( ww );
      drawPixelDirect( x, y, randColor() );
    }

    HAL_Delay( 1000 );
  }
*/

#ifdef TEST_RANDOM_IN_GRAPHICS_TESTS
  fillScreen( COLOR_BLACK, is_buffered );
  testRandom_drawHistogram( N0, ww, hh, is_buffered );
  HAL_Delay( 4000 );

  fillScreen( COLOR_BLACK, is_buffered );
  testPixels( N0, ww, hh, is_buffered );
#endif

  while ( 1 )
  {
    fillScreen( COLOR_BLACK, is_buffered );

    u32 dt_lines = testLines( N2, ww, hh, is_buffered );

#ifdef USE_SCREEN_BUFFERING
    FLUSH_FULL_SCREEN_BUFFER
#endif

    u32 dt_hollow_circles = testHollowCircles( N2, ww, hh, is_buffered );

#ifdef USE_SCREEN_BUFFERING
    FLUSH_FULL_SCREEN_BUFFER
#endif

    u32 dt_filled_circles = testFilledCircles( N2, ww, hh, is_buffered );

#ifdef USE_SCREEN_BUFFERING
    FLUSH_FULL_SCREEN_BUFFER
#endif

    u32 dt_hollow_rects = testHollowRects( N , ww, hh, is_buffered );

#ifdef USE_SCREEN_BUFFERING
    FLUSH_FULL_SCREEN_BUFFER
#endif

    u32 dt_filled_rects = testFilledRects( N3, ww, hh, is_buffered );

#ifdef USE_SCREEN_BUFFERING
    FLUSH_FULL_SCREEN_BUFFER
#endif

    u32 dt_texts = testTexts( N2, ww, hh, is_buffered );


#ifdef USE_SCREEN_BUFFERING
    u32 t1 = HAL_GetTick();

    FLUSH_FULL_SCREEN_BUFFER

    u32 t2 = HAL_GetTick();
    u32 dt = t2 - t1;

    logg( "------------------------------------ flushBufferUsingDMA:             dt %lu ms", dt );
#else
    logg( "------------------------------------" );
#endif

    showTestResults( is_buffered, dt_lines, dt_hollow_circles, dt_filled_circles, dt_hollow_rects, dt_filled_rects, dt_texts, N2, N2, N2, N, N3, N2 );
#ifdef USE_SCREEN_BUFFERING
    FLUSH_FULL_SCREEN_BUFFER
#endif
    HAL_Delay( 8000 );
  }
}

#ifdef TEST_RANDOM_IN_GRAPHICS_TESTS
void MyGraphics::testRandom_drawHistogram( u32 N, u16 ww, u16 hh, bool is_buffered )
{
  u32 t1 = HAL_GetTick();

  const u16 MAX_NUMBER = ww;

  u32 arr[MAX_NUMBER] = {0};

  for( u32 i = 0; i < N; i++ )
  {
    u16 number = Random::randWord( MAX_NUMBER );
    arr[number] ++;
  }

  u32 max_number = 0;
  for( u32 i = 0; i < MAX_NUMBER; i++ )
    constrain_lo_u32( max_number, arr[i] );

  logg( "N %lu   max_number %lu", N, max_number );

  for( u32 i = 0; i < MAX_NUMBER; i++ )
  {
    u32 number = arr[i];
    u16 y = (number * hh) / max_number;

    vertLine( i, hh - y - 1, hh - 1, COLOR_WHITE, is_buffered );
  }

  u32 t2 = HAL_GetTick();
  u32 dt = t2 - t1;

  logg( "%lu testRandom:        t1 %lu   t2 %lu   dt %lu ms", N, t1, t2, dt );
}

u32 MyGraphics::testPixels( u32 N, u16 ww, u16 hh, bool is_buffered )
{
  u32 t1 = HAL_GetTick();

  for( u32 i = 0; i < N; i++ )
  {
    i32 x1 = Random::randWord( ww );
    i32 y1 = Random::randWord( hh );

    u16 color = COLOR_WHITE;//randColor();

#ifdef USE_NOT_MY_LIBRARY
    ST7735_DrawPixel(
        x1, y1,
        color
        );
#else
    drawPixel(
        x1, y1,
        color,
        is_buffered
        );
#endif
  }

  u32 t2 = HAL_GetTick();
  u32 dt = t2 - t1;

  logg( "%lu PIXELS:            t1 %lu   t2 %lu   dt %lu ms", N, t1, t2, dt );

  return dt;
}
#endif

u32 MyGraphics::testLines( u32 N, u16 ww, u16 hh, bool is_buffered )
{
  u32 t1 = HAL_GetTick();

  for( u32 i = 0; i < N; i++ )
  {
    i32 x1 = Random::randWord( ww );
    i32 x2 = Random::randWord( ww );

    i32 y1 = Random::randWord( hh );
    i32 y2 = Random::randWord( hh );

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
        randColor(),
        is_buffered
        );
#endif
  }

  u32 t2 = HAL_GetTick();
  u32 dt = t2 - t1;

  logg( "%lu LINES:             t1 %lu   t2 %lu   dt %lu ms", N, t1, t2, dt );

  return dt;
}

u32 MyGraphics::testHollowCircles( u32 N, u16 ww, u16 hh, bool is_buffered )
{
  u32 t1 = HAL_GetTick();

  for( u32 i = 0; i < N; i++ )
  {
#ifdef USE_NOT_MY_LIBRARY
    ST7735_DrawCircle(
        Random::randWord( SCREEN_W ),
        Random::randWord( SCREEN_H1 ),
        5 + Random::randWord( 100 ),
        randColor()
        );
#else
    hollowCircle(
        Random::randWord( ww ),
        Random::randWord( hh ),
        5 + Random::randWord( 100 ),
        randColor(),
        is_buffered
        );
#endif
  }

  u32 t2 = HAL_GetTick();
  u32 dt = t2 - t1;

  logg( "%lu HOLLOW CIRCLES:    t1 %lu   t2 %lu   dt %lu ms", N, t1, t2, dt );

  return dt;
}

u32 MyGraphics::testFilledCircles( u32 N, u16 ww, u16 hh, bool is_buffered )
{
  u32 t1 = HAL_GetTick();

  for( u32 i = 0; i < N; i++ )
  {
    i16 r = 5 + Random::randWord( 50 );
    i16 x = r + 1 + Random::randWord( ww - 2 * r - 2 );
    i16 y = r + 1 + Random::randWord( hh - 2 * r - 2 );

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
        randColor(),
        is_buffered
        );
#endif
  }

  u32 t2 = HAL_GetTick();
  u32 dt = t2 - t1;

  logg( "%lu FILLED CIRCLES:    t1 %lu   t2 %lu   dt %lu ms", N, t1, t2, dt );

  return dt;
}

u32 MyGraphics::testFilledRects( u32 N, u16 ww, u16 hh, bool is_buffered )
{
  u32 t1 = HAL_GetTick();

  for( u32 i = 0; i < N; i++ )
  {
    i16 x1 = Random::randWord( ww );
    i16 x2 = Random::randWord( ww );

    i16 y1 = Random::randWord( hh );
    i16 y2 = Random::randWord( hh );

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
        randColor(),
        is_buffered
        );
#endif
  }

  u32 t2 = HAL_GetTick();
  u32 dt = t2 - t1;

  logg( "%lu FILLED RECTS:      t1 %lu   t2 %lu   dt %lu ms", N, t1, t2, dt );

  return dt;
}

u32 MyGraphics::testHollowRects( u32 N, u16 ww, u16 hh, bool is_buffered )
{
  u32 t1 = HAL_GetTick();

  for( u32 i = 0; i < N; i++ )
  {
    i16 x1 = Random::randWord( ww );
    i16 x2 = Random::randWord( ww );

    i16 y1 = Random::randWord( hh );
    i16 y2 = Random::randWord( hh );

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
        randColor(),
        is_buffered
        );
#endif
  }

  u32 t2 = HAL_GetTick();
  u32 dt = t2 - t1;

  logg( "%lu HOLLOW RECTS:      t1 %lu   t2 %lu   dt %lu ms", N, t1, t2, dt );

  return dt;
}

u32 MyGraphics::testTexts( u32 N, u16 ww, u16 hh, bool is_buffered )
{
  u32 t1 = HAL_GetTick();

  TextAttr text_attr;
  //text_attr.font      = &font_16x26;
  text_attr.font      = &font_11x18;
  //text_attr.font      = &font_7x10;
  text_attr.color     = COLOR_RED;
  text_attr.bk_color  = COLOR_BLACK;
  text_attr.origin_x  = 0;
  text_attr.origin_y  = 0;

  const u16 CHARS_COUNT = 10;
  const u16 TEXT_W = text_attr.font->width * CHARS_COUNT;
  const u16 TEXT_H = text_attr.font->height;
  const u32 Ndiv2 = N / 2;

  for( u32 i = 0; i < N; i++ )
  {
    if ( i > Ndiv2 )
      text_attr.color = COLOR_BLUE;

    text_attr.origin_x = Random::randWord( ww - TEXT_W );
    text_attr.origin_y = Random::randWord( hh - TEXT_H );

#ifdef USE_NOT_MY_LIBRARY
    ST7735_DrawString( text_attr.origin_x, text_attr.origin_y, "0123456789",
        Font_11x18,
        text_attr.color, COLOR_BLACK );
#else
    drawString( text_attr, "0123456789", is_buffered, 1 );
#endif
  }

  u32 t2 = HAL_GetTick();
  u32 dt = t2 - t1;

  logg( "%lu TEXTS:             t1 %lu   t2 %lu   dt %lu ms", N, t1, t2, dt );

  return dt;
}

void MyGraphics::showTestResults( bool is_buffered, u32 dt_lines, u32 dt_hollow_circles, u32 dt_filled_circles, u32 dt_hollow_rects, u32 dt_filled_rects, u32 dt_texts, u32 n1, u32 n2, u32 n3, u32 n4, u32 n5, u32 n6 )
{
  TextAttr text_attr;
  //text_attr.font      = &font_16x26;
  text_attr.font      = &font_11x18;
  text_attr.color     = COLOR_WHITE;
  text_attr.bk_color  = COLOR_BLACK;
  text_attr.origin_x  = 0;
  text_attr.origin_y  = 20;

  char buf1[40];
  char buf2[40];
  char buf3[40];
  char buf4[40];
  char buf5[40];
  char buf6[40];
  sprintf( buf1, "Lines:          %lu (%lu)", dt_lines         , n1 );
  sprintf( buf2, "Hollow circles: %lu (%lu)", dt_hollow_circles, n2 );
  sprintf( buf3, "Filled circles: %lu (%lu)", dt_filled_circles, n3 );
  sprintf( buf4, "Hollow rects:   %lu (%lu)", dt_hollow_rects  , n4 );
  sprintf( buf5, "Filled rects:   %lu (%lu)", dt_filled_rects  , n5 );
  sprintf( buf6, "Texts:          %lu (%lu)", dt_texts         , n6 );

  drawString( text_attr, buf1, is_buffered, 1 );    text_attr.origin_y += 20;
  drawString( text_attr, buf2, is_buffered, 1 );    text_attr.origin_y += 20;
  drawString( text_attr, buf3, is_buffered, 1 );    text_attr.origin_y += 20;
  drawString( text_attr, buf4, is_buffered, 1 );    text_attr.origin_y += 20;
  drawString( text_attr, buf5, is_buffered, 1 );    text_attr.origin_y += 20;
  drawString( text_attr, buf6, is_buffered, 1 );    text_attr.origin_y += 20;
}

#endif // USE_GRAPHICS_TESTS
#endif // USE_DISPLAY_SPI
