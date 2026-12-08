#include "mpu6050.h"
#include "mpu6050_consts.h"


#ifdef USE_MPU6050

// ================================================================================================== FIFO_EN register

// Get temperature FIFO enabled value.
// When set to 1, this bit enables TEMP_OUT_H and TEMP_OUT_L (Registers 65 and
// 66) to be written into the FIFO MPU6050_buffer.
// @return Current temperature FIFO enabled value
// @see MPU6050_RA_FIFO_EN
bool Mpu6050::getTempFIFOEnabled()
{
  return i2c.readBitFromByte( MPU6050_RA_FIFO_EN, MPU6050_TEMP_FIFO_EN_BIT );
}

// Set temperature FIFO enabled value.
// @param enabled New temperature FIFO enabled value
// @see getTempFIFOEnabled()
// @see MPU6050_RA_FIFO_EN
void Mpu6050::setTempFIFOEnabled( bool enabled )
{
  i2c.writeBitToByte( MPU6050_RA_FIFO_EN, MPU6050_TEMP_FIFO_EN_BIT, enabled );
}

// Get gyroscope X-axis FIFO enabled value.
// When set to 1, this bit enables GYRO_XOUT_H and GYRO_XOUT_L (Registers 67 and
// 68) to be written into the FIFO MPU6050_buffer.
// @return Current gyroscope X-axis FIFO enabled value
// @see MPU6050_RA_FIFO_EN
bool Mpu6050::getXGyroFIFOEnabled()
{
  return i2c.readBitFromByte( MPU6050_RA_FIFO_EN, MPU6050_XG_FIFO_EN_BIT );
}

// Set gyroscope X-axis FIFO enabled value.
// @param enabled New gyroscope X-axis FIFO enabled value
// @see getXGyroFIFOEnabled()
// @see MPU6050_RA_FIFO_EN
void Mpu6050::setXGyroFIFOEnabled( bool enabled )
{
  i2c.writeBitToByte( MPU6050_RA_FIFO_EN, MPU6050_XG_FIFO_EN_BIT, enabled );
}

// Get gyroscope Y-axis FIFO enabled value.
// When set to 1, this bit enables GYRO_YOUT_H and GYRO_YOUT_L (Registers 69 and
// 70) to be written into the FIFO MPU6050_buffer.
// @return Current gyroscope Y-axis FIFO enabled value
// @see MPU6050_RA_FIFO_EN
bool Mpu6050::getYGyroFIFOEnabled()
{
  return i2c.readBitFromByte( MPU6050_RA_FIFO_EN, MPU6050_YG_FIFO_EN_BIT );
}

// Set gyroscope Y-axis FIFO enabled value.
// @param enabled New gyroscope Y-axis FIFO enabled value
// @see getYGyroFIFOEnabled()
// @see MPU6050_RA_FIFO_EN
void Mpu6050::setYGyroFIFOEnabled( bool enabled )
{
  i2c.writeBitToByte( MPU6050_RA_FIFO_EN, MPU6050_YG_FIFO_EN_BIT, enabled );
}

// Get gyroscope Z-axis FIFO enabled value.
// When set to 1, this bit enables GYRO_ZOUT_H and GYRO_ZOUT_L (Registers 71 and
// 72) to be written into the FIFO MPU6050_buffer.
// @return Current gyroscope Z-axis FIFO enabled value
// @see MPU6050_RA_FIFO_EN
bool Mpu6050::getZGyroFIFOEnabled()
{
  return i2c.readBitFromByte( MPU6050_RA_FIFO_EN, MPU6050_ZG_FIFO_EN_BIT );
}

// Set gyroscope Z-axis FIFO enabled value.
// @param enabled New gyroscope Z-axis FIFO enabled value
// @see getZGyroFIFOEnabled()
// @see MPU6050_RA_FIFO_EN
void Mpu6050::setZGyroFIFOEnabled( bool enabled )
{
  i2c.writeBitToByte( MPU6050_RA_FIFO_EN, MPU6050_ZG_FIFO_EN_BIT, enabled );
}

// Get accelerometer FIFO enabled value.
// When set to 1, this bit enables ACCEL_XOUT_H, ACCEL_XOUT_L, ACCEL_YOUT_H,
// ACCEL_YOUT_L, ACCEL_ZOUT_H, and ACCEL_ZOUT_L (Registers 59 to 64) to be
// written into the FIFO MPU6050_buffer.
// @return Current accelerometer FIFO enabled value
// @see MPU6050_RA_FIFO_EN
bool Mpu6050::getAccelFIFOEnabled()
{
  return i2c.readBitFromByte( MPU6050_RA_FIFO_EN, MPU6050_ACCEL_FIFO_EN_BIT );
}

// Set accelerometer FIFO enabled value.
// @param enabled New accelerometer FIFO enabled value
// @see getAccelFIFOEnabled()
// @see MPU6050_RA_FIFO_EN
void Mpu6050::setAccelFIFOEnabled( bool enabled )
{
  i2c.writeBitToByte( MPU6050_RA_FIFO_EN, MPU6050_ACCEL_FIFO_EN_BIT, enabled );
}

// Get Slave 2 FIFO enabled value.
// When set to 1, this bit enables EXT_SENS_DATA registers (Registers 73 to 96)
// associated with Slave 2 to be written into the FIFO MPU6050_buffer.
// @return Current Slave 2 FIFO enabled value
// @see MPU6050_RA_FIFO_EN
bool Mpu6050::getSlave2FIFOEnabled()
{
  return i2c.readBitFromByte( MPU6050_RA_FIFO_EN, MPU6050_SLV2_FIFO_EN_BIT );
}

// Set Slave 2 FIFO enabled value.
// @param enabled New Slave 2 FIFO enabled value
// @see getSlave2FIFOEnabled()
// @see MPU6050_RA_FIFO_EN
void Mpu6050::setSlave2FIFOEnabled( bool enabled )
{
  i2c.writeBitToByte( MPU6050_RA_FIFO_EN, MPU6050_SLV2_FIFO_EN_BIT, enabled );
}

// Get Slave 1 FIFO enabled value.
// When set to 1, this bit enables EXT_SENS_DATA registers (Registers 73 to 96)
// associated with Slave 1 to be written into the FIFO MPU6050_buffer.
// @return Current Slave 1 FIFO enabled value
// @see MPU6050_RA_FIFO_EN
bool Mpu6050::getSlave1FIFOEnabled()
{
  return i2c.readBitFromByte( MPU6050_RA_FIFO_EN, MPU6050_SLV1_FIFO_EN_BIT );
}

// Set Slave 1 FIFO enabled value.
// @param enabled New Slave 1 FIFO enabled value
// @see getSlave1FIFOEnabled()
// @see MPU6050_RA_FIFO_EN
void Mpu6050::setSlave1FIFOEnabled( bool enabled )
{
  i2c.writeBitToByte( MPU6050_RA_FIFO_EN, MPU6050_SLV1_FIFO_EN_BIT, enabled );
}

// Get Slave 0 FIFO enabled value.
// When set to 1, this bit enables EXT_SENS_DATA registers (Registers 73 to 96)
// associated with Slave 0 to be written into the FIFO MPU6050_buffer.
// @return Current Slave 0 FIFO enabled value
// @see MPU6050_RA_FIFO_EN
bool Mpu6050::getSlave0FIFOEnabled()
{
  return i2c.readBitFromByte( MPU6050_RA_FIFO_EN, MPU6050_SLV0_FIFO_EN_BIT );
}

// Set Slave 0 FIFO enabled value.
// @param enabled New Slave 0 FIFO enabled value
// @see getSlave0FIFOEnabled()
// @see MPU6050_RA_FIFO_EN
void Mpu6050::setSlave0FIFOEnabled( bool enabled )
{
  i2c.writeBitToByte( MPU6050_RA_FIFO_EN, MPU6050_SLV0_FIFO_EN_BIT, enabled );
}


// ================================================================================================== I2C_MST_CTRL register

// Get Slave 3 FIFO enabled value.
// When set to 1, this bit enables EXT_SENS_DATA registers (Registers 73 to 96)
// associated with Slave 3 to be written into the FIFO MPU6050_buffer.
// @return Current Slave 3 FIFO enabled value
// @see MPU6050_RA_MST_CTRL
bool Mpu6050::getSlave3FIFOEnabled()
{
  return i2c.readBitFromByte( MPU6050_RA_I2C_MST_CTRL, MPU6050_SLV_3_FIFO_EN_BIT );
}

// Set Slave 3 FIFO enabled value.
// @param enabled New Slave 3 FIFO enabled value
// @see getSlave3FIFOEnabled()
// @see MPU6050_RA_MST_CTRL
void Mpu6050::setSlave3FIFOEnabled( bool enabled )
{
  i2c.writeBitToByte( MPU6050_RA_I2C_MST_CTRL, MPU6050_SLV_3_FIFO_EN_BIT, enabled );
}


// ================================================================================================== USER_CTRL register

// Get FIFO enabled status.
// When this bit is set to 0, the FIFO MPU6050_buffer is disabled. The FIFO MPU6050_buffer
// cannot be written to or read from while disabled. The FIFO MPU6050_buffer's state
// does not change unless the MPU-60X0 is power cycled.
// @return Current FIFO enabled status
// @see MPU6050_RA_USER_CTRL
// @see MPU6050_USERCTRL_FIFO_EN_BIT
bool Mpu6050::getFIFOEnabled()
{
  return i2c.readBitFromByte( MPU6050_RA_USER_CTRL, MPU6050_USERCTRL_FIFO_EN_BIT );
}

// Set FIFO enabled status.
// @param enabled New FIFO enabled status
// @see getFIFOEnabled()
// @see MPU6050_RA_USER_CTRL
// @see MPU6050_USERCTRL_FIFO_EN_BIT
void Mpu6050::setFIFOEnabled( bool enabled )
{
  i2c.writeBitToByte( MPU6050_RA_USER_CTRL, MPU6050_USERCTRL_FIFO_EN_BIT, enabled );
}


#endif // USE_MPU6050
