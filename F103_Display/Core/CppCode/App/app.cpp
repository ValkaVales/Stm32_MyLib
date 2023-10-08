#include "app.h"
#include "../../../MyCppLib/Common/common.h"
#include "../Config/pin_config.h"
#include "../../../MyCppLib/Dbg/dbg.h"
#include "../../../MyCppLib/Timer/DWT_Delay.h"
#include <stdio.h>
#include <string.h>


extern HRTIM_HandleTypeDef hhrtim1;

App * App::_app = NULL;


App::App( SPI_HandleTypeDef * hspi, HRTIM_HandleTypeDef * hhrtim )
  : spi_ports (
      DC_PORT,    DC_PIN,
      RESET_PORT, RESET_PIN,
      CS_PORT,    CS_PIN,
      TOUCH_CS_PORT,  TOUCH_CS_PIN
      )

  , lcd (
      hspi,
      spi_ports,

      LcdAndTouch::ST7735,
      ScreenOrientation::LANDSCAPE,

      TOUCH_IRQ_PORT,
      TOUCH_IRQ_PIN,
      true
      )

  , gr(
      lcd.getSpi()
      , lcd.getScreenSize()
#ifdef USE_DIGITS_SUB_BUFFERING
      , BK_COLOR
      , VOLTAGE_COLOR
      , CURRENT_COLOR
#endif
      )
{
  _app = this;

#ifdef USE_TOUCH
  lcd.calibrateByTwoPoints( 200, 340, 3800, 3950 );
//  ili9341_calibrate_3point(_screen, 320, 240,
//       13,    30,
//      312,   113,
//      167,   214,
//     8770,  4320,
//    18240, 30262,
//    30648, 17720);

  lcd.setTouchBeginCallback ( touchBegin );
  lcd.setTouchEndCallback   ( touchEnd   );
  lcd.setTouchMoveCallback  ( touchMove  );
#endif
}

App::~App()
{
}

void App::run()
{
  //static i16 k = 0;

  while ( 1 )
  {
    updateUi();
  }
}

void App::updateUi()
{
  if ( should_be_redrawn )
  {
    should_be_redrawn = false;
    redraw();
  }

  static i16 k = 0;

  if ( ++k >= 100 )
  {
    k = 0;

    devoltage.turnOff();

    //u32 t1 = HAL_GetTick();

    gr.waitForPreviousDMA();

    ui.redrawDirectAppData( app_data, power.getPwm(), power.stabilizationMode() );
    ui.redrawAppData( app_data );

    gr.flushBufferUsingDMA();
  }
}

#ifdef USE_TOUCH
void App::onTouchInterrupt()
{
  lcd.touchInterrupt();
}

void App::onTouchEvent( TouchEvent event, u16 x, u16 y, u32 pressed_duration )
{
  ui.onTouchEvent( event, x, y, pressed_duration );
}

void App::touchBegin( u16 x, u16 y )
{
  _app->onTouchEvent( TouchEvent::Down, x, y, 0U );
}

void App::touchEnd( u16 x, u16 y, u32 pressed_duration )
{
  _app->onTouchEvent( TouchEvent::Up, x, y, pressed_duration );
}

void App::touchMove( u16 x, u16 y )
{
  _app->onTouchEvent( TouchEvent::Move, x, y, 0U );
}
#endif

