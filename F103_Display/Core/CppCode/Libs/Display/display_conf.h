#pragma once

//#define USE_SSD1306
//#define USE_ST7789
#define USE_ST7735

//#define CFG_NO_CS

#define ST7789_RST_GPIO_Port  GPIOA
#define ST7789_RST_Pin        GPIO_PIN_3

#define ST7789_DC_GPIO_Port   GPIOA
#define ST7789_DC_Pin         GPIO_PIN_2

#define ST7789_CS_GPIO_Port   GPIOA
#define ST7789_CS_Pin         GPIO_PIN_4



#define ST7735_SPI_PORT hspi1
//#define USE_SPI_DMA     //if used DMA for SPI bus

//#define ST7735_1_8_DEFAULT_ORIENTATION  // AliExpress/eBay 1.8" display, default orientation
#define ST7735S_1_8_DEFAULT_ORIENTATION   // WaveShare ST7735S-based 1.8" display, default orientation
//#define ST7735_1_44_DEFAULT_ORIENTATION   // 1.44" display, default orientation
//#define ST7735_MINI_DEFAULT_ORIENTATION   // mini 160x80 display (it's unlikely you want the default orientation)

//Port and pin connected signal 'RES' (reset) ST7735 display
#define ST7735_RES_GPIO_Port  GPIOA
#define ST7735_RES_Pin        GPIO_PIN_3

//Port and pin connected signal 'DC' (data or command) ST7735 display
#define ST7735_DC_GPIO_Port   GPIOA
#define ST7735_DC_Pin         GPIO_PIN_2

//Port and pin connected signal 'CS' (chip select) ST7735 display
#define ST7735_CS_GPIO_Port   GPIOA
#define ST7735_CS_Pin         GPIO_PIN_4

//Port and pin connected signal 'BL' (back light) ST7735 display
#define ST7735_BL_GPIO_Port   GPIOA
#define ST7735_BL_Pin         GPIO_PIN_6




// Choose a microcontroller family
//#define STM32F0
#define STM32F1
//#define STM32F4
//#define STM32L0
//#define STM32L1
//#define STM32L4
//#define STM32F3
//#define STM32H7
//#define STM32F7
//#define STM32G0

// Choose a bus
#define SSD1306_USE_I2C
//#define SSD1306_USE_SPI

// I2C Configuration
#define SSD1306_I2C_PORT        hi2c1
#define SSD1306_I2C_ADDR        (0x3C << 1)

// SPI Configuration
//#define SSD1306_SPI_PORT        hspi1
//#define SSD1306_CS_Port         OLED_CS_GPIO_Port
//#define SSD1306_CS_Pin          OLED_CS_Pin
//#define SSD1306_DC_Port         OLED_DC_GPIO_Port
//#define SSD1306_DC_Pin          OLED_DC_Pin
//#define SSD1306_Reset_Port      OLED_Res_GPIO_Port
//#define SSD1306_Reset_Pin       OLED_Res_Pin

// Mirror the screen if needed
// #define SSD1306_MIRROR_VERT
// #define SSD1306_MIRROR_HORIZ

// Set inverse color if needed
// # define SSD1306_INVERSE_COLOR

// Include only needed fonts
#define SSD1306_INCLUDE_FONT_6x8
#define SSD1306_INCLUDE_FONT_7x10
#define SSD1306_INCLUDE_FONT_11x18
#define SSD1306_INCLUDE_FONT_16x26

#define SSD1306_INCLUDE_FONT_16x24

// The width of the screen can be set using this
// define. The default value is 128.
// #define SSD1306_WIDTH           64

// If your screen horizontal axis does not start
// in column 0 you can use this define to
// adjust the horizontal offset
// #define SSD1306_X_OFFSET

// The height can be changed as well if necessary.
// It can be 32, 64 or 128. The default value is 64.
// #define SSD1306_HEIGHT          64

