#pragma once

#include "../../../Common/types.h"


enum class MyFont
{
  FONT_7_10,
  FONT_11_18,
  FONT_16_26
};

struct MyFontStruct
{
  const MyFont font;
  const u8 width;
  const u8 height;
  const u16 glyph[];
};

extern MyFontStruct const font_7x10;
extern MyFontStruct const font_11x18;
extern MyFontStruct const font_16x26;

u8 glyph_index( unsigned char glyph );

