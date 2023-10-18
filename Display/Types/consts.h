#pragma once

#include "Common/types.h"


// TODO: remove it!
//const u16 SCREEN_W          = 320U;
//const u16 SCREEN_H1         = 190U;//195U;
//const u16 SCREEN_H2         = 240U;
//const u16 SCREEN_BUF_H      = SCREEN_H1;
//const u16 SCREEN_SPI_BUF_H  = 102U; // SCREEN_W * SCREEN_SPI_BUF_H should be less than 32768 (because of u16 size in HAL_SPI_Transmit_DMA function and structures)

//const u32 SCREEN_BUFFER_SIZE    = 60800U;//(u32)SCREEN_BUF_H * (u32)SCREEN_W;
const u32 MAX_SPI_TX_FILL_SIZE  = 32768U;//SCREEN_W * SCREEN_SPI_BUF_H;

const u8 FONT1_W = 7;
const u8 FONT1_H = 10;
const u16 FONT1_CHAR_SIZE = FONT1_W * FONT1_H;

const u8 FONT2_W = 11;
const u8 FONT2_H = 18;

const u8 FONT3_W = 16;
const u8 FONT3_H = 26;
const u16 FONT3_CHAR_SIZE = FONT3_W * FONT3_H;

const u8 FONT_BUFFERED_CHARS_COUNT = 20; // 10 digits in 2 colors each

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

