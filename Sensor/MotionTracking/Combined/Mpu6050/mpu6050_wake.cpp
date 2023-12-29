#include "mpu6050.h"
#include "mpu6050_consts.h"


#ifdef USE_MPU6050

/*
// ================================================================================================== MOT_DETECT_CTRL register

// Get accelerometer power-on delay.
// The accelerometer data path provides samples to the sensor registers, Motion detection, Zero Motion detection, and Free Fall detection modules.
// The signal path contains filters which must be flushed on wake-up with new samples before the detection modules begin operations.
// The default wake-up delay, of 4ms can be lengthened by up to 3ms.
// This additional delay is specified in ACCEL_ON_DELAY in units of 1 LSB = 1 ms.
// The user may select any value above zero unless instructed otherwise by InvenSense.
// Please refer to Section 8 of the MPU-6000/MPU-6050 Product Specification document for further information regarding the detection modules.
// @return Current accelerometer power-on delay
// @see MPU6050_RA_MOT_DETECT_CTRL
// @see MPU6050_DETECT_ACCEL_ON_DELAY_BIT
u8 Mpu6050::getAccelerometerPowerOnDelay()
{
  return i2c.readBitsFromByte( device_address, MPU6050_RA_MOT_DETECT_CTRL, MPU6050_DETECT_ACCEL_ON_DELAY_BIT, MPU6050_DETECT_ACCEL_ON_DELAY_LENGTH );
}

// Set accelerometer power-on delay.
// @param delay New accelerometer power-on delay (0-3)
// @see getAccelerometerPowerOnDelay()
// @see MPU6050_RA_MOT_DETECT_CTRL
// @see MPU6050_DETECT_ACCEL_ON_DELAY_BIT
void Mpu6050::setAccelerometerPowerOnDelay( u8 delay )
{
  i2c.writeBitsToByte( device_address, MPU6050_RA_MOT_DETECT_CTRL, MPU6050_DETECT_ACCEL_ON_DELAY_BIT, MPU6050_DETECT_ACCEL_ON_DELAY_LENGTH, delay );
}


// ================================================================================================== PWR_MGMT_1 register

// Get wake cycle enabled status.
// When this bit is set to 1 and SLEEP is disabled,
// the MPU-60X0 will cycle between sleep mode and waking up to take a single sample of data from active sensors at a rate determined by LP_WAKE_CTRL (register 108).
// @return Current sleep mode enabled status
// @see MPU6050_RA_PWR_MGMT_1
// @see MPU6050_PWR1_CYCLE_BIT
bool Mpu6050::getWakeCycleEnabled()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_PWR_MGMT_1, MPU6050_PWR1_CYCLE_BIT, buffer, 0 );
  return buffer[0];
}

// Set wake cycle enabled status.
// @param enabled New sleep mode enabled status
// @see getWakeCycleEnabled()
// @see MPU6050_RA_PWR_MGMT_1
// @see MPU6050_PWR1_CYCLE_BIT
void Mpu6050::setWakeCycleEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_PWR_MGMT_1, MPU6050_PWR1_CYCLE_BIT, enabled );
}



// ================================================================================================== PWR_MGMT_2 register

// Get wake frequency in Accel-Only Low Power Mode.
// The MPU-60X0 can be put into Accelerometer Only Low Power Mode by setting
// PWRSEL to 1 in the Power Management 1 register (Register 107). In this mode,
// the device will power off all devices except for the primary I2C interface,
// waking only the accelerometer at fixed intervals to take a single
// measurement. The frequency of wake-ups can be configured with LP_WAKE_CTRL
// as shown below:
//
// <pre>
// LP_WAKE_CTRL | Wake-up Frequency
// -------------+------------------
// 0            | 1.25 Hz
// 1            | 2.5 Hz
// 2            | 5 Hz
// 3            | 10 Hz
// <pre>
//
// For further information regarding the MPU-60X0's power modes, please refer to
// Register 107.
//
// @return Current wake frequency
// @see MPU6050_RA_PWR_MGMT_2
u8 Mpu6050::getWakeFrequency()
{
  return i2c.readBitsFromByte( device_address, MPU6050_RA_PWR_MGMT_2, MPU6050_PWR2_LP_WAKE_CTRL_BIT, MPU6050_PWR2_LP_WAKE_CTRL_LENGTH );
}

// Set wake frequency in Accel-Only Low Power Mode.
// @param frequency New wake frequency
// @see MPU6050_RA_PWR_MGMT_2
void Mpu6050::setWakeFrequency( u8 frequency )
{
  i2c.writeBitsToByte( device_address, MPU6050_RA_PWR_MGMT_2, MPU6050_PWR2_LP_WAKE_CTRL_BIT, MPU6050_PWR2_LP_WAKE_CTRL_LENGTH, frequency );
}

// Get X-axis accelerometer standby enabled status.
// If enabled, the X-axis will not gather or report data (or use power).
// @return Current X-axis standby enabled status
// @see MPU6050_RA_PWR_MGMT_2
// @see MPU6050_PWR2_STBY_XA_BIT
bool Mpu6050::getStandbyXAccelEnabled()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_PWR_MGMT_2, MPU6050_PWR2_STBY_XA_BIT, buffer, 0 );
  return buffer[0];
}

// Set X-axis accelerometer standby enabled status.
// @param New X-axis standby enabled status
// @see getStandbyXAccelEnabled()
// @see MPU6050_RA_PWR_MGMT_2
// @see MPU6050_PWR2_STBY_XA_BIT
void Mpu6050::setStandbyXAccelEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_PWR_MGMT_2, MPU6050_PWR2_STBY_XA_BIT, enabled );
}

// Get Y-axis accelerometer standby enabled status.
// If enabled, the Y-axis will not gather or report data (or use power).
// @return Current Y-axis standby enabled status
// @see MPU6050_RA_PWR_MGMT_2
// @see MPU6050_PWR2_STBY_YA_BIT
bool Mpu6050::getStandbyYAccelEnabled()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_PWR_MGMT_2, MPU6050_PWR2_STBY_YA_BIT, buffer, 0 );
  return buffer[0];
}

// Set Y-axis accelerometer standby enabled status.
// @param New Y-axis standby enabled status
// @see getStandbyYAccelEnabled()
// @see MPU6050_RA_PWR_MGMT_2
// @see MPU6050_PWR2_STBY_YA_BIT
void Mpu6050::setStandbyYAccelEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_PWR_MGMT_2, MPU6050_PWR2_STBY_YA_BIT, enabled );
}

// Get Z-axis accelerometer standby enabled status.
// If enabled, the Z-axis will not gather or report data (or use power).
// @return Current Z-axis standby enabled status
// @see MPU6050_RA_PWR_MGMT_2
// @see MPU6050_PWR2_STBY_ZA_BIT
bool Mpu6050::getStandbyZAccelEnabled()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_PWR_MGMT_2, MPU6050_PWR2_STBY_ZA_BIT, buffer, 0 );
  return buffer[0];
}

// Set Z-axis accelerometer standby enabled status.
// @param New Z-axis standby enabled status
// @see getStandbyZAccelEnabled()
// @see MPU6050_RA_PWR_MGMT_2
// @see MPU6050_PWR2_STBY_ZA_BIT
void Mpu6050::setStandbyZAccelEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_PWR_MGMT_2, MPU6050_PWR2_STBY_ZA_BIT, enabled );
}

// Get X-axis gyroscope standby enabled status.
// If enabled, the X-axis will not gather or report data (or use power).
// @return Current X-axis standby enabled status
// @see MPU6050_RA_PWR_MGMT_2
// @see MPU6050_PWR2_STBY_XG_BIT
bool Mpu6050::getStandbyXGyroEnabled()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_PWR_MGMT_2, MPU6050_PWR2_STBY_XG_BIT, buffer, 0 );
  return buffer[0];
}

// Set X-axis gyroscope standby enabled status.
// @param New X-axis standby enabled status
// @see getStandbyXGyroEnabled()
// @see MPU6050_RA_PWR_MGMT_2
// @see MPU6050_PWR2_STBY_XG_BIT
void Mpu6050::setStandbyXGyroEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_PWR_MGMT_2, MPU6050_PWR2_STBY_XG_BIT, enabled );
}

// Get Y-axis gyroscope standby enabled status.
// If enabled, the Y-axis will not gather or report data (or use power).
// @return Current Y-axis standby enabled status
// @see MPU6050_RA_PWR_MGMT_2
// @see MPU6050_PWR2_STBY_YG_BIT
bool Mpu6050::getStandbyYGyroEnabled()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_PWR_MGMT_2, MPU6050_PWR2_STBY_YG_BIT, buffer, 0 );
  return buffer[0];
}

// Set Y-axis gyroscope standby enabled status.
// @param New Y-axis standby enabled status
// @see getStandbyYGyroEnabled()
// @see MPU6050_RA_PWR_MGMT_2
// @see MPU6050_PWR2_STBY_YG_BIT
void Mpu6050::setStandbyYGyroEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_PWR_MGMT_2, MPU6050_PWR2_STBY_YG_BIT, enabled );
}

// Get Z-axis gyroscope standby enabled status.
// If enabled, the Z-axis will not gather or report data (or use power).
// @return Current Z-axis standby enabled status
// @see MPU6050_RA_PWR_MGMT_2
// @see MPU6050_PWR2_STBY_ZG_BIT
bool Mpu6050::getStandbyZGyroEnabled()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_PWR_MGMT_2, MPU6050_PWR2_STBY_ZG_BIT, buffer, 0 );
  return buffer[0];
}

// Set Z-axis gyroscope standby enabled status.
// @param New Z-axis standby enabled status
// @see getStandbyZGyroEnabled()
// @see MPU6050_RA_PWR_MGMT_2
// @see MPU6050_PWR2_STBY_ZG_BIT
void Mpu6050::setStandbyZGyroEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_PWR_MGMT_2, MPU6050_PWR2_STBY_ZG_BIT, enabled );
}
*/

#endif // USE_MPU6050
