#include "my_font.h"


u8 glyphIndex( u8 glyph )
{
  if ( glyph >= FONT_FIRST_GLYPH
    && glyph <= FONT_LAST_GLYPH )
  {
    return glyph - FONT_FIRST_GLYPH;
  }

  return 0; // on error, return index of ASCII space (0x20)
}

