#pragma once

#include "graphics_include.h"


class UiBackground
{
private:
  MyGraphics & gr;
  MyColor color;

public:
  UiBackground( MyGraphics & gr, MyColor color, bool show = false );
  ~UiBackground();

  void redraw();
  void redrawDirect();
};

