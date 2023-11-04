#pragma once

#include "Common/types.h"
#include "Config/the_lib_config.hpp"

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
  static void writeReg( volatile u16 reg, volatile u16 data );
};

#endif // USE_FSMC
