#pragma once

#include "Common/types.h"
#include <vector>

using namespace std;


class MyDeserializer
{
private:
  u8 const * buf;
  u16 buf_sz;
  u16 cur_pos;

public:
  MyDeserializer( u8 const * const buf, u16 buf_sz );
  ~MyDeserializer();

  u8     deserializeU8   ();
  bool   deserializeBool ();
  u16    deserializeU16  ();
  float  deserializeFloat();

  u16    deserializeString( u8 * str );

  void   deserializeVectorU8( vector<u8> & data );
};
