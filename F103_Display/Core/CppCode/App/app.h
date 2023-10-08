#pragma once

#include "../../../MyCppLib/Display/LcdAndTouch/lcd.h"
#include "../../../MyCppLib/Display/MyGraphics/my_graphics.h"

//#define USE_TOUCH
//#define APP_TESTS


class App
{
private:
  static App * _app;

  SpiPorts spi_ports;
  LcdAndTouch lcd;
  MyGraphics gr;

public:
  App( SPI_HandleTypeDef * hspi, HRTIM_HandleTypeDef * hhrtim );
  ~App();

  void run();
  void runLcdSpeedTest();

#ifdef USE_TOUCH
  void onTouchInterrupt();
#endif

private:
  void updateUi();

#ifdef USE_TOUCH
  void onTouchEvent( TouchEvent event, u16 x, u16 y, u32 pressed_duration );

  static void touchBegin( u16 x, u16 y );
  static void touchEnd  ( u16 x, u16 y, u32 pressed_duration );
  static void touchMove ( u16 x, u16 y );
#endif

#ifdef APP_TESTS
  void testLines        ( u32 N, bool is_buffered );
  void testHollowCircles( u32 N, bool is_buffered );
  void testFilledCircles( u32 N, bool is_buffered );
  void testFilledRects  ( u32 N, bool is_buffered );
  void testHollowRects  ( u32 N, bool is_buffered );
  void testTexts        ( u32 N, bool is_buffered );
#endif
};
