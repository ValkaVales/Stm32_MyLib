#pragma once

#include "../LcdAndTouch/lcd.h"
#include "../Types/structs.h"
#include "Config/the_lib_config.hpp"


#ifdef USE_DISPLAY_I2C

class I2cGraphics
{
private:
  LcdAndTouch & lcd;
  MyI2c & i2c;
  Vector2i screen_size;

  u16 buf_size;
  u8 * screen_buf;

#ifdef USE_FAST_I2C_FONT_6X8
  u8 * fast_font_data_6x8;
#endif

public:
  I2cGraphics( LcdAndTouch & lcd );
  ~I2cGraphics();

  inline u16 screenW() const { return screen_size.width; }
  inline u16 screenH() const { return screen_size.height; }

  void flushBufferUsingDMA();
  void flushVertLine( u8 x );
  void waitForPreviousDMA();

  void drawPixel(
      i16 x,
      i16 y,
      I2cColor color,
      bool is_buffered_fake = false
      );

  void horizLine(
      i16 x0,
      i16 x1,
      i16 y,
      I2cColor color,
      bool is_buffered_fake = false
      );
  void vertLine(
      i16 x,
      i16 y0,
      i16 y1,
      I2cColor color,
      bool is_buffered_fake = false
      );

  void vertDottedLine(
      i16 x,
      i16 y0,
      i16 y1,
      I2cColor color,
      bool is_buffered_fake = false
      );

  void drawLine(
      i16 x0,
      i16 y0,
      i16 x1,
      i16 y1,
      I2cColor color,
      bool is_buffered_fake = false
      );

  void hollowRect(
      i16 x,
      i16 y,
      u16 w,
      u16 h,
      I2cColor color,
      bool is_buffered_fake = false
      );

  void fillRect(
      i16 x,
      i16 y,
      u16 w,
      u16 h,
      I2cColor color,
      bool is_buffered_fake = false
      );

  void hollowCircle(
      i16 x,
      i16 y,
      i16 r,
      I2cColor color,
      bool is_buffered_fake = false
      );
  void fillCircle(
      i16 x,
      i16 y,
      i16 r,
      I2cColor color,
      bool is_buffered_fake = false
      );

  void fillScreen(
      I2cColor color,
      bool is_buffered_fake = false
      );

  void drawChar( TextAttr attr, char ch );

#ifdef USE_FAST_I2C_FONT_6X8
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
      u16 w,
      u16 h,
      I2cColor color,
      I2cColor bk_color,
      char const * s,
      MyFont font,
      bool fast,
      char const * was_str = NULL
      );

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

  inline i16 xyToIdx( i16 x, i16 y ) const  { return x + (y >> 3) * screen_size.width
#ifdef USE_DISPLAY_I2C_DMA
      + 1
#endif
      ; }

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

#ifdef USE_FAST_I2C_FONT_6X8
  void generateFastFont6x8();
#endif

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

#endif // USE_DISPLAY_I2C
