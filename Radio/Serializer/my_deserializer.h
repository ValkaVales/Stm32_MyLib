#pragma once

#include "Common/types.h"
#include <vector>

using namespace std;


class MyDeserializer
{
private:
  u8 const * buf0;
  u8 const * buf;
  u16 buf_sz;
  u16 cur_pos;

  bool is_valid;

public:
  MyDeserializer( u8 const * const buf, u16 buf_sz );
  ~MyDeserializer();

  inline bool isValid() const { return is_valid; }

  inline u16 size     () const { return buf_sz; }
  inline u16 available() const { return buf_sz - cur_pos; }

  bool checkStrCommand( const char * command );

  i8     deserializeI8   ();
  u8     deserializeU8   ();
  bool   deserializeBool ();
  i16    deserializeI16  ();
  u16    deserializeU16  ();
  i32    deserializeI32  ();
  u32    deserializeU32  ();
  i64    deserializeI64  ();
  u64    deserializeU64  ();
  float  deserializeFloat();

  u16    deserializeString( u8 * str );

  void   deserializeVectorU8( vector<u8> & data );
};
