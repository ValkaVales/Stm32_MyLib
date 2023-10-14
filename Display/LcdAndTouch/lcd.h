#pragma once

#include "../Types/structs.h"
#include "../MySpi/my_spi.h"


class LcdAndTouch
{
public:
  enum LcdType
  {
    LCD_ILI9341_320x240,
    LCD_ST7735_160x128,
    LCD_ST7789_240x240,
    LCD_ST7789_240x320
  };

private:
  MySpi spi;
  LcdType lcd_type;

  ScreenOrientation orientation;
  Point2D screen_size;

  Point2D               touch_coordinate;
  TouchCalibrationType  touch_calibration;
  ScalarCalibrator      touch_scalar;
  ThreePointCalibrator  touch_3point;

  TouchPressedFunc  touch_pressed_begin;
  TouchReleasedFunc touch_pressed_end;
  TouchMovedFunc    touch_move;

  //GPIO_TypeDef *touch_irq_port;
  //u16           touch_irq_pin;

  bool touch_normalize;
  bool touch_pressed;

  u32 touch_pressed_start_time;
  u32 touch_released_start_time;

  bool has_xy_shifts;
  u16 shift_x;
  u16 shift_y;

public:
  LcdAndTouch(
      SPI_HandleTypeDef * spi_hal,
      SpiPorts & spi_ports,

      LcdType lcd_type,
      ScreenOrientation orientation,

      //GPIO_TypeDef * touch_irq_port,
      //u16 touch_irq_pin,

      bool touch_normalize
      );

  ~LcdAndTouch();

  MySpi & getSpi() { return spi; }
  Point2D const & getScreenSize() const { return screen_size; }

  void setOrientation( ScreenOrientation new_orientation );

  inline bool hasXyShifts() const { return has_xy_shifts; }
  inline u16  shiftX() const { return shift_x; }
  inline u16  shiftY() const { return shift_y; }

#if 0
  void calibrateByTwoPoints(
      u16 x1, // i16??
      u16 y1,
      u16 x2,
      u16 y2
      );

  void calibrateByThreePoints(
      u16 scale_width, u16 scale_height,
      i32 screen_a_x, i32 screen_a_y, // i16??
      i32 screen_b_x, i32 screen_b_y,
      i32 screen_c_x, i32 screen_c_y,
      i32 touch_a_x,  i32 touch_a_y,
      i32 touch_b_x,  i32 touch_b_y,
      i32 touch_c_x,  i32 touch_c_y
      );

  void setTouchBeginCallback( TouchPressedFunc callback );
  void setTouchEndCallback  ( TouchReleasedFunc callback );
  void setTouchMoveCallback ( TouchMovedFunc callback );

  void touchInterrupt();
#endif

private:
#if 0
  //!!bool isTouchPressed();
  TouchPressed calcTouchCoordinate( u16 * x, u16 * y );
  bool getTouchSample( u16 * x, u16 * y );
#endif

  void reset();

  void init_Ili9341();
  void init_St7735();
  void init_St7789();

  void applyOrientation();
  void calcXyShifts();

  static Point2D  calcScreenSize( LcdType lcd_type, ScreenOrientation orientation );
  static u8       screenRotation( LcdType lcd_type, ScreenOrientation orientation );

#if 0
  static Point2D clipTouchCoordinate(
      Point2D coord,
      Point2D p1,
      Point2D p2
      );

  Point2D projectTouchCoordinate(
      u16 x,
      u16 y
      );

  Point2D projectScalar(
      u16 x,
      u16 y
      );

  Point2D projectThreePoints(
      u16 x,
      u16 y
      );
#endif
};


