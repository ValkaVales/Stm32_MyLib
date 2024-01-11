#include "my_deserializer.h"
#include "Dbg/dbg.h"


MyDeserializer::MyDeserializer( u8 const * const buf, u16 buf_sz )
  : buf     ( buf )
  , buf_sz  ( buf_sz )
  , cur_pos ( 0u )
{
}

MyDeserializer::~MyDeserializer()
{
}


u8 MyDeserializer::deserializeU8()
{
  MyAssertRet( cur_pos + 1 <= buf_sz );

  u8 data = *buf++;
  cur_pos++;
  return data;
}

bool MyDeserializer::deserializeBool()
{
  MyAssertRet( cur_pos + 1 <= buf_sz );

  u8 data = *buf++;
  cur_pos++;
  return data == 0xaa;
}

u16 MyDeserializer::deserializeU16()
{
  MyAssertRet( cur_pos + 2 <= buf_sz );

  u16 data = *((u16*)buf);

  buf     += 2;
  cur_pos += 2;

  return data;
}

float MyDeserializer::deserializeFloat()
{
  MyAssertRet( cur_pos + sizeof( float ) <= buf_sz );

  u16 data = *((float*)buf);

  buf     += sizeof( float );
  cur_pos += sizeof( float );

  return data;
}

u16 MyDeserializer::deserializeString( u8 * str )
{
  u16 len = 0;

  while ( cur_pos < buf_sz )
  {
    u8 ch = *buf++;
    ++cur_pos;
    ++len;

    *str++ = ch;

    if ( !ch )
      break;
  }

  return len;
}

void MyDeserializer::deserializeVectorU8( vector<u8> & data )
{
  data.clear();

  MyAssert( cur_pos + 2 <= buf_sz );
  u16 sz = deserializeU16();

  MyAssert( cur_pos + sz <= buf_sz );

  while ( sz-- )
  {
    u8 byte = deserializeU8();
    data.push_back( byte );
  }
}

