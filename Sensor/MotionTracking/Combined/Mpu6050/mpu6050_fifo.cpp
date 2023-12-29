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
  return i2c.readBitFromByte( device_address, MPU6050_RA_FIFO_EN, MPU6050_TEMP_FIFO_EN_BIT );
}

// Set temperature FIFO enabled value.
// @param enabled New temperature FIFO enabled value
// @see getTempFIFOEnabled()
// @see MPU6050_RA_FIFO_EN
void Mpu6050::setTempFIFOEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_FIFO_EN, MPU6050_TEMP_FIFO_EN_BIT, enabled );
}

// Get gyroscope X-axis FIFO enabled value.
// When set to 1, this bit enables GYRO_XOUT_H and GYRO_XOUT_L (Registers 67 and
// 68) to be written into the FIFO MPU6050_buffer.
// @return Current gyroscope X-axis FIFO enabled value
// @see MPU6050_RA_FIFO_EN
bool Mpu6050::getXGyroFIFOEnabled()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_FIFO_EN, MPU6050_XG_FIFO_EN_BIT );
}

// Set gyroscope X-axis FIFO enabled value.
// @param enabled New gyroscope X-axis FIFO enabled value
// @see getXGyroFIFOEnabled()
// @see MPU6050_RA_FIFO_EN
void Mpu6050::setXGyroFIFOEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_FIFO_EN, MPU6050_XG_FIFO_EN_BIT, enabled );
}

// Get gyroscope Y-axis FIFO enabled value.
// When set to 1, this bit enables GYRO_YOUT_H and GYRO_YOUT_L (Registers 69 and
// 70) to be written into the FIFO MPU6050_buffer.
// @return Current gyroscope Y-axis FIFO enabled value
// @see MPU6050_RA_FIFO_EN
bool Mpu6050::getYGyroFIFOEnabled()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_FIFO_EN, MPU6050_YG_FIFO_EN_BIT );
}

// Set gyroscope Y-axis FIFO enabled value.
// @param enabled New gyroscope Y-axis FIFO enabled value
// @see getYGyroFIFOEnabled()
// @see MPU6050_RA_FIFO_EN
void Mpu6050::setYGyroFIFOEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_FIFO_EN, MPU6050_YG_FIFO_EN_BIT, enabled );
}

// Get gyroscope Z-axis FIFO enabled value.
// When set to 1, this bit enables GYRO_ZOUT_H and GYRO_ZOUT_L (Registers 71 and
// 72) to be written into the FIFO MPU6050_buffer.
// @return Current gyroscope Z-axis FIFO enabled value
// @see MPU6050_RA_FIFO_EN
bool Mpu6050::getZGyroFIFOEnabled()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_FIFO_EN, MPU6050_ZG_FIFO_EN_BIT );
}

// Set gyroscope Z-axis FIFO enabled value.
// @param enabled New gyroscope Z-axis FIFO enabled value
// @see getZGyroFIFOEnabled()
// @see MPU6050_RA_FIFO_EN
void Mpu6050::setZGyroFIFOEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_FIFO_EN, MPU6050_ZG_FIFO_EN_BIT, enabled );
}

// Get accelerometer FIFO enabled value.
// When set to 1, this bit enables ACCEL_XOUT_H, ACCEL_XOUT_L, ACCEL_YOUT_H,
// ACCEL_YOUT_L, ACCEL_ZOUT_H, and ACCEL_ZOUT_L (Registers 59 to 64) to be
// written into the FIFO MPU6050_buffer.
// @return Current accelerometer FIFO enabled value
// @see MPU6050_RA_FIFO_EN
bool Mpu6050::getAccelFIFOEnabled()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_FIFO_EN, MPU6050_ACCEL_FIFO_EN_BIT );
}

// Set accelerometer FIFO enabled value.
// @param enabled New accelerometer FIFO enabled value
// @see getAccelFIFOEnabled()
// @see MPU6050_RA_FIFO_EN
void Mpu6050::setAccelFIFOEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_FIFO_EN, MPU6050_ACCEL_FIFO_EN_BIT, enabled );
}

// Get Slave 2 FIFO enabled value.
// When set to 1, this bit enables EXT_SENS_DATA registers (Registers 73 to 96)
// associated with Slave 2 to be written into the FIFO MPU6050_buffer.
// @return Current Slave 2 FIFO enabled value
// @see MPU6050_RA_FIFO_EN
bool Mpu6050::getSlave2FIFOEnabled()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_FIFO_EN, MPU6050_SLV2_FIFO_EN_BIT );
}

// Set Slave 2 FIFO enabled value.
// @param enabled New Slave 2 FIFO enabled value
// @see getSlave2FIFOEnabled()
// @see MPU6050_RA_FIFO_EN
void Mpu6050::setSlave2FIFOEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_FIFO_EN, MPU6050_SLV2_FIFO_EN_BIT, enabled );
}

// Get Slave 1 FIFO enabled value.
// When set to 1, this bit enables EXT_SENS_DATA registers (Registers 73 to 96)
// associated with Slave 1 to be written into the FIFO MPU6050_buffer.
// @return Current Slave 1 FIFO enabled value
// @see MPU6050_RA_FIFO_EN
bool Mpu6050::getSlave1FIFOEnabled()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_FIFO_EN, MPU6050_SLV1_FIFO_EN_BIT );
}

// Set Slave 1 FIFO enabled value.
// @param enabled New Slave 1 FIFO enabled value
// @see getSlave1FIFOEnabled()
// @see MPU6050_RA_FIFO_EN
void Mpu6050::setSlave1FIFOEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_FIFO_EN, MPU6050_SLV1_FIFO_EN_BIT, enabled );
}

// Get Slave 0 FIFO enabled value.
// When set to 1, this bit enables EXT_SENS_DATA registers (Registers 73 to 96)
// associated with Slave 0 to be written into the FIFO MPU6050_buffer.
// @return Current Slave 0 FIFO enabled value
// @see MPU6050_RA_FIFO_EN
bool Mpu6050::getSlave0FIFOEnabled()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_FIFO_EN, MPU6050_SLV0_FIFO_EN_BIT );
}

// Set Slave 0 FIFO enabled value.
// @param enabled New Slave 0 FIFO enabled value
// @see getSlave0FIFOEnabled()
// @see MPU6050_RA_FIFO_EN
void Mpu6050::setSlave0FIFOEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_FIFO_EN, MPU6050_SLV0_FIFO_EN_BIT, enabled );
}


// ================================================================================================== I2C_MST_CTRL register

// Get Slave 3 FIFO enabled value.
// When set to 1, this bit enables EXT_SENS_DATA registers (Registers 73 to 96)
// associated with Slave 3 to be written into the FIFO MPU6050_buffer.
// @return Current Slave 3 FIFO enabled value
// @see MPU6050_RA_MST_CTRL
bool Mpu6050::getSlave3FIFOEnabled()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_I2C_MST_CTRL, MPU6050_SLV_3_FIFO_EN_BIT );
}

// Set Slave 3 FIFO enabled value.
// @param enabled New Slave 3 FIFO enabled value
// @see getSlave3FIFOEnabled()
// @see MPU6050_RA_MST_CTRL
void Mpu6050::setSlave3FIFOEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_I2C_MST_CTRL, MPU6050_SLV_3_FIFO_EN_BIT, enabled );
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
  return i2c.readBitFromByte( device_address, MPU6050_RA_USER_CTRL, MPU6050_USERCTRL_FIFO_EN_BIT );
}

// Set FIFO enabled status.
// @param enabled New FIFO enabled status
// @see getFIFOEnabled()
// @see MPU6050_RA_USER_CTRL
// @see MPU6050_USERCTRL_FIFO_EN_BIT
void Mpu6050::setFIFOEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_USER_CTRL, MPU6050_USERCTRL_FIFO_EN_BIT, enabled );
}

/*
// Reset the FIFO.
// This bit resets the FIFO MPU6050_buffer when set to 1 while FIFO_EN equals 0. This
// bit automatically clears to 0 after the reset has been triggered.
// @see MPU6050_RA_USER_CTRL
// @see MPU6050_USERCTRL_FIFO_RESET_BIT
void Mpu6050::resetFIFO()
{
  i2c.writeBitToByte( device_address, MPU6050_RA_USER_CTRL, MPU6050_USERCTRL_FIFO_RESET_BIT, true );
}


// ================================================================================================== FIFO_COUNT* registers

// Get current FIFO MPU6050_buffer size.
// This value indicates the number of bytes stored in the FIFO MPU6050_buffer. This
// number is in turn the number of bytes that can be read from the FIFO MPU6050_buffer
// and it is directly proportional to the number of samples available given the
// set of sensor data bound to be stored in the FIFO (register 35 and 36).
// @return Current FIFO MPU6050_buffer size

u16 Mpu6050::getFIFOCount()
{
  // TODO: use readWord
  i2c.readBytes( device_address, MPU6050_RA_FIFO_COUNTH, buffer, 2, 0 );
  return (((u16)buffer[0]) << 8) | buffer[1];
}


// ================================================================================================== FIFO_R_W register

// Get byte from FIFO MPU6050_buffer.
// This register is used to read and write data from the FIFO MPU6050_buffer. Data is
// written to the FIFO in order of register number (from lowest to highest). If
// all the FIFO enable flags (see below) are enabled and all External Sensor
// Data registers (Registers 73 to 96) are associated with a Slave device, the
// contents of registers 59 through 96 will be written in order at the Sample
// Rate.
//
// The contents of the sensor data registers (Registers 59 to 96) are written
// into the FIFO MPU6050_buffer when their corresponding FIFO enable flags are set to 1
// in FIFO_EN (Register 35). An additional flag for the sensor data registers
// associated with I2C Slave 3 can be found in I2C_MST_CTRL (Register 36).
//
// If the FIFO MPU6050_buffer has overflowed, the status bit FIFO_OFLOW_INT is
// automatically set to 1. This bit is located in INT_STATUS (Register 58).
// When the FIFO MPU6050_buffer has overflowed, the oldest data will be lost and new
// data will be written to the FIFO.
//
// If the FIFO MPU6050_buffer is empty, reading this register will return the last byte
// that was previously read from the FIFO until new data is available. The user
// should check FIFO_COUNT to ensure that the FIFO MPU6050_buffer is not read when
// empty.
//
// @return Byte from FIFO MPU6050_buffer
u8 Mpu6050::getFIFOByte()
{
  i2c.readByte(device_address, MPU6050_RA_FIFO_R_W, buffer, 0 );
  return buffer[0];
}

void Mpu6050::getFIFOBytes( u8 *data, u8 length )
{
  i2c.readBytes( device_address, MPU6050_RA_FIFO_R_W, length, data, 0 );
}

// Write byte to FIFO MPU6050_buffer.
// @see getFIFOByte()
// @see MPU6050_RA_FIFO_R_W
void Mpu6050::setFIFOByte( u8 data )
{
  i2c.writeByte( device_address, MPU6050_RA_FIFO_R_W, data );
}
*/

#endif // USE_MPU6050
