#pragma once

#include "Config/the_lib_config.hpp"


#define SSD1306_I2C_ADDRESS   0x3C

#define _WORD_AS_2_BYTES_IN_LITTLE_ENDIAN(val)    val >> 8, val & 0xFF


#define CMD_SOFTWARE_RESET          0x01
#define CMD_PIXEL_FORMAT            0x3A  // COLMOD, COLOR_MODE
#define CMD_EXIT_SLEEP              0x11
#define CMD_NORMAL_DISPLAY_ON       0x13

#define CMD_GAMMA_ADJUSTMENT_1      0xE0  // Positive Gamma Control
#define CMD_GAMMA_ADJUSTMENT_2      0xE1  // Negative Gamma Correction
#define CMD_GAMMA_ADJUSTMENT_3      0xE2  // Digital Gamma Control

#define CMD_COLOR_INVERSION_OFF     0x20
#define CMD_COLOR_INVERSION_ON      0x21

#ifdef USE_NT35510
#define CMD_COLUMN_ADRESS_SET       0x2A00
#define CMD_ROW_ADRESS_SET          0x2B00
#define CMD_MEMORY_WRITE            0x2C00

#define CMD_MEMORY_DISPLAY_CONTROL  0x3600  // Memory Access
#define CMD_TURN_DISPLAY_ON         0x2900
#define CMD_TURN_DISPLAY_OFF        0x2800
#else
#define CMD_COLUMN_ADRESS_SET       0x2A
#define CMD_ROW_ADRESS_SET          0x2B
#define CMD_MEMORY_WRITE            0x2C

#define CMD_MEMORY_DISPLAY_CONTROL  0x36  // Memory Access
#define CMD_TURN_DISPLAY_ON         0x29
#define CMD_TURN_DISPLAY_OFF        0x28
#endif


// Rarely used, but common for some displays
#define CMD_FRAME_RATE_CONTROL_1    0xB1 // In Normal mode
#define CMD_FRAME_RATE_CONTROL_2    0xB2 // In IDLE mode
#define CMD_FRAME_RATE_CONTROL_3    0xB3 // In PARTIAL mode
#define CMD_INVERSION_CONTROL       0xB4

#define CMD_POWER_CONTROL_1         0XC0
#define CMD_POWER_CONTROL_2         0XC1
#define CMD_POWER_CONTROL_3         0XC2
#define CMD_POWER_CONTROL_4         0XC3
#define CMD_POWER_CONTROL_5         0XC4
#define CMD_POWER_CONTROL_6         0XC5 // VCOM (VCOMH/VCOML)


