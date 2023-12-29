#include "mpu6050.h"
#include "mpu6050_consts.h"


#ifdef USE_MPU6050

/*
// ==================================================================================================
// ======== UNDOCUMENTED/DMP REGISTERS/METHODS ========

// ================================================================================================== BANK_SEL register

void Mpu6050::setMemoryBank( u8 bank, bool prefetch_enabled, bool user_bank )
{
  bank &= 0x1F;

  if ( user_bank )
    bank |= 0x20;

  if ( prefetch_enabled )
    bank |= 0x40;

  i2c.writeByte( device_address, MPU6050_RA_BANK_SEL, bank );
}

// ================================================================================================== MEM_START_ADDR register

void Mpu6050::setMemoryStartAddress( u8 address )
{
  i2c.writeByte( device_address, MPU6050_RA_MEM_START_ADDR, address );
}

// ================================================================================================== MEM_R_W register

u8 Mpu6050::readMemoryByte()
{
  return i2c.readByteSimple( device_address, MPU6050_RA_MEM_R_W );
}

void Mpu6050::writeMemoryByte( u8 data )
{
  i2c.writeByte( device_address, MPU6050_RA_MEM_R_W, data );
}

void Mpu6050::readMemoryBlock( u8 *data, u16 data_sz, u8 bank, u8 address )
{
  setMemoryBank( bank, false, false );
  setMemoryStartAddress( address );

  for ( u16 i = 0; i < data_sz; )
  {
    // determine correct chunk size according to bank position and data size
    u8 chunk_sz = MPU6050_DMP_MEMORY_CHUNK_SIZE;

    // make sure we don't go past the data size
    if ( i + chunk_sz > data_sz )
      chunk_sz = data_sz - i;

    // make sure this chunk doesn't go past the bank boundary (256 bytes)
    if ( chunk_sz > 256 - address )
      chunk_sz = 256 - address;

    // read the chunk of data as specified
    i2c.readBytes( device_address, MPU6050_RA_MEM_R_W, chunk_sz, data + i, 0 );

    // increase byte index by [chunk_sz]
    i += chunk_sz;

    // u8 automatically wraps to 0 at 256
    address += chunk_sz;

    // if we aren't done, update bank (if necessary) and address
    if ( i < data_sz )
    {
      if ( address == 0 )
        bank++;

      setMemoryBank( bank, false, false );
      setMemoryStartAddress( address );
    }
  }
}

bool Mpu6050::writeMemoryBlock( u8 const *data, u16 data_sz, u8 bank, u8 address, bool verify, bool use_prog_mem )
{
  setMemoryBank( bank, false, false );
  setMemoryStartAddress( address );

  u8 *verify_buf;
  u8 *prog_buf;

  if ( verify )
    verify_buf = (u8*)malloc( MPU6050_DMP_MEMORY_CHUNK_SIZE );

  if ( use_prog_mem )
    prog_buf = (u8*)malloc( MPU6050_DMP_MEMORY_CHUNK_SIZE );

  for ( u16 i = 0; i < data_sz; )
  {
    // determine correct chunk size according to bank position and data size
    u8 chunk_sz = MPU6050_DMP_MEMORY_CHUNK_SIZE;

    // make sure we don't go past the data size
    if ( i + chunk_sz > data_sz )
      chunk_sz = data_sz - i;

    // make sure this chunk doesn't go past the bank boundary (256 bytes)
    if ( chunk_sz > 256 - address )
      chunk_sz = 256 - address;

    if ( use_prog_mem )
    {
      // write the chunk of data as specified
      for ( u8 j = 0; j < chunk_sz; j++ )
        prog_buf[j] = pgm_read_byte( data + i + j );
    } else
    {
      // write the chunk of data as specified
      prog_buf = (u8*)data + i;
    }

    i2c.writeBytes( device_address, MPU6050_RA_MEM_R_W, prog_buf, chunk_sz );

    // verify data if needed
    if ( verify && verify_buf )
    {
      setMemoryBank( bank, false, false );
      setMemoryStartAddress( address );

      i2c.readBytes( device_address, MPU6050_RA_MEM_R_W, chunk_sz, verify_buf, 0 );

      if ( memcmp( prog_buf, verify_buf, chunk_sz ) != 0 )
      {
#if 0
        Serial.print( "Block write verification error, bank " );
        Serial.print( bank, DEC );
        Serial.print( ", address " );
        Serial.print( address, DEC );
        Serial.print( "!\nExpected:" );

        for ( u8 j = 0; j < chunk_sz; j++ )
        {
          Serial.print( " 0x" );
          if ( prog_buf[j] < 16 )
            Serial.print( "0" );

          Serial.print( prog_buf[j], HEX );
        }

        Serial.print( "\nReceived:" );

        for ( u8 j = 0; j < chunk_sz; j++ )
        {
          Serial.print( " 0x" );
          if ( verify_buf[i + j] < 16 )
            Serial.print( "0" );

          Serial.print( verify_buf[i + j], HEX );
        }

        Serial.print( "\n" );
#endif

        free( verify_buf );

        if ( use_prog_mem )
          free( prog_buf );

        return false; // some error
      }
    }

    // increase byte index by [chunk_sz]
    i += chunk_sz;

    // u8 automatically wraps to 0 at 256
    address += chunk_sz;

    // if we aren't done, update bank (if necessary) and address
    if ( i < data_sz )
    {
      if ( address == 0 )
        bank++;

      setMemoryBank( bank, false, false );
      setMemoryStartAddress( address );
    }
  }

  if ( verify )
    free( verify_buf );

  if ( use_prog_mem )
    free( prog_buf );

  return true;
}

bool Mpu6050::writeProgMemoryBlock( u8 const *data, u16 data_sz, u8 bank, u8 address, bool verify )
{
  return writeMemoryBlock(data, data_sz, bank, address, verify, true );
}

bool Mpu6050::writeDMPConfigurationSet( const u8 *data, u16 data_sz, bool use_prog_mem )
{
  u8 * prog_buf = NULL
  u8 success;
  u8 special;

  if ( use_prog_mem )
    prog_buf = (u8*)malloc( 8 ); // assume 8-byte blocks, realloc later if necessary

  // config set data is a long string of blocks with the following structure:
  // [bank] [offset] [length] [byte[0], byte[1], ..., byte[length]]
  u8 bank, offset, length;

  for ( u16 i = 0; i < data_sz; )
  {
    if ( use_prog_mem )
    {
      bank   = pgm_read_byte( data + i++ );
      offset = pgm_read_byte( data + i++ );
      length = pgm_read_byte( data + i++ );
    } else
    {
      bank   = data[i++];
      offset = data[i++];
      length = data[i++];
    }

    // write data or perform special action
    if ( length > 0 )
    {
      // regular block of data to write
#if 0
      Serial.print( "Writing config block to bank " );
      Serial.print( bank );
      Serial.print( ", offset " );
      Serial.print( offset );
      Serial.print( ", length=" );
      Serial.println( length );
#endif
      if ( use_prog_mem )
      {
        if ( sizeof( prog_buf ) < length )
          prog_buf = (u8*)realloc( prog_buf, length );

        for ( u16 j = 0; j < length; j++ )
          prog_buf[j] = pgm_read_byte( data + i + j );
      } else
        prog_buf = (u8*)data + i;

      success = writeMemoryBlock( prog_buf, length, bank, offset, true, false );
      i += length;
    } else
    {
      // special instruction
      // NOTE: this kind of behavior (what and when to do certain things) is totally undocumented.
      // This code is in here based on observed behavior only, and exactly why (or even whether) it has to be here is anybody's guess for now.
      if ( use_prog_mem )
        special = pgm_read_byte( data + i++ );
      else
        special = data[i++];

#if 0
      Serial.print( "Special command code " );
      Serial.print( special, HEX );
      Serial.println( " found..." );
#endif

      if ( special == 0x01 )
      {
        // enable DMP-related interrupts

        //setIntZeroMotionEnabled(true );
        //setIntFIFOBufferOverflowEnabled(true );
        //setIntDMPEnabled(true );
        i2c.writeByte( device_address, MPU6050_RA_INT_ENABLE, 0x32 );  // single operation

        success = true;
      } else
      {
        // unknown special command
        success = false;
      }
    }

    if ( !success )
    {
      if ( use_prog_mem )
        free( prog_buf );

      return false; // some error
    }
  }

  if ( use_prog_mem )
    free( prog_buf );

  return true;
}

bool Mpu6050::writeProgDMPConfigurationSet( const u8 *data, u16 data_sz )
{
  return writeDMPConfigurationSet(data, data_sz, true );
}
*/

#endif // USE_MPU6050
