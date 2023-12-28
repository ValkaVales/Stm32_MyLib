#include "mpu6050.h"
#include "mpu6050_consts.h"

/*
// ==================================================================================================
// ======== UNDOCUMENTED/DMP REGISTERS/METHODS ========

// ================================================================================================== BANK_SEL register

void Mpu6050::setMemoryBank( u8 bank, bool prefetchEnabled, bool userBank )
{
  bank &= 0x1F;
  if (userBank) bank |= 0x20;
  if (prefetchEnabled) bank |= 0x40;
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
  return i2c.readByteSimple(device_address, MPU6050_RA_MEM_R_W );
}

void Mpu6050::writeMemoryByte( u8 data )
{
  i2c.writeByte( device_address, MPU6050_RA_MEM_R_W, data );
}

void Mpu6050::readMemoryBlock( u8 *data, u16 dataSize, u8 bank, u8 address )
{
  setMemoryBank( bank, false, false );
  setMemoryStartAddress( address );

  u8 chunkSize;

  for ( u16 i = 0; i < dataSize; )
  {
    // determine correct chunk size according to bank position and data size
    chunkSize = MPU6050_DMP_MEMORY_CHUNK_SIZE;

    // make sure we don't go past the data size
    if ( i + chunkSize > dataSize )
      chunkSize = dataSize - i;

    // make sure this chunk doesn't go past the bank boundary (256 bytes)
    if ( chunkSize > 256 - address )
      chunkSize = 256 - address;

    // read the chunk of data as specified
    i2c.readBytes( device_address, MPU6050_RA_MEM_R_W, chunkSize, data + i, 0 );

    // increase byte index by [chunkSize]
    i += chunkSize;

    // u8 automatically wraps to 0 at 256
    address += chunkSize;

    // if we aren't done, update bank (if necessary) and address
    if (i < dataSize )
    {
      if ( address == 0 )
        bank++;

      setMemoryBank( bank, false, false );
      setMemoryStartAddress( address );
    }
  }
}

bool Mpu6050::writeMemoryBlock( const u8 *data, u16 dataSize, u8 bank, u8 address, bool verify, bool useProgMem )
{
  setMemoryBank( bank, false, false );
  setMemoryStartAddress( address );

  u8 chunkSize;
  u8 *verifyBuffer;
  u8 *progBuffer;

  if ( verify )
    verifyBuffer = (u8*)malloc( MPU6050_DMP_MEMORY_CHUNK_SIZE );

  if ( useProgMem )
    progBuffer = (u8*)malloc( MPU6050_DMP_MEMORY_CHUNK_SIZE );

  for ( u16 i = 0; i < dataSize; )
  {
    // determine correct chunk size according to bank position and data size
    chunkSize = MPU6050_DMP_MEMORY_CHUNK_SIZE;

    // make sure we don't go past the data size
    if ( i + chunkSize > dataSize )
      chunkSize = dataSize - i;

    // make sure this chunk doesn't go past the bank boundary (256 bytes)
    if ( chunkSize > 256 - address )
      chunkSize = 256 - address;

    if ( useProgMem )
    {
      // write the chunk of data as specified
      for ( u8 j = 0; j < chunkSize; j++ )
        progBuffer[j] = pgm_read_byte(data + i + j );
    } else
    {
      // write the chunk of data as specified
      progBuffer = (u8*)data + i;
    }

    i2c.writeBytes( device_address, MPU6050_RA_MEM_R_W, progBuffer, chunkSize );

    // verify data if needed
    if ( verify && verifyBuffer )
    {
      setMemoryBank( bank, false, false );
      setMemoryStartAddress( address );

      i2c.readBytes( device_address, MPU6050_RA_MEM_R_W, chunkSize, verifyBuffer, 0 );

      if ( memcmp( progBuffer, verifyBuffer, chunkSize ) != 0 )
      {
#if 0
        Serial.print( "Block write verification error, bank " );
        Serial.print( bank, DEC );
        Serial.print( ", address " );
        Serial.print( address, DEC );
        Serial.print( "!\nExpected:" );

        for ( u8 j = 0; j < chunkSize; j++ )
        {
          Serial.print( " 0x" );
          if ( progBuffer[j] < 16 )
            Serial.print( "0" );

          Serial.print( progBuffer[j], HEX );
        }

        Serial.print( "\nReceived:" );

        for ( u8 j = 0; j < chunkSize; j++ )
        {
          Serial.print( " 0x" );
          if ( verifyBuffer[i + j] < 16 )
            Serial.print( "0" );

          Serial.print( verifyBuffer[i + j], HEX );
        }

        Serial.print( "\n" );
#endif

        free( verifyBuffer );

        if ( useProgMem )
          free( progBuffer );

        return false; // some error
      }
    }

    // increase byte index by [chunkSize]
    i += chunkSize;

    // u8 automatically wraps to 0 at 256
    address += chunkSize;

    // if we aren't done, update bank (if necessary) and address
    if ( i < dataSize )
    {
      if ( address == 0 )
        bank++;

      setMemoryBank( bank, false, false );
      setMemoryStartAddress( address );
    }
  }

  if ( verify )
    free( verifyBuffer );

  if ( useProgMem )
    free( progBuffer );

  return true;
}

bool Mpu6050::writeProgMemoryBlock( const u8 *data, u16 dataSize, u8 bank, u8 address, bool verify )
{
  return writeMemoryBlock(data, dataSize, bank, address, verify, true );
}

bool Mpu6050::writeDMPConfigurationSet( const u8 *data, u16 dataSize, bool useProgMem )
{
  u8 * progBuffer = NULL
  u8 success;
  u8 special;

  if ( useProgMem )
    progBuffer = (u8*)malloc( 8 ); // assume 8-byte blocks, realloc later if necessary

  // config set data is a long string of blocks with the following structure:
  // [bank] [offset] [length] [byte[0], byte[1], ..., byte[length]]
  u8 bank, offset, length;

  for ( u16 i = 0; i < dataSize; )
  {
    if ( useProgMem )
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
      if ( useProgMem )
      {
        if ( sizeof( progBuffer ) < length )
          progBuffer = (u8*)realloc( progBuffer, length );

        for ( u16 j = 0; j < length; j++ )
          progBuffer[j] = pgm_read_byte( data + i + j );
      } else
        progBuffer = (u8*)data + i;

      success = writeMemoryBlock( progBuffer, length, bank, offset, true, false );
      i += length;
    } else
    {
      // special instruction
      // NOTE: this kind of behavior (what and when to do certain things) is totally undocumented.
      // This code is in here based on observed behavior only, and exactly why (or even whether) it has to be here is anybody's guess for now.
      if ( useProgMem )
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
      if ( useProgMem )
        free( progBuffer );

      return false; // some error
    }
  }

  if ( useProgMem )
    free( progBuffer );

  return true;
}

bool Mpu6050::writeProgDMPConfigurationSet( const u8 *data, u16 dataSize )
{
  return writeDMPConfigurationSet(data, dataSize, true );
}
*/
