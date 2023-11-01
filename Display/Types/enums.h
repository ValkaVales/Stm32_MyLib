#pragma once


enum class ScreenOrientation
{
  PORTRAIT,
  LANDSCAPE,
  PORTRAIT_2,
  LANDSCAPE_2
};

enum class ScanDirection
{
  L2R_U2D = 0, // Left to right, Up to down
  L2R_D2U = 1,
  R2L_U2D = 2,
  R2L_D2U = 3,
  U2D_L2R = 4,
  U2D_R2L = 5,
  D2U_L2R = 6,
  D2U_R2L = 7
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

