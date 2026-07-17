#pragma once

#include <zygo/core/types.h>
#include "Config/the_lib_config.hpp"

using namespace zygo;


#ifdef USE_FSMC

class MyFsmc
{
private:
public:
  //MyFsmc();
  //~MyFsmc();

  static inline void writeCommand( volatile u16 cmd )
  {
    *(u16*)(LCD_COMMAND_ADDR) = cmd;
  }

  static inline void writeData( volatile u16 data )
  {
    *(u16*)(LCD_DATA_ADDR) = data;
  }

  static u16 readData();
};

#endif // USE_FSMC
