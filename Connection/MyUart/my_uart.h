#pragma once

#include "main.h"
#include "Config/the_lib_config.hpp"
#include <zygo/core/types.h>

using namespace zygo;


class MyUart
{
private:
  UART_HandleTypeDef * uart_hal;

public:
  MyUart( UART_HandleTypeDef * uart_hal );
  ~MyUart();

  u8    readByteSimple();
  bool  readByte ( u8 & data );
  bool  readBytes( u8 * data, u8 len );

  bool  writeByte ( u8 data );
  bool  writeBytes( u8 const * data, u8 len );
};

