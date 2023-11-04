#pragma once

#include "../Types/structs.h"
#include "Connection/MySpi/my_spi.h"
#include "Connection/MyI2c/my_i2c.h"

#ifdef USE_16BIT_PARALLEL_DISPLAY
#include "Connection/MyFsmc/my_fsmc.h"
#endif


class LcdAndTouch
{
public:
  enum LcdType
  {
    // SPI displays
    LCD_ILI9341_320x240,
    LCD_ILI9488_480x320, // The same as LCD_ILI9486_480x320
    LCD_ST7735_160x128,
    LCD_ST7789_240x240,
    LCD_ST7789_240x320,

    // I2C displays
    LCD_Ssd1306_128x64,

    // 16-bit parallel displays
    LCD_ILI9341_320x240_16BIT_PARALLEL,
    LCD_NT35310_480X320, // we have no such display
    LCD_NT35510_800X480
  };

private:
#ifdef USE_DISPLAY_SPI
  MySpi spi;
#endif

#ifdef USE_DISPLAY_I2C
  MyI2c i2c;
#endif

  LcdType lcd_type;

  ScreenOrientation orientation;
  Point2D screen_size;

#ifdef USE_TOUCH
  Point2D               touch_coordinate;
  TouchCalibrationType  touch_calibration;
  ScalarCalibrator      touch_scalar;
  ThreePointCalibrator  touch_3point;

  TouchPressedFunc  touch_pressed_begin;
  TouchReleasedFunc touch_pressed_end;
  TouchMovedFunc    touch_move;

  GPIO_TypeDef *touch_irq_port;
  u16           touch_irq_pin;

  bool touch_normalize;
  bool touch_pressed;

  u32 touch_pressed_start_time;
  u32 touch_released_start_time;
#endif

  bool has_xy_shifts;
  u16 shift_x;
  u16 shift_y;

public:
#ifdef USE_DISPLAY_SPI
  LcdAndTouch(
      SPI_HandleTypeDef * spi_hal,
      SpiPorts & spi_ports,

      LcdType lcd_type,
      ScreenOrientation orientation

#ifdef USE_TOUCH
      , GPIO_TypeDef * touch_irq_port
      , u16 touch_irq_pin

      , bool touch_normalize
#endif
      );

  MySpi & getSpi() { return spi; }
#endif // USE_DISPLAY_SPI

#ifdef USE_DISPLAY_I2C
  LcdAndTouch(
      I2C_HandleTypeDef * i2c_hal,
      LcdType lcd_type,
      ScreenOrientation orientation
      );

  MyI2c & getI2c() { return i2c; }
#endif

#ifdef USE_16BIT_PARALLEL_DISPLAY
  LcdAndTouch(
      LcdType lcd_type,
      ScreenOrientation orientation
      );
#endif

  ~LcdAndTouch();

  Point2D const & getScreenSize() const { return screen_size; }

  void setOrientation( ScreenOrientation new_orientation );

  inline bool hasXyShifts() const { return has_xy_shifts; }
  inline u16  shiftX() const { return shift_x; }
  inline u16  shiftY() const { return shift_y; }

#ifdef USE_16BIT_PARALLEL_DISPLAY
  void setCursor( u16 x, u16 y );
  void setWindow( u16 x0, u16 y0, u16 x1, u16 y1 );
  void writeRamStart();
  void writeRam   ( u16 color );
  void fillDisplay( u16 color );
#endif // USE_16BIT_PARALLEL_DISPLAY

#ifdef USE_TOUCH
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

  // ============================================================================== Private methods
private:
#ifdef USE_TOUCH
  bool isTouchPressed();
  TouchPressed calcTouchCoordinate( u16 * x, u16 * y );
  bool getTouchSample( u16 * x, u16 * y );
#endif

#ifdef USE_DISPLAY_SPI
  void resetSpi();
#endif

  // -------------------------------------- Init methods
#ifdef USE_ILI9341
  void init_Ili9341();
#endif
#ifdef USE_ILI9488
  void init_Ili9488();
#endif
#ifdef USE_ST7735
  void init_St7735();
#endif
#ifdef USE_ST7789
  void init_St7789();
#endif
#ifdef USE_SSD_1306
  void init_Ssd1306( int height, bool mirror_vert = false, bool mirror_horiz = false, bool inverse_colors = false );
#endif
#ifdef USE_NT35310
  void init_Nt35310();
#endif
#ifdef USE_NT35510
  void init_Nt35510();
#endif

  // --------------------------------------
  void applyOrientation();
  void calcXyShifts();

#ifdef USE_DISPLAY_SPI
  void commandWithData( u8 command, u8 data );
#endif

  static Point2D  calcScreenSize( LcdType lcd_type, ScreenOrientation orientation );
  static u8       screenRotation( LcdType lcd_type, ScreenOrientation orientation );

  ScanDirection scanDirectionFromCurOrientation();

#ifdef USE_16BIT_PARALLEL_DISPLAY
  void readAndCheckDisplayID();
  void setScanDirection( ScanDirection scan_dir );
  void setDefaultDisplayOrientation();
  void turnBackLight( bool on );
#endif // USE_16BIT_PARALLEL_DISPLAY

#ifdef USE_TOUCH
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


