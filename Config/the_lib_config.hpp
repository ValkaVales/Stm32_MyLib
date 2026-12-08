//!!#pragma once // Should be added for both C and C++

#include "proj_config.h"


// ======================================================================================================================================================= USER DEFINES
//#define USE_UART_LOGS

// -------------------------------------------------------------------- Display
//#define USE_TOUCH

//#define USE_SCREEN_BUFFERING // Screen buffering is always used for I2C display
//#define MAX_BUFFERED_HEIGHT 190  // Limited only by memory (120 kb from 128 kb for G474). Should be 35 for stm32f103c8b6

//#define USE_GRAPHICS_TESTS
//#define TEST_RANDOM_IN_GRAPHICS_TESTS

//#define USE_DIGITS_SUB_BUFFERING
// 20 digits (of one font) are buffered (10 digits in two colors).
// It's slightly faster, but more memory is used (for sub-buffering these digits), and MAX_BUFFERED_HEIGHT should be 165 only, not 190 (for G474_Big_BP).
// For Direct drawing:   +20-30% for these digits.
// For Buffered drawing: +10% for these digits.


// ---------------------------------------------- SPI displays
//#define USE_ILI9341
//#define USE_ILI9488 // Identical to USE_ILI9486
//#define USE_ST7735
//#define USE_ST7789
//#define USE_ST7789_V2 // Better version of st7789

// ---------------------------------------------- I2C displays
//#define USE_SSD_1306

// ---------------------------------------------- 16-bit parallel displays
//#define USE_ILI9341_16BIT_PARALLEL
//#define USE_NT35310
//#define USE_NT35510

// ---------------------------------------------- Sensors
//#define USE_MPU6050
//#define USE_ADXL345
//#define USE_ITG3205
//!!#define USE_HMC5883 // !!!!
//#define USE_BMP180
//#define USE_BMP280
//#define USE_INA226
//#define USE_VL53L0
//#define USE_VL53L1

// ---------------------------------------------- Radio
//#define USE_LORA2

// ---------------------------------------------- SPI parameters
//#define USE_SPI_16BIT // instead of 8bit (it NOT fully implemented & tested)

// ---------------------------------------------- Fonts
//#define USE_FONT_5X7_ONE_BYTE_PER_PIXEL
//#define USE_FONT_5X7_ONE_BYTE_PER_PIXEL_VERSION2
//#define USE_FONT_6X8
//#define USE_FONT_7x10
//#define USE_FONT_11x18
//#define USE_FONT_16x24
//#define USE_FONT_16x26

// ---------------------------------------------- Physical UI
//#define USE_PHYS_JOYSTICK
//#define USE_PHYS_ROTATY_ENCODER

// ---------------------------------------------- Connection forcing
//#define FORSE_I2C
//#define FORSE_SPI


// ======================================================================================================================================================= AUTO DEFINES
// ---------------------------------------------- Display Auto defines

#ifdef USE_SSD_1306
#define USE_DISPLAY_I2C
#define USE_FAST_I2C_FONT_6X8
//#define USE_DISPLAY_I2C_DMA // it's faster, if really needed. Btw, this can be even faster, if DMA is in circular mode (not normal mode) (TODO).
#elif defined(USE_ILI9341) || defined(USE_ILI9488) || defined(USE_ST7735) || defined(USE_ST7789) || defined(USE_ST7789_V2)
#define USE_DISPLAY_SPI
#endif

#if defined(USE_ILI9341_16BIT_PARALLEL) || defined(USE_NT35310) || defined(USE_NT35510)
#define USE_16BIT_PARALLEL_DISPLAY

#define LCD_BASE_ADDR       0x6c000000
#define LCD_COMMAND_ADDR    (LCD_BASE_ADDR + 0x40)
#define LCD_DATA_ADDR       (LCD_BASE_ADDR + 0x80)

#define LCD_FSMC_BACKLIGHT_GPIO_Port        GPIOB
#define LCD_FSMC_BACKLIGHT_Pin              GPIO_PIN_15
#endif

// ---------------------------------------------- Connections using
#if defined(USE_DISPLAY_I2C) || defined(USE_MPU6050) || defined(USE_ADXL345) || defined(USE_INA226) || defined(USE_ITG3205) || defined(USE_VL53L0) || defined(USE_VL53L1) || defined(USE_HMC5883) || defined(USE_BMP180) || defined(USE_BMP280) || defined(FORSE_I2C)
#define USE_I2C
#endif

#if defined(USE_DISPLAY_SPI) || defined(USE_LORA2) || defined(FORSE_SPI)
#define USE_SPI
#endif

#ifdef USE_16BIT_PARALLEL_DISPLAY
#define USE_FSMC
#endif

// ---------------------------------------------- Specific auto-defines
#ifdef USE_ILI9488
#define USE_18BIT_COLOR
#endif


