#pragma once

#include "stm32g4xx_hal.h"


void initApp( SPI_HandleTypeDef * hspi, UART_HandleTypeDef * huart, HRTIM_HandleTypeDef * hhrtim );
void runApp();
void runLcdTests();

void onTouchInterrupt();

void onHRTimerFault2();

void logString( char const * s );

