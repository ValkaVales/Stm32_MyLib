#pragma once

#include "../LcdAndTouch/lcd.h"
#include "../Types/structs.h"
#include "Config/the_lib_config.hpp"


#ifdef USE_SPI

class MyGraphics
{
private:
  LcdAndTouch & lcd;
  MySpi & spi;
  Point2D screen_size;

  u16 buf_height_for_spi;
  u16 spi_buf_size;

#ifdef USE_SCREEN_BUFFERING
  u16 max_height_for_buffered;
  u16 buf_size;
  u16 * screen_buf; // default DMA TX buffer
#endif

  //u16 * font1_buf_for_direct; // buffer for font char drawing (in direct mode)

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

#ifdef USE_SCREEN_BUFFERING
  void flushBufferUsingDMA();
  void waitForPreviousDMA();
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

  /*void drawBitmapDirect(
      i16 x,
      i16 y,
      u16 w,
      u16 h,
      MyColor color,
      MyColor bk_color,
      u8 * bmp // 1-byte for each point
      );
  */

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
      i16 w,
      i16 h,
      MyColor color,
      MyColor bk_color,
      char const * s,
      MyFont font,
      bool is_buffered,
      u8 scale = 1,
      char const * was_str = NULL
      );

  static MyFontStruct const * fontStructFromFont( MyFont font );

  // Tests
#ifdef USE_GRAPHICS_TESTS
  void runAllSpeedTests();
#endif

private:
  //color_rgb_t rgb_wheel ( u8 * pos );
  //my_color_t color_wheel( u8 * pos );

  inline u32 idxFromPoint( u16 x, u16 y ) { return x + y * screen_size.width; }

#ifdef USE_DIGITS_SUB_BUFFERING
  void cacheCharToBuf( TextAttr attr, char ch, u16 * buf, u8 w, u8 h );
#endif

  void setAddressRect(
      u16 x0,
      u16 y0,
      u16 x1,
      u16 y1
      );

  void transmitColorsArray(
      u32 size,
      u16 * buf, // already byte-swapped (LE)
      bool wait,
      bool is_buffered
      );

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
  void testLines        ( u32 N, u16 ww, u16 hh, bool is_buffered );
  void testHollowCircles( u32 N, u16 ww, u16 hh, bool is_buffered );
  void testFilledCircles( u32 N, u16 ww, u16 hh, bool is_buffered );
  void testFilledRects  ( u32 N, u16 ww, u16 hh, bool is_buffered );
  void testHollowRects  ( u32 N, u16 ww, u16 hh, bool is_buffered );
  void testTexts        ( u32 N, u16 ww, u16 hh, bool is_buffered );
#endif // USE_GRAPHICS_TESTS
};

#endif // USE_SPI

