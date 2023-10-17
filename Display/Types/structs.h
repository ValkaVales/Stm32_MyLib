#pragma once


#include "enums.h"
#include "consts.h"
#include "Common/point2d.h"

#include "../Font/my_font.h"


struct ScalarCalibrator
{
  Point2D p1;
  Point2D p2;
};

struct ThreePointCalibrator
{
  Point2D scale;
  i32 delta_x; // i16??
  i32 delta_y; // i16??
  float   alpha_x;
  float   beta_x;
  float   alpha_y;
  float   beta_y;
};


typedef void (*TouchPressedFunc)( u16, u16 );
typedef void (*TouchReleasedFunc)( u16, u16, u32 );
typedef void (*TouchMovedFunc)( u16, u16 );

// -----------------------------------------
struct ColorRgb
{
  i16 red;
  i16 green;
  i16 blue;
};

struct TextAttr
{
  MyFontStruct const * font;
  MyColor color;
  MyColor bk_color;
  u16 origin_x;
  u16 origin_y;
};


