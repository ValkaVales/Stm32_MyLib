#pragma once

#include "../LcdAndTouch/lcd.h"
#include "../Types/structs.h"
#include "Config/the_lib_config.hpp"
#include <zygo/math/vector/vec2short.h>

using namespace zygo;


#ifdef USE_DISPLAY_SPI

class MyGraphics
{
private:
  LcdAndTouch & lcd;
  MySpi & spi;
  Vector2i screen_size;

  u16 buf_height_for_spi;
  u16 spi_buf_size;

#ifdef USE_SCREEN_BUFFERING
  u16 max_height_for_buffered;
  u32 buf_size;
#ifndef USE_STATIC_SCREEN_BUF_NOT_DYNAMICALLY_ALLOCATED
  u16 * screen_buf; // default DMA TX buffer
#endif
  u8 cur_dma_block_idx;
#endif

#ifdef USE_DIGITS_SUB_BUFFERING
  u16 * font3_buf;
  MyColor text_caching_color_2;
#endif

public:
  MyGraphics(
        LcdAndTouch & lcd
#ifdef USE_DIGITS_SUB_BUFFERING
      , MyColor text_bk_color
      , MyColor text_caching_color_1
      , MyColor text_caching_color_2
#endif
      );

  ~MyGraphics();

  inline u16 screenW() const { return screen_size.width; }
  inline u16 screenH() const { return screen_size.height; }

#ifdef USE_SCREEN_BUFFERING
  void flushBufferUsingDMA();
  void flushEntireScreenUsingDMA();
  bool isPreviousDmaTransmitted() const;
  void waitForPreviousDMA();
  bool isEntireScreen_transmittedToDMA() const { return cur_dma_block_idx == 0; }
#endif

  inline void drawPixel(
      i16 x,
      i16 y,
      MyColor color,
      bool is_buffered
      )
  {
#ifdef USE_SCREEN_BUFFERING
    if ( is_buffered )
      drawPixelToBuf( x, y, color );
    else
#endif
      drawPixelDirect( x, y, color );
  }

#ifdef USE_SCREEN_BUFFERING
  void drawPixelToBuf(
      i16 x,
      i16 y,
      MyColor color
      );
#endif

  void drawPixelDirect(
      i16 x,
      i16 y,
      MyColor color
      );

  void horizLine(
      i16 x0,
      i16 x1,
      i16 y,
      MyColor color,
      bool is_buffered// = true
      );
  void vertLine(
      i16 x,
      i16 y0,
      i16 y1,
      MyColor color,
      bool is_buffered// = true
      );
#ifdef USE_SCREEN_BUFFERING
  void vertDottedBufferedLine(
      i16 x,
      i16 y0,
      i16 y1,
      MyColor color
      );
#endif

  void drawLine(
      i16 x0,
      i16 y0,
      i16 x1,
      i16 y1,
      MyColor color,
      bool is_buffered// = true
      );

  void hollowRect(
      i16 x,
      i16 y,
      u16 w,
      u16 h,
      MyColor color,
      bool is_buffered// = true
      );

  inline void fillRect(
      i16 x,
      i16 y,
      u16 w,
      u16 h,
      MyColor color,
      bool is_buffered// = true
      )
  {
#ifdef USE_SCREEN_BUFFERING
    if ( is_buffered )
      fillRectToBuf( x, y, w, h, color );
    else
#endif
      fillRectDirect( x, y, w, h, color );
  }

#ifdef USE_SCREEN_BUFFERING
  void fillRectToBuf(
      i16 x,
      i16 y,
      u16 w,
      u16 h,
      MyColor color
      );
#endif

  void fillRectDirect(
      i16 x,
      i16 y,
      u16 w,
      u16 h,
      MyColor color
      );

  void hollowCircle(
      i16 x,
      i16 y,
      i16 r,
      MyColor color,
      bool is_buffered
      );
  void fillCircle(
      i16 x,
      i16 y,
      i16 r,
      MyColor color,
      bool is_buffered
      );

#ifdef USE_SCREEN_BUFFERING
  void fillBufferedScreen ( MyColor color );
#endif
  void fillDirectScreen   ( MyColor color );

  void fillScreen( MyColor color, bool is_buffered )
  {
#ifdef USE_SCREEN_BUFFERING
    if ( is_buffered )
      fillBufferedScreen( color );
    else
#endif
      fillDirectScreen( color );
  }

  void drawBitmapDirect(
      i16 x,
      i16 y,
      u16 w,
      u16 h,
      u8 * bmp // 1-byte for each point
      );

  inline void drawChar( TextAttr attr, char ch, u8 scale, bool is_buffered )
  {
#ifdef USE_SCREEN_BUFFERING
    if ( is_buffered )
      drawCharToBuf( attr, ch, scale );
    else
#endif
      drawCharDirect( attr, ch, scale );
  }

#ifdef USE_SCREEN_BUFFERING
  void drawCharToBuf  ( TextAttr attr, char ch, u8 scale );
#endif

  void drawCharDirect ( TextAttr attr, char ch, u8 scale );

  void drawString(
      TextAttr attr,
      const char * str,
      bool is_buffered,
      u8 scale,
      const char * was_str = NULL
      );

  i16 printInRect(   // returns x-coordinate of the rightest symbol
      i16 x,
      i16 y,
      u16 w,
      u16 h,
      MyColor color,
      MyColor bk_color,
      char const * s,
      MyFont font,
      bool is_buffered,
      u8 scale = 1,
      char const * was_str = NULL
      );

  // Tests
#ifdef USE_GRAPHICS_TESTS
  void runAllSpeedTests();
#endif

  // ------------------------------------------------------------------------------- Private methods
private:
  inline u32 idxFromPoint( u16 x, u16 y ) { return x + y * screen_size.width; }

#ifdef USE_DIGITS_SUB_BUFFERING
  void cacheCharToBuf( TextAttr attr, char ch, u16 * buf, u8 w, u8 h );
#endif

  void transmitOneColorAsArray(
      u32 size,
      u16 color_le // already byte-swapped (LE)
      );

private:
#ifdef USE_SCREEN_BUFFERING
  void drawPixelToBuf_NoCheck(
      i16 x,
      i16 y,
      MyColor color_le // already byte-swapped (LE)
      );
#endif

  void drawPixelDirect_NoCheck(
      i16 x,
      i16 y,
      MyColor color_le // already byte-swapped (LE)
      );

#ifdef USE_18BIT_COLOR
  void send18bitPixelDirect( MyColor color );
#endif

#ifdef USE_SCREEN_BUFFERING
  bool checkPixelBuffered(
      i16 x,
      i16 y
      );
#endif
  bool checkPixelDirect(
      i16 x,
      i16 y
      );

  bool clipRect(
      i16 & x,
      i16 & y,
      u16 & w,
      u16 & h,
      bool is_buffered
      );

  void fillQuarterOfCircle(
      i16 x,
      i16 y,
      i16 r,
      u8 corners,
      i16 delta,
      MyColor color,
      bool is_buffered
      );

  //
#ifdef USE_SCREEN_BUFFERING
  void calcMaxBufferedHeight();
#endif

  // Tests
#ifdef USE_GRAPHICS_TESTS
#ifdef TEST_RANDOM_IN_GRAPHICS_TESTS
  void testRandom_drawHistogram( u32 N, u16 ww, u16 hh, bool is_buffered );
  void testPixels              ( u32 N, u16 ww, u16 hh, bool is_buffered );
#endif
  u32 testLines         ( u32 N, u16 ww, u16 hh, bool is_buffered );
  u32 testHollowCircles ( u32 N, u16 ww, u16 hh, bool is_buffered );
  u32 testFilledCircles ( u32 N, u16 ww, u16 hh, bool is_buffered );
  u32 testFilledRects   ( u32 N, u16 ww, u16 hh, bool is_buffered );
  u32 testHollowRects   ( u32 N, u16 ww, u16 hh, bool is_buffered );
  u32 testTexts         ( u32 N, u16 ww, u16 hh, bool is_buffered );
  void showTestResults  ( bool is_buffered, u32 dt_lines, u32 dt_hollow_circles, u32 dt_filled_circles, u32 dt_hollow_rects, u32 dt_filled_rects, u32 dt_texts, u32 n1, u32 n2, u32 n3, u32 n4, u32 n5, u32 n6 );
#endif // USE_GRAPHICS_TESTS
};

#endif // USE_DISPLAY_SPI

