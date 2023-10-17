#pragma once


enum class ScreenOrientation
{
  PORTRAIT,
  LANDSCAPE,
  PORTRAIT_2,
  LANDSCAPE_2
};

enum class TouchCalibrationType
{
  SCALAR,
  THREE_POINTS
};

enum class TouchPressed
{
  No,
  Yes,
  Partly
};

enum class TouchEvent
{
  Down,
  Up,
  Move,
};

