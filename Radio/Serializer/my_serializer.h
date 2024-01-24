#pragma once

#include "Common/types.h"
#include <vector>

using namespace std;


class MySerializer
{
private:
  u8 * buf;
  u16 buf_sz;
  u16 cur_len;

public:
  MySerializer( u8 * buf, u16 buf_sz );
  ~MySerializer();

  u16 size() const { return cur_len; }

  void finishWithZero(); // Only for DEBUG logs

  void serializeI8   ( i8     data );
  void serializeU8   ( u8     data );
  void serializeBool ( bool   data );
  void serializeI16  ( i16    data );
  void serializeU16  ( u16    data );
  void serializeFloat( float  data );

  void serializeString( u8 const * str );

  void serializeVectorU8( vector<u8> const & data );
};
