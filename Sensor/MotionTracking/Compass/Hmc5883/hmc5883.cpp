#include "hmc5883.h"
#include "hmc5883_consts.h"
#include "Dbg/dbg.h"

#ifdef USE_HMC5883

Hmc5883::Hmc5883( I2C_HandleTypeDef * i2c_hal )
  : i2c ( i2c_hal )
  , device_address ( HMC5883_MAG_I2C_ADDRESS << 1 )
{
}

Hmc5883::~Hmc5883()
{
}

bool Hmc5883::detect()
{
  const u8 TRY_COUNT = 8;
  //const u8 DEV_ADDR_CHANGE_TRY_IDX = 5;

  for ( u8 i = 0; i < TRY_COUNT; i++ )
  {
    HAL_Delay( 10 );

    u8 sig = i2c.readByteSimple( device_address, 0x0A );
    logg( "Hmc5883::detect()   sig %u", sig );

    if ( sig == 'H' )
      return true;

    //if ( i == DEV_ADDR_CHANGE_TRY_IDX )
    //  device_address = HMC5883_MAG_I2C_ADDRESS2 << 1;
  }

  return false;
}

bool Hmc5883::init()
{
  logg( "Hmc5883::init()" );

  i2c.writeByte( device_address, HMC58X3_R_CONFA, HMC_CONFA_8_SAMPLES | HMC_CONFA_DOR_15HZ | HMC_CONFA_NORMAL );   // Configuration Register A  -- 0 11 100 00  num samples: 8 ; output rate: 75Hz ; normal measurement mode
  HAL_Delay( 10 );

  i2c.writeByte( device_address, HMC58X3_R_CONFB, HMC_CONFB_GAIN_1_3GA );   // Configuration Register B  -- 001 00000    configuration gain 1.3Ga
  HAL_Delay( 10 );

  i2c.writeByte( device_address, HMC58X3_R_MODE, HMC_MODE_CONTINOUS );    // Mode register             -- 000000 00    continuous Conversion Mode
  HAL_Delay( 10 );

  return true;
}

bool Hmc5883::read( i16 * data )
{
  u8 buf[6];

  if ( !i2c.readBytes( device_address, HMC58X3_REG_DATA, buf, 6 ) )
  {
    data[0] = 0;
    data[1] = 0;
    data[2] = 0;
    return false;
  }

  data[0] = (i16)(buf[0] << 8 | buf[1]);
  data[1] = (i16)(buf[2] << 8 | buf[3]);
  data[2] = (i16)(buf[4] << 8 | buf[5]);
  return true;
}

#endif // USE_HMC5883
