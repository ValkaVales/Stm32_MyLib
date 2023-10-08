extern "C" {
#include "app_c_wrapper.h"
}

#include "app.h"
#include "../Dbg/dbg.h"
#include "../Libs/Timer/DWT_Delay.h"


App * g_app = NULL;

extern "C" void initApp( SPI_HandleTypeDef * hspi, UART_HandleTypeDef * huart, HRTIM_HandleTypeDef * hhrtim )
{
  initDelay();
  initDbg( huart );
  g_app = new App( hspi, hhrtim );
}

extern "C" void runApp()
{
  g_app->run();
}

extern "C" void runLcdTests()
{
  g_app->runLcdSpeedTest();
}

extern "C" void onTouchInterrupt()
{
#ifdef USE_TOUCH
  g_app->onTouchInterrupt();
#endif
}

extern "C" void onHRTimerFault2()
{
  g_app->onHRTimerFault();
}

extern "C" void logString( char const * s )
{
  logg( s );
}
