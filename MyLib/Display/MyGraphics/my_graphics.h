#pragma once

#include "../MySpi/my_spi.h"
#include "../Types/consts.h"
#include "../Types/structs.h"

/*
#define __ILI9341_COLOR565(r,g,b) \
    ( (((r) & 0xF8) << 8) |  \
      (((g) & 0xFC) << 3) |  \
      (((b) & 0xF8) >> 3) )

#define __ILI9341_COLOR565_RGB(rgb) \
    __ILI9341_COLOR565((rgb).red, (rgb).green, (rgb).blue)

#define __ILI9341_RGB(r,g,b) \
    (color_rgb_t){ .red = (r), .green = (g), .blue = (b) }
*/


#define USE_SCREEN_BUFFERING

//#ifdef USE_SCREEN_BUFFERING
//#define _drawPixel   drawPixelToBuf
//#define _drawChar    drawCharToBuf
//#define _fillRect    fillRectToBuf
//#else
//#define _drawPixel   drawPixelDirect
//#define _drawChar    drawCharDirect
//#define _fillRect    fillRectDirect
//#define USE_DIGITS_SUB_BUFFERING
//#endif


class MyGraphics
{
private:
  u16 * screen_buf; // default DMA TX buffer
  u16 * font1_buf_for_direct;

#ifdef USE_DIGITS_SUB_BUFFERING
  u16 * font3_buf;
  MyColor text_caching_color_2;
#endif

  MySpi & spi;
  Point2D screen_size;

public:
  MyGraphics(
        MySpi & spi
      , Point2D const & screen_size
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
    if ( is_buffered )
      drawPixelToBuf( x, y, color );
    else
      drawPixelDirect( x, y, color );
  }
  void drawPixelToBuf(
      i16 x,
      i16 y,
      MyColor color
      );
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
  void vertDottedBufferedLine(
      i16 x,
      i16 y0,
      i16 y1,
      MyColor color
      );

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
    if ( is_buffered )
      fillRectToBuf( x, y, w, h, color );
    else
      fillRectDirect( x, y, w, h, color );
  }
  void fillRectToBuf(
      i16 x,
      i16 y,
      u16 w,
      u16 h,
      MyColor color
      );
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

  void fillBufferedScreen ( MyColor color );
  void fillDirectScreen   ( MyColor color );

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
    if ( is_buffered )
      drawCharToBuf( attr, ch, scale );
    else
      drawCharDirect( attr, ch, scale );
  }
  void drawCharToBuf  ( TextAttr attr, char ch, u8 scale );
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

private:
  //color_rgb_t rgb_wheel ( u8 * pos );
  //my_color_t color_wheel( u8 * pos );

  inline static u32 idxFromPoint( u16 x, u16 y ) { return x + y * SCREEN_W; }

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
  void drawPixelToBuf_NoCheck(
      i16 x,
      i16 y,
      MyColor color_le // already byte-swapped (LE)
      );
  void drawPixelDirect_NoCheck(
      i16 x,
      i16 y,
      MyColor color_le // already byte-swapped (LE)
      );

  bool checkPixelBuffered(
      i16 x,
      i16 y
      );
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
};
