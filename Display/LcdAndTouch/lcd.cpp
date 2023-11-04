#include "lcd.h"
#include "Common/common.h"
#include "Dbg/dbg.h"
#include "../Font/my_font.h"
#include "../MyGraphics/my_graphics.h"
#include "lcd_common_commands.h"


void LcdAndTouch::setOrientation( ScreenOrientation new_orientation )
{
  orientation = new_orientation;
  applyOrientation();
}

