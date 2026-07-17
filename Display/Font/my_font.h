#pragma once

#include <zygo/core/types.h>
#include "Config/the_lib_config.hpp"

using namespace zygo;


const u8 FONT_FIRST_GLYPH = ' '; // ASCII 0x20 space
const u8 FONT_LAST_GLYPH  = '~'; // ASCII 0x7E tilde


enum class MyFont : u8
{
  FONT_6_8,
  FONT_7_10,
  FONT_11_18,
  FONT_16_24,
  FONT_16_26
};

struct MyFontStruct
{
  const MyFont font;
  const u8 width;
  const u8 height;
  const u16 glyph[];
};

#ifdef USE_FONT_6X8
extern MyFontStruct const font_6x8;
#endif

#ifdef USE_FONT_7x10
extern MyFontStruct const font_7x10;
#endif

#ifdef USE_FONT_11x18
extern MyFontStruct const font_11x18;
#endif

#ifdef USE_FONT_16x24
extern MyFontStruct const font_16x24;
#endif

#ifdef USE_FONT_16x26
extern MyFontStruct const font_16x26;
#endif


u8 glyphIndex( unsigned char glyph );
MyFontStruct const * fontStructFromFont( MyFont font );

