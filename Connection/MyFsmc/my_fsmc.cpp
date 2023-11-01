#include "my_fsmc.h"


MyFsmc::MyFsmc()
{

}

MyFsmc::~MyFsmc()
{
}

u16 readData()
{
  volatile u16 data = *(u16*)(LCD_DATA_ADDR);
  return data;
}

void writeReg( volatile u16 reg, volatile u16 data )
{
  writeCommand( reg );
  writeData   ( data );
}
