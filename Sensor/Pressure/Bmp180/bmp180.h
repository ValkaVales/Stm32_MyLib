#pragma once


class Bmp180
{
private:
public:
  Bmp180();
  ~Bmp180();

  bool detect();
  void init();

  bool read();
};
