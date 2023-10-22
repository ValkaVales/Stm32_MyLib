//!!#pragma once // Should be added for both C and C++


// -------------------------------------------------------------------- Display
//#define USE_TOUCH

//#define USE_SCREEN_BUFFERING
#define USE_GRAPHICS_TESTS
//#define TEST_RANDOM_IN_GRAPHICS_TESTS

//#define USE_DIGITS_SUB_BUFFERING // TODO: remove it

// SPI displays
//#define USE_ILI9341
#define USE_ILI9488
//#define USE_ST7735
//#define USE_ST7789

// I2C displays
//#define USE_SSD_1306

// SPI parameters
//#define USE_SPI_16BIT

// Fonts
#define USE_FONT_6X8
#define USE_FONT_7x10
#define USE_FONT_11x18
#define USE_FONT_16x24
#define USE_FONT_16x26

//#define MIN_FONT_FOR_DIRECT_W   11 // TODO: delete it
//#define MIN_FONT_FOR_DIRECT_H   18

// ------------------------ Auto defines

#ifdef USE_SSD_1306
#define USE_I2C
#define USE_FAST_INVERSED_FONT_6X8
#else
#define USE_SPI
#endif

#ifdef USE_ILI9488
#define USE_18BIT_COLOR
#endif

