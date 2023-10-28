//!!#pragma once // Should be added for both C and C++


// -------------------------------------------------------------------- Display
//#define USE_TOUCH

#define USE_SCREEN_BUFFERING
#define MAX_BUFFERED_HEIGHT 190  // 35 for stm32f103c8b6

#define USE_GRAPHICS_TESTS
//#define TEST_RANDOM_IN_GRAPHICS_TESTS

//#define USE_I2C_DMA

//#define USE_DIGITS_SUB_BUFFERING // TODO: remove it

// Direct-access displays
//#define USE_NT35510

// SPI displays
//#define USE_ILI9341
//#define USE_ILI9488 // Identical to USE_ILI9486
//#define USE_ST7735
//#define USE_ST7789

// I2C displays
//#define USE_SSD_1306

// SPI parameters
//#define USE_SPI_16BIT // instead of 8bit

// Fonts
#define USE_FONT_6X8
#define USE_FONT_7x10
#define USE_FONT_11x18
#define USE_FONT_16x24
#define USE_FONT_16x26

// ------------------------ Auto defines

#ifdef USE_SSD_1306
#define USE_I2C
#define USE_FAST_INVERSED_FONT_6X8
#elif defined(USE_ILI9341) || defined(USE_ILI9488) || defined(USE_ST7735) || defined(USE_ST7789)
#define USE_SPI
#endif

#ifdef USE_ILI9488
#define USE_18BIT_COLOR
#endif

