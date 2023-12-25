#include "lcd.h"
#include "Common/common.h"
#include "Dbg/dbg.h"
#include "Timer/cur_time.h"

// This touch scheme requires the touch interrupt GPIO EXTI be set to detect both falling and rising edges.

#ifdef USE_TOUCH

void LcdAndTouch::setTouchBeginCallback( TouchPressedFunc callback )
{
  touch_pressed_begin = callback;
}

void LcdAndTouch::setTouchEndCallback( TouchReleasedFunc callback )
{
  touch_pressed_end = callback;
}

void LcdAndTouch::setTouchMoveCallback( TouchMovedFunc callback )
{
  touch_move = callback;
}

bool LcdAndTouch::getTouchSample( u16 * x, u16 * y )
{
  if ( !isTouchPressed() )
    return false;

  u8 x_cmd = 0xD0; // 1 101 0011   (101 = X)
  u8 y_cmd = 0x90; // 1 001 0011   (001 = Y)
  u8 zeroes_tx[] = { 0x00, 0x00 };

  u8 x_raw[2];
  u8 y_raw[2];

  spi.slowTransmitByte( x_cmd );
  spi.sendAndReceive( sizeof( x_raw ), (u8*)zeroes_tx, x_raw );

  spi.slowTransmitByte( y_cmd );
  spi.sendAndReceive( sizeof( y_raw ), (u8*)zeroes_tx, y_raw );

  u16 xx = *(u16*)x_raw;
  u16 yy = *(u16*)y_raw;

  *x = _TO_LITTLE_ENDIAN( xx ) >> 3;
  *y = _TO_LITTLE_ENDIAN( yy ) >> 3;

  //logg( "            x_raw %u  %u   y_raw %u  %u    x %u  y %u", x_raw[0], x_raw[1], y_raw[0], y_raw[1], *x, *y );
  return true;
}

TouchPressed LcdAndTouch::calcTouchCoordinate(
    u16 * x,
    u16 * y
    )
{
  const u8 TOUCH_NORM_COUNT = 8U;
  const u8 SKIP_COUNT = 2U;

  u8 req_samples = touch_normalize
      ? TOUCH_NORM_COUNT
      : 1U;

  // change SPI clock to 2MHz, max rate supported by XPT2046
  spi.setSpeedSlow();
  spi.selectTouch();

  // Save the samples to array, sort it, and skip first and last one
  u16 num_samples = 0U;
  u16 x_arr[TOUCH_NORM_COUNT];
  u16 y_arr[TOUCH_NORM_COUNT];

  for( i8 i = 0; i < req_samples; ++i )
  {
    u16 xx;
    u16 yy;

    if ( !getTouchSample( &xx, &yy ) )
      continue;

    x_arr[i] = xx;
    y_arr[i] = yy;

    ++num_samples;
  }

  //logg( "AFTER CYCLE    num_samples %u   req_samples %u", num_samples, req_samples );
  spi.slowTransmitByte( 0x00 ); // Sleep

  spi.releaseTouch();
  spi.setSpeedFast(); // restore SPI clock to maximum for LCD

  if ( num_samples < req_samples )
  {
    if ( num_samples > 0 )
      return TouchPressed::Partly;

    return TouchPressed::No;
  }

  //logg( "after compare    num_samples %u   req_samples %u", num_samples, req_samples );

  u32 x_avg = 0U;
  u32 y_avg = 0U;

  if ( TOUCH_NORM_COUNT > 2 * SKIP_COUNT )
  {
    // sort X and Y arrays
    sortArr( x_arr, TOUCH_NORM_COUNT );
    sortArr( y_arr, TOUCH_NORM_COUNT );

    i16 delta_x = x_arr[TOUCH_NORM_COUNT - SKIP_COUNT - 1] - x_arr[SKIP_COUNT];
    i16 delta_y = y_arr[TOUCH_NORM_COUNT - SKIP_COUNT - 1] - y_arr[SKIP_COUNT];

    const i16 MAX_DELTA = 5;

    if ( delta_x > MAX_DELTA || delta_y > MAX_DELTA )
      return TouchPressed::Partly;

    // calc average skipping the first and the last points
    u32 cnt = 0;
    for ( u8 i = SKIP_COUNT; i < TOUCH_NORM_COUNT - SKIP_COUNT; ++i )
    {
      //logg( "    x %u   y %u", x_arr[i], y_arr[i] );
      x_avg += x_arr[i];
      y_avg += y_arr[i];
      ++cnt;
    }

    x_avg /= cnt;
    y_avg /= cnt;

    //logg( "cnt %lu   x_avg %lu   y_avg %lu", cnt, x_avg, y_avg );
  } else
  {
    // calc average
    for ( u8 i = 0; i < TOUCH_NORM_COUNT; ++i )
    {
      x_avg += x_arr[i];
      y_avg += y_arr[i];
    }

    x_avg /= TOUCH_NORM_COUNT;
    y_avg /= TOUCH_NORM_COUNT;
  }

  //logg( s, "            x %u   y %u   num_samples %u\r\n", x_avg, y_avg, num_samples );

  Vector2i coord = projectTouchCoordinate( x_avg, y_avg );

  *x = coord.x;
  *y = coord.y;

  return TouchPressed::Yes;
}

void LcdAndTouch::touchInterrupt()
{
  //const u32 MIN_PRESSED_DURATION        = 20;
  const u32 MIN_TOUCH_RELEASED_DURATION = 30;
  u32 touch_released_duration;
  u32 touch_pressed_duration;

  u16 x_pos;
  u16 y_pos;

  TouchPressed pressed = calcTouchCoordinate( &x_pos, &y_pos );

  if ( !touch_pressed )
  {
    if ( pressed == TouchPressed::Yes )
    {
      touch_pressed_start_time = curMillisecond();
      touch_released_duration = touch_pressed_start_time - touch_released_start_time;

      //logg( "PRESSED   released %lu  pressed %lu   RELEASED duration %lu", touch_released_start_time, touch_pressed_start_time, touch_released_duration );

      if ( touch_released_duration >= MIN_TOUCH_RELEASED_DURATION )
      {
        touch_pressed = true;

        if ( NULL != touch_pressed_begin )
          touch_pressed_begin( x_pos, y_pos );
      }
    }
  } else
  {
    switch ( pressed )
    {
    case TouchPressed::No:
      touch_released_start_time = curMillisecond();
      touch_pressed_duration = touch_released_start_time - touch_pressed_start_time;

      //logg( "RELEASED   pressed %lu  released %lu   duration %lu", touch_pressed_start_time, touch_released_start_time, touch_pressed_duration );

      //if ( touch_pressed_duration >= MIN_PRESSED_DURATION )
      {
        touch_pressed = false;

        if ( NULL != touch_pressed_end )
          // Use the last-known valid touch coordinate, since the current state does not have a valid touch.
          touch_pressed_end( touch_coordinate.x, touch_coordinate.y, touch_pressed_duration );
      }
      break;

    case TouchPressed::Yes:
      // Just moving
      if ( NULL != touch_move )
        touch_move( x_pos, y_pos );
      break;

    default:
      break;
    }
  }

  // Update the saved pos
  if ( touch_pressed )
  {
    touch_coordinate.x = x_pos;
    touch_coordinate.y = y_pos;
  }
}

bool LcdAndTouch::isTouchPressed()
{
  //GPIO_PinState res = HAL_GPIO_ReadPin( touch_irq_port, touch_irq_pin );
  //return (GPIO_PIN_RESET == res);

  return !pin_touch_irq.read();
}

#endif // USE_TOUCH
