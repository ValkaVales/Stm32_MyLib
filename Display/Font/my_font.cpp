#include "my_font.h"
#include "Dbg/dbg.h"


u8 glyphIndex( u8 glyph )
{
  if ( glyph >= FONT_FIRST_GLYPH
    && glyph <= FONT_LAST_GLYPH )
  {
    return glyph - FONT_FIRST_GLYPH;
  }

  return 0; // on error, return index of ASCII space (0x20)
}

MyFontStruct const * fontStructFromFont( MyFont font )
{
  switch ( font )
  {
#ifdef USE_FONT_6X8
  case MyFont::FONT_6_8  : return &font_6x8;
#endif
#ifdef USE_FONT_7x10
  case MyFont::FONT_7_10 : return &font_7x10;
#endif
#ifdef USE_FONT_11x18
  case MyFont::FONT_11_18: return &font_11x18;
#endif
#ifdef USE_FONT_16x24
  case MyFont::FONT_16_24: return &font_16x24;
#endif
#ifdef USE_FONT_16x26
  case MyFont::FONT_16_26: return &font_16x26;
#endif
  default:
    logErr( "Unknown font (%u)", font );
    return NULL;
  }
}

