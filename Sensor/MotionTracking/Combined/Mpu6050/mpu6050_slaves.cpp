#include "mpu6050.h"
#include "mpu6050_consts.h"


#ifdef USE_MPU6050


// ================================================================================================== USER_CTRL register

// Get I2C Master Mode enabled status.
// When this mode is enabled, the MPU-60X0 acts as the I2C Master to the external sensor slave devices on the auxiliary I2C bus.
// When this bit is cleared to 0, the auxiliary I2C bus lines (AUX_DA and AUX_CL) are logically driven by the primary I2C bus (SDA and SCL).
// This is a precondition to enabling Bypass Mode.
// For further information regarding Bypass Mode, please refer to Register 55.
// @return Current I2C Master Mode enabled status
// @see MPU6050_RA_USER_CTRL
// @see MPU6050_USERCTRL_I2C_MST_EN_BIT
bool Mpu6050::getI2CMasterModeEnabled()
{
  return i2c.readBitFromByte( MPU6050_RA_USER_CTRL, MPU6050_USERCTRL_I2C_MST_EN_BIT );
}

// Set I2C Master Mode enabled status.
// @param enabled New I2C Master Mode enabled status
// @see getI2CMasterModeEnabled()
// @see MPU6050_RA_USER_CTRL
// @see MPU6050_USERCTRL_I2C_MST_EN_BIT
void Mpu6050::setI2CMasterModeEnabled( bool enabled )
{
  i2c.writeBitToByte( MPU6050_RA_USER_CTRL, MPU6050_USERCTRL_I2C_MST_EN_BIT, enabled );
}

// Reset the I2C Master.
// This bit resets the I2C Master when set to 1 while I2C_MST_EN equals 0.
// This bit automatically clears to 0 after the reset has been triggered.
// @see MPU6050_RA_USER_CTRL
// @see MPU6050_USERCTRL_I2C_MST_RESET_BIT
void Mpu6050::resetI2CMaster()
{
  i2c.writeBitToByte( MPU6050_RA_USER_CTRL, MPU6050_USERCTRL_I2C_MST_RESET_BIT, true );
}

// ================================================================================================== INT_PIN_CFG register

// Get I2C bypass enabled status.
// When this bit is equal to 1 and I2C_MST_EN (Register 106 bit[5]) is equal to 0,
// the host application processor will be able to directly access the auxiliary I2C bus of the MPU-60X0.
// When this bit is equal to 0, the host application processor will not be able to directly access the auxiliary I2C bus of the MPU-60X0
// regardless of the state of I2C_MST_EN (Register 106 bit[5]).
// @return Current I2C bypass enabled status
// @see MPU6050_RA_INT_PIN_CFG
// @see MPU6050_INTCFG_I2C_BYPASS_EN_BIT
bool Mpu6050::getI2CBypassEnabled()
{
  return i2c.readBitFromByte( MPU6050_RA_INT_PIN_CFG, MPU6050_INTCFG_I2C_BYPASS_EN_BIT );
}

// Set I2C bypass enabled status.
// When this bit is equal to 1 and I2C_MST_EN (Register 106 bit[5]) is equal to 0,
// the host application processor will be able to directly access the auxiliary I2C bus of the MPU-60X0.
// When this bit is equal to 0, the host application processor will not be able to directly access the auxiliary I2C bus of the MPU-60X0
// regardless of the state of I2C_MST_EN (Register 106 bit[5]).
// @param enabled New I2C bypass enabled status
// @see MPU6050_RA_INT_PIN_CFG
// @see MPU6050_INTCFG_I2C_BYPASS_EN_BIT
void Mpu6050::setI2CBypassEnabled( bool enabled )
{
  i2c.writeBitToByte( MPU6050_RA_INT_PIN_CFG, MPU6050_INTCFG_I2C_BYPASS_EN_BIT, enabled );
}


// Get wait-for-external-sensor-data enabled value.
// When the WAIT_FOR_ES bit is set to 1, the Data Ready interrupt will be
// delayed until External Sensor data from the Slave Devices are loaded into the
// EXT_SENS_DATA registers. This is used to ensure that both the internal sensor
// data (i.e. from gyro and accel) and external sensor data have been loaded to
// their respective data registers (i.e. the data is synced) when the Data Ready
// interrupt is triggered.
//
// @return Current wait-for-external-sensor-data enabled value
// @see MPU6050_RA_I2C_MST_CTRL
bool Mpu6050::getWaitForExternalSensorEnabled()
{
  return i2c.readBitFromByte( MPU6050_RA_I2C_MST_CTRL, MPU6050_WAIT_FOR_ES_BIT );
}

// Set wait-for-external-sensor-data enabled value.
// @param enabled New wait-for-external-sensor-data enabled value
// @see getWaitForExternalSensorEnabled()
// @see MPU6050_RA_I2C_MST_CTRL
void Mpu6050::setWaitForExternalSensorEnabled( bool enabled )
{
  i2c.writeBitToByte( MPU6050_RA_I2C_MST_CTRL, MPU6050_WAIT_FOR_ES_BIT, enabled );
}


// ================================================================================================== I2C_SLV* registers (Slave 0-3)

// Get the I2C address of the specified slave (0-3).
// Note that Bit 7 (MSB) controls read/write mode. If Bit 7 is set, it's a read
// operation, and if it is cleared, then it's a write operation. The remaining
// bits (6-0) are the 7-bit device address of the slave device.
//
// In read mode, the result of the read is placed in the lowest available
// EXT_SENS_DATA register. For further information regarding the allocation of
// read results, please refer to the EXT_SENS_DATA register description
// (Registers 73 - 96).
//
// The MPU-6050 supports a total of five slaves, but Slave 4 has unique
// characteristics, and so it has its own functions (getSlave4* and setSlave4*).
//
// I2C data transactions are performed at the Sample Rate, as defined in
// Register 25. The user is responsible for ensuring that I2C data transactions
// to and from each enabled Slave can be completed within a single period of the
// Sample Rate.
//
// The I2C slave access rate can be reduced relative to the Sample Rate. This
// reduced access rate is determined by I2C_MST_DLY (Register 52). Whether a
// slave's access rate is reduced relative to the Sample Rate is determined by
// I2C_MST_DELAY_CTRL (Register 103).
//
// The processing order for the slaves is fixed. The sequence followed for
// processing the slaves is Slave 0, Slave 1, Slave 2, Slave 3 and Slave 4. If a
// particular Slave is disabled it will be skipped.
//
// Each slave can either be accessed at the sample rate or at a reduced sample
// rate. In a case where some slaves are accessed at the Sample Rate and some
// slaves are accessed at the reduced rate, the sequence of accessing the slaves
// (Slave 0 to Slave 4) is still followed. However, the reduced rate slaves will
// be skipped if their access rate dictates that they should not be accessed
// during that particular cycle. For further information regarding the reduced
// access rate, please refer to Register 52. Whether a slave is accessed at the
// Sample Rate or at the reduced rate is determined by the Delay Enable bits in
// Register 103.
//
// @param slave_idx Slave number (0-3)
// @return Current address for specified slave
// @see MPU6050_RA_I2C_SLV0_ADDR
u8 Mpu6050::getSlaveAddress( u8 slave_idx )
{
  if ( slave_idx > 3 )
    return 0;

  return i2c.readByteSimple( MPU6050_RA_I2C_SLV0_ADDR + slave_idx * 3 );
}

// Set the I2C address of the specified slave (0-3).
// @param slave_idx Slave number (0-3)
// @param address New address for specified slave
// @see getSlaveAddress()
// @see MPU6050_RA_I2C_SLV0_ADDR
void Mpu6050::setSlaveAddress( u8 slave_idx, u8 address )
{
  if ( slave_idx > 3 )
    return;

  i2c.writeByte( MPU6050_RA_I2C_SLV0_ADDR + slave_idx * 3, address );
}

// Get the active internal register for the specified slave (0-3).
// Read/write operations for this slave will be done to whatever internal
// register address is stored in this MPU register.
//
// The MPU-6050 supports a total of five slaves, but Slave 4 has unique
// characteristics, and so it has its own functions.
//
// @param slave_idx Slave number (0-3)
// @return Current active register for specified slave
// @see MPU6050_RA_I2C_SLV0_REG
u8 Mpu6050::getSlaveRegister( u8 slave_idx )
{
  if ( slave_idx > 3 )
    return 0;

  return i2c.readByteSimple( MPU6050_RA_I2C_SLV0_REG + slave_idx * 3 );
}

// Set the active internal register for the specified slave (0-3).
// @param slave_idx Slave number (0-3)
// @param reg New active register for specified slave
// @see getSlaveRegister()
// @see MPU6050_RA_I2C_SLV0_REG
void Mpu6050::setSlaveRegister( u8 slave_idx, u8 reg )
{
  if ( slave_idx > 3 )
    return;

  i2c.writeByte( MPU6050_RA_I2C_SLV0_REG + slave_idx * 3, reg );
}

// Get the enabled value for the specified slave (0-3).
// When set to 1, this bit enables Slave 0 for data transfer operations. When
// cleared to 0, this bit disables Slave 0 from data transfer operations.
// @param slave_idx Slave number (0-3)
// @return Current enabled value for specified slave
// @see MPU6050_RA_I2C_SLV0_CTRL
bool Mpu6050::getSlaveEnabled( u8 slave_idx )
{
  if ( slave_idx > 3 )
    return 0;

  return i2c.readBitFromByte( MPU6050_RA_I2C_SLV0_CTRL + slave_idx * 3, MPU6050_I2C_SLV_EN_BIT );
}

// Set the enabled value for the specified slave (0-3).
// @param slave_idx Slave number (0-3)
// @param enabled New enabled value for specified slave
// @see getSlaveEnabled()
// @see MPU6050_RA_I2C_SLV0_CTRL
void Mpu6050::setSlaveEnabled( u8 slave_idx, bool enabled )
{
  if ( slave_idx > 3 )
    return;

  i2c.writeBitToByte( MPU6050_RA_I2C_SLV0_CTRL + slave_idx * 3, MPU6050_I2C_SLV_EN_BIT, enabled );
}


// Get number of bytes to read for the specified slave (0-3).
// Specifies the number of bytes transferred to and from Slave 0. Clearing this
// bit to 0 is equivalent to disabling the register by writing 0 to I2C_SLV0_EN.
// @param slave_idx Slave number (0-3)
// @return Number of bytes to read for specified slave
// @see MPU6050_RA_I2C_SLV0_CTRL
u8 Mpu6050::getSlaveDataLength( u8 slave_idx )
{
  if ( slave_idx > 3 )
    return 0;

  return i2c.readBitsFromByte( MPU6050_RA_I2C_SLV0_CTRL + slave_idx * 3, MPU6050_I2C_SLV_LEN_BIT, MPU6050_I2C_SLV_LEN_LENGTH );
}

// Set number of bytes to read for the specified slave (0-3).
// @param slave_idx Slave number (0-3)
// @param length Number of bytes to read for specified slave
// @see getSlaveDataLength()
// @see MPU6050_RA_I2C_SLV0_CTRL
void Mpu6050::setSlaveDataLength( u8 slave_idx, u8 length )
{
  if ( slave_idx > 3 )
    return;

  i2c.writeBitsToByte( MPU6050_RA_I2C_SLV0_CTRL + slave_idx * 3, MPU6050_I2C_SLV_LEN_BIT, MPU6050_I2C_SLV_LEN_LENGTH, length );
}


#endif // USE_MPU6050
