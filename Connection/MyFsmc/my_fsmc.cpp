#include "my_fsmc.h"

#ifdef USE_FSMC

/*
MyFsmc::MyFsmc()
{
}

MyFsmc::~MyFsmc()
{
}
*/

u16 MyFsmc::readData()
{
  volatile u16 data = *(u16*)(LCD_DATA_ADDR);
  return data;
}


#endif // USE_FSMC
