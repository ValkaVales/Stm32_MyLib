#pragma once


class MyFsmc
{
private:
public:
  MyFsmc();
  ~MyFsmc();

  inline void writeCommand( volatile u16 cmd )
  {
    *(u16*)(LCD_COMMAND_ADDR) = cmd;
  }

  inline void writeData( volatile u16 data )
  {
    *(u16*)(LCD_DATA_ADDR) = data;
  }

  u16 readData();
  void writeReg( volatile u16 reg, volatile u16 data );
};
