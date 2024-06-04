#include "my_deserializer.h"
#include "Dbg/dbg.h"
#include "Common/my_string.h"
//#include <string.h>


#define CheckValid(condition) \
  if ( !(condition) ) \
  { \
    logErr( "%s:%d  (%s)   %s  (cur_pos %u  buf_sz %u)", __FILE__, __LINE__, __func__, #condition, cur_pos, buf_sz ); \
    is_valid = false; \
    return; \
  }

#define CheckValidRet(condition) \
  if ( !(condition) ) \
  { \
    logErr( "%s:%d  (%s)   %s  (cur_pos %u  buf_sz %u)", __FILE__, __LINE__, __func__, #condition, cur_pos, buf_sz ); \
    is_valid = false; \
    return 0; \
  }


MyDeserializer::MyDeserializer( u8 const * const buf, u16 buf_sz )
  : buf0    ( buf )
  , buf     ( buf )
  , buf_sz  ( buf_sz )
  , cur_pos ( 0u )

  , is_valid ( true )
{
}

MyDeserializer::~MyDeserializer()
{
}

bool MyDeserializer::checkStrCommand( const char * command )
{
  //logg( "MyDeserializer::checkCommand( %s )", command );

  buf     = buf0;
  cur_pos = 0u;

  u16 command_len = my_strlen( command ) + 1; // with trailing zero
  if ( command_len > available() )
    return false;

  i8 res = my_strncmp( (char const *)buf, command, command_len );
  if ( res )
  {
    //logg( "   NOT found" );
    return false;
  }

  cur_pos += command_len;
  buf     += command_len;

  logg( "checkCommand( %s )  FOUND:  command_len %u   cur_pos %u", command_len, cur_pos );
  return true;
}

i8 MyDeserializer::deserializeI8()
{
  CheckValidRet( cur_pos + 1 <= buf_sz );

  i8 data = *((i8*)buf++);
  cur_pos++;
  return data;
}

u8 MyDeserializer::deserializeU8()
{
  CheckValidRet( cur_pos + 1 <= buf_sz );

  u8 data = *buf++;
  cur_pos++;
  return data;
}

bool MyDeserializer::deserializeBool()
{
  CheckValidRet( cur_pos + 1 <= buf_sz );

  u8 data = *buf++;
  cur_pos++;
  return data == 0xaa;
}

i16 MyDeserializer::deserializeI16()
{
  CheckValidRet( cur_pos + 2 <= buf_sz );

  i16 data = *((i16*)buf);

  buf     += 2;
  cur_pos += 2;

  return data;
}

u16 MyDeserializer::deserializeU16()
{
  CheckValidRet( cur_pos + 2 <= buf_sz );

  u16 data = *((u16*)buf);

  buf     += 2;
  cur_pos += 2;

  return data;
}

i32 MyDeserializer::deserializeI32()
{
  CheckValidRet( cur_pos + 4 <= buf_sz );

  i32 data = *((i32*)buf);

  buf     += 4;
  cur_pos += 4;

  return data;
}

u32 MyDeserializer::deserializeU32()
{
  CheckValidRet( cur_pos + 4 <= buf_sz );

  u32 data = *((u32*)buf);

  buf     += 4;
  cur_pos += 4;

  return data;
}

i64 MyDeserializer::deserializeI64()
{
  CheckValidRet( cur_pos + 8 <= buf_sz );

  u64 d1 = *((u32*)buf);
  buf += 4;
  i64 d2 = *((i32*)buf);

  i64 data = d1 + (d2 << 32);

  logg( "deserialized: %lld", data );

  buf     += 4;//8
  cur_pos += 8;

  return data;
}

u64 MyDeserializer::deserializeU64()
{
  CheckValidRet( cur_pos + 8 <= buf_sz );

  u64 d1 = *((u32*)buf);
  buf += 4;
  u64 d2 = *((u32*)buf);

  u64 data = d1 + (d2 << 32);

  buf     += 4;//8
  cur_pos += 8;

  return data;
}

float MyDeserializer::deserializeFloat()
{
  logg( "MyDeserializer::deserializeFloat()   cur_pos %u   buf_sz %u   sizeof(float) %u", cur_pos, buf_sz, sizeof( float ) );

  CheckValidRet( cur_pos + sizeof( float ) <= buf_sz );

  float data = *((float*)buf);

  logg( "    data %f", data );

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

  CheckValid( cur_pos + 2 <= buf_sz );
  u8 sz = deserializeU8();
  logg( "MyDeserializer::deserializeVectorU8()  sz %u", sz );

  CheckValid( cur_pos + sz <= buf_sz );

  while ( sz-- )
  {
    u8 byte = deserializeU8();
    data.push_back( byte );
  }
}

