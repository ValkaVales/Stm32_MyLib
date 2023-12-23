#include "vl53lx_base.h"
#include "common_distance_consts.h"


#if defined(USE_VL53L0) || defined(USE_VL53L1)

Vl53lx_Base::Vl53lx_Base( I2C_HandleTypeDef * i2c_hal, u8 device_address )
  : i2c ( i2c_hal )
  , device_address ( device_address )

  , lastMeasurementCm     ( OUT_OF_RANGE )
  , lastMeasurementIsNew  ( false )
  , isInitialized         ( false )
  , isResponding          ( true )
{
}

Vl53lx_Base::~Vl53lx_Base()
{
}

// ---------------------------------------------------------------------------------------------- Read methods
u8 Vl53lx_Base::readByte( u8 mem_address )
{
  u8 data;
  isResponding = i2c.readByte( device_address, mem_address, data );
  return data;
}

u16 Vl53lx_Base::readWord( u8 mem_address )
{
  u16 data;
  isResponding = i2c.readWord( device_address, mem_address, data );
  return data;
}

void Vl53lx_Base::readBytes( u8 mem_address, u8  * data, u8 len )
{
  isResponding = i2c.readBytes( device_address, mem_address, data, len );
}

// ---------------------------------------------------------------------------------------------- Write methods
void Vl53lx_Base::writeByte( u8 mem_address, u8 data )
{
  isResponding = i2c.writeByte( device_address, mem_address, data );
}

void Vl53lx_Base::writeWord( u8 mem_address, u16 data )
{
  isResponding = i2c.writeWord( device_address, mem_address, data );
}

void Vl53lx_Base::writeU32( u8 mem_address, u32 data )
{
  isResponding = i2c.writeU32( device_address, mem_address, data );
}

void Vl53lx_Base::writeBytes( u8 mem_address, u8 * data, u8 len )
{
  isResponding = i2c.writeBytes( device_address, mem_address, data, len );
}

#endif // defined(USE_VL53L0) || defined(USE_VL53L1)
