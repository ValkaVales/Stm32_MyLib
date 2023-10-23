#pragma once

#include "../LcdAndTouch/lcd.h"
#include "../Types/structs.h"
#include "Config/the_lib_config.hpp"


#ifdef USE_I2C

class I2cGraphics
{
private:
  LcdAndTouch & lcd;
  MyI2c & i2c;
  Point2D screen_size;

  u16 buf_size;
  u8 * screen_buf;

#ifdef USE_FAST_INVERSED_FONT_6X8
  u8 * inversed_font_data_6x8;
#endif

public:
  I2cGraphics( LcdAndTouch & lcd );
  ~I2cGraphics();

  void flushBufferUsingDMA();
  void waitForPreviousDMA();

  void drawPixel(
      i16 x,
      i16 y,
      I2cColor color
      );
  /*void clearPixel(
      i16 x,
      i16 y
      );*/

  void horizLine(
      i16 x0,
      i16 x1,
      i16 y,
      I2cColor color
      );
  void vertLine(
      i16 x,
      i16 y0,
      i16 y1,
      I2cColor color
      );

  void vertDottedLine(
      i16 x,
      i16 y0,
      i16 y1,
      I2cColor color
      );

  void drawLine(
      i16 x0,
      i16 y0,
      i16 x1,
      i16 y1,
      I2cColor color
      );

  void hollowRect(
      i16 x,
      i16 y,
      u16 w,
      u16 h,
      I2cColor color
      );

  void fillRect(
      i16 x,
      i16 y,
      u16 w,
      u16 h,
      I2cColor color
      );

  void hollowCircle(
      i16 x,
      i16 y,
      i16 r,
      I2cColor color
      );
  void fillCircle(
      i16 x,
      i16 y,
      i16 r,
      I2cColor color
      );

  void fillScreen( I2cColor color );

  void drawChar( TextAttr attr, char ch );

#ifdef USE_FAST_INVERSED_FONT_6X8
  void drawCharFast( TextAttr attr, char ch ); // only for 6x8 font, only when y%8 == 0
#endif

  void drawString(
      TextAttr attr,
      const char * str,
      bool fast,
      const char * was_str = NULL
      );

  i16 printInRect(   // returns x-coordinate of the rightest symbol
      i16 x,
      i16 y,
      i16 w,
      i16 h,
      I2cColor color,
      I2cColor bk_color,
      char const * s,
      MyFont font,
      bool fast,
      char const * was_str = NULL
      );

  static MyFontStruct const * fontStructFromFont( MyFont font );

  // Tests
#ifdef USE_GRAPHICS_TESTS
  void runAllSpeedTests();
#endif

private:
  inline void drawPixel_NoCheck( i16 x, i16 y, I2cColor color )
  {
    if ( color )
      drawPixel_NoCheck( x, y );
    else
      clearPixel_NoCheck( x, y );
  }

  inline void drawPixel_NoCheck ( i16 x, i16 y )  { screen_buf[ xyToIdx(x, y) ] |=   1 << (y & 0x07) ; }
  inline void clearPixel_NoCheck( i16 x, i16 y )  { screen_buf[ xyToIdx(x, y) ] &= ~(1 << (y & 0x07)); }

  inline i16 xyToIdx( i16 x, i16 y ) const  { return 1 + x + (y >> 3) * screen_size.width; }

  bool checkPixel(
      i16 x,
      i16 y
      );

  bool clipRect(
      i16 & x,
      i16 & y,
      u16 & w,
      u16 & h
      );

  void fillQuarterOfCircle(
      i16 x,
      i16 y,
      i16 r,
      u8 corners,
      i16 delta,
      I2cColor color
      );

#ifdef USE_FAST_INVERSED_FONT_6X8
  void generateInversedFont6x8();
#endif

  //void startDmaUpdating();
  //void stopDmaUpdating();

  // Tests
#ifdef USE_GRAPHICS_TESTS
  void testFPS          ( u32 N, u16 ww, u16 hh );
  void testLines        ( u32 N, u16 ww, u16 hh );
  void testHollowCircles( u32 N, u16 ww, u16 hh );
  void testFilledCircles( u32 N, u16 ww, u16 hh );
  void testFilledRects  ( u32 N, u16 ww, u16 hh );
  void testHollowRects  ( u32 N, u16 ww, u16 hh );
  void testTexts        ( u32 N, u16 ww, u16 hh, bool fast );
#endif // USE_GRAPHICS_TESTS
};

#endif // USE_I2C
