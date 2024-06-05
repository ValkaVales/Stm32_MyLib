#pragma once

#include "graphics_include.h"
#include <vector>
#include <string>

using namespace std;


#if defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)

class UiSelfScrollingText
{
private:
#ifdef USE_DISPLAY_SPI
  MyGraphics & gr;
  MyColor color;
  MyColor bk_color;
  MyColor border_color;
#elif defined(USE_DISPLAY_I2C)
  I2cGraphics & gr;
  I2cColor color;
  I2cColor bk_color;
  I2cColor border_color;
#endif

  i16 x0;
  i16 y0;
  i16 w;
  i16 h;

  MyFont font;
  GrFlags flags;

  vector<string> lines;
  string prev_line_behind_cur_line;

  u8 max_lines_count;
  u8 cur_line_idx_on_screen;

  u8 max_str_len;
  u8 font_height;

  u16 prev_delimiter_y;
  u8 delimiter_width;

  //bool redraw_bk;

public:
  UiSelfScrollingText(
#ifdef USE_DISPLAY_SPI
      MyGraphics & gr,
#elif defined(USE_DISPLAY_I2C)
      I2cGraphics & gr,
#endif
      i16 x,
      i16 y,
      i16 w,
      i16 h,

#ifdef USE_DISPLAY_SPI
      MyColor color,
      MyColor bk_color,
      MyColor border_color,
#elif defined(USE_DISPLAY_I2C)
      I2cColor color,
      I2cColor bk_color,
      I2cColor border_color,
#endif

      MyFont font,
      GrFlags flags,

      bool show = false
      );

  ~UiSelfScrollingText();

  void setDelimiterWidth( u8 delimiter_width ) { this->delimiter_width = delimiter_width; }

  void redraw( bool force_redraw_bk = false );

  void clear();
  void addTextLine( char const * s, bool should_redraw = true );

private:
  void drawBk();
  void drawOneLine( int y, char const * s, char const * prev_s = NULL );
  void drawCurLineDelimiter( int y );

  inline bool isBuffered() const { return (flags & GRF_BUFFERED); }
};

#endif // defined(USE_DISPLAY_SPI) || defined(USE_DISPLAY_I2C)
