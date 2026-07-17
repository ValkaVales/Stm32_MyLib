#pragma once


#include "enums.h"
#include "consts.h"
//#include "MyMath/Vector/vector2i.h"
#include <zygo/math/vector/vec2short.h>

#include "../Font/my_font.h"


struct ScalarCalibrator
{
  Vector2i p1;
  Vector2i p2;
};

struct ThreePointCalibrator
{
  Vector2i scale;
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
/*struct ColorRgb
{
  i16 red;
  i16 green;
  i16 blue;
};*/

struct TextAttr
{
  MyFontStruct const * font;
  MyColor color;
  MyColor bk_color;
  i16 origin_x;
  i16 origin_y;
};


