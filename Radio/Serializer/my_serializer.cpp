#include "my_serializer.h"
#include "Dbg/dbg.h"
#include <string.h> // TODO: use my str methods


MySerializer::MySerializer( u8 * const buf, u16 buf_sz )
  : buf     ( buf )
  , buf_sz  ( buf_sz )
  , cur_len ( 0u )
{
}

MySerializer::~MySerializer()
{
}

void MySerializer::finishWithZero()
{
  *buf = 0;
}

void MySerializer::serializeI8( i8 data )
{
  MyAssert( cur_len + 1 <= buf_sz );

  *((i8*)buf++) = data;
  cur_len++;
}

void MySerializer::serializeU8( u8 data )
{
  MyAssert( cur_len + 1 <= buf_sz );

  *buf++ = data;
  cur_len++;
}

void MySerializer::serializeBool( bool data )
{
  MyAssert( cur_len + 1 <= buf_sz );

  *buf++ = data ? 0xaa : 0;
  cur_len++;
}

void MySerializer::serializeI16( i16 data )
{
  MyAssert( cur_len + 2 <= buf_sz );

  *((i16*)buf) = data;

  buf     += 2;
  cur_len += 2;
}

void MySerializer::serializeU16( u16 data )
{
  MyAssert( cur_len + 2 <= buf_sz );

  *((u16*)buf) = data;

  buf     += 2;
  cur_len += 2;
}

void MySerializer::serializeFloat( float data )
{
  MyAssert( cur_len + sizeof( float ) <= buf_sz );

  *((float*)buf) = data;

  buf     += sizeof( float );
  cur_len += sizeof( float );
}

void MySerializer::serializeString( u8 const * str )
{
  u16 len = strlen( (const char*)str ) + 1; // with trailing zero!
  MyAssert( cur_len + len <= buf_sz );

  memcpy( buf, str, len );

  buf     += len;
  cur_len += len;
}

void MySerializer::serializeVectorU8( vector<u8> const & data )
{
  if ( data.size() > 0xff )
  {
    logg( "MySerializer::serializeVectorU8( data.size %u )  TOO BIG data.size()", data.size() );
    return;
  }

  u8 sz = (u8)data.size();
  MyAssert( cur_len + 2 + sz <= buf_sz );

  serializeU8( sz );

  // TODO: memcpy

  for ( vector<u8>::const_iterator it = data.begin(); it != data.end(); ++it )
  {
    serializeU8( *it );
  }
}

