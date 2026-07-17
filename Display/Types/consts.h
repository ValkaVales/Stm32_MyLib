#pragma once

#include <zygo/core/types.h>
#include "Config/the_lib_config.hpp"

using namespace zygo;


const u32 MAX_SPI_TX_FILL_SIZE  = 0xffffu; // Because of u16 size in HAL_SPI_Transmit_DMA function and structures


#ifdef USE_DIGITS_SUB_BUFFERING
const u8 FONT3_W = 16;
const u8 FONT3_H = 26;
const u16 FONT3_CHAR_SIZE = FONT3_W * FONT3_H;

const u8 FONT_BUFFERED_CHARS_COUNT = 20; // 10 digits in 2 colors each
#endif

typedef u16 MyColor;
typedef u8  I2cColor;

extern MyColor const COLOR_BLACK;
extern MyColor const COLOR_DARKGREY;
extern MyColor const COLOR_LIGHTGREY;
extern MyColor const COLOR_ALMOSTWHITE;
extern MyColor const COLOR_WHITE;

extern MyColor const COLOR_BLUE;
extern MyColor const COLOR_LIGHTBLUE;
extern MyColor const COLOR_NAVY;
extern MyColor const COLOR_GREEN;
extern MyColor const COLOR_GREEN2;
extern MyColor const COLOR_DARKGREEN;
extern MyColor const COLOR_RED;
extern MyColor const COLOR_LIGHTRED;
extern MyColor const COLOR_MAROON;

extern MyColor const COLOR_YELLOW;
extern MyColor const COLOR_ORANGE;
extern MyColor const COLOR_PINK;
extern MyColor const COLOR_PURPLE;

extern MyColor const COLOR_CYAN;
extern MyColor const COLOR_DARKCYAN;
extern MyColor const COLOR_OLIVE;
extern MyColor const COLOR_GREENYELLOW;


inline MyColor toMyColor( u32 color24 )
{
  u8 b = color24 & 0xff;  color24 >>= 8;
  u8 g = color24 & 0xff;  color24 >>= 8;
  u8 r = color24 & 0xff;

  return
      ((r & 0xf8) << 8)
    | ((g & 0xfc) << 3)
    | (b >> 3);
}

