#include "vl53lx_base.h"
#include "common_distance_consts.h"


#if defined(USE_VL53L0) || defined(USE_VL53L1)

Vl53lx_Base::Vl53lx_Base( I2C_HandleTypeDef * i2c_hal, u8 device_address )
  : i2c ( i2c_hal, device_address )

  , lastMeasurementCm     ( OUT_OF_RANGE )
  , lastMeasurementIsNew  ( false )
  , isInitialized         ( false )
  , isResponding          ( true )
{
}

Vl53lx_Base::~Vl53lx_Base()
{
}

#endif // defined(USE_VL53L0) || defined(USE_VL53L1)
