#include "mpu6050.h"
#include "mpu6050_consts.h"
#include "Sensor/MotionTracking/Compass/Hmc5883/hmc5883_consts.h"
#include "Dbg/dbg.h"
#include "Common/common.h"


#if defined(USE_MPU6050) && defined(USE_HMC5883)

void Mpu6050::initSlaveCompass()
{
  logg( "Mpu6050::initSlaveCompass()" );

  if ( !slave_compass )
    return;

  setI2CMasterModeEnabled( false );
  setI2CBypassEnabled( true );

  HAL_Delay( 10 );

  bool b = slave_compass->detect();
  logg( "slave_compass.detect()  b %s", B2STR(b) );
  if ( !b )
  {
    is_valid = false;
    return;
  }

  slave_compass->init();

  setI2CBypassEnabled( false );
  setI2CMasterModeEnabled( true );
  resetI2CMaster();

  HAL_Delay( 10 );

  setMasterClockSpeed( MPU6050_CLOCK_DIV_400 ); // 400 kHz
  setMyDefaults_PWR_MGMT_1();


  // init slave register
  setSlaveAddress( 0, HMC5883_MAG_I2C_ADDRESS | 0x80 );
  setSlaveRegister( 0, HMC58X3_REG_DATA );
  setSlaveDataLength( 0, 6 );
  setSlaveEnabled( 0, true );
}

#endif // defined(USE_MPU6050) && defined(USE_HMC5883)
