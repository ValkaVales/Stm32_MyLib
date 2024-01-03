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
  return i2c.readBitFromByte( device_address, MPU6050_RA_USER_CTRL, MPU6050_USERCTRL_I2C_MST_EN_BIT );
}

// Set I2C Master Mode enabled status.
// @param enabled New I2C Master Mode enabled status
// @see getI2CMasterModeEnabled()
// @see MPU6050_RA_USER_CTRL
// @see MPU6050_USERCTRL_I2C_MST_EN_BIT
void Mpu6050::setI2CMasterModeEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_USER_CTRL, MPU6050_USERCTRL_I2C_MST_EN_BIT, enabled );
}

// Reset the I2C Master.
// This bit resets the I2C Master when set to 1 while I2C_MST_EN equals 0.
// This bit automatically clears to 0 after the reset has been triggered.
// @see MPU6050_RA_USER_CTRL
// @see MPU6050_USERCTRL_I2C_MST_RESET_BIT
void Mpu6050::resetI2CMaster()
{
  i2c.writeBitToByte( device_address, MPU6050_RA_USER_CTRL, MPU6050_USERCTRL_I2C_MST_RESET_BIT, true );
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
  return i2c.readBitFromByte( device_address, MPU6050_RA_INT_PIN_CFG, MPU6050_INTCFG_I2C_BYPASS_EN_BIT );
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
  i2c.writeBitToByte( device_address, MPU6050_RA_INT_PIN_CFG, MPU6050_INTCFG_I2C_BYPASS_EN_BIT, enabled );
}


/*
// ================================================================================================== I2C_MST_CTRL register

// Get multi-master enabled value.
// Multi-master capability allows multiple I2C masters to operate on the same
// bus. In circuits where multi-master capability is required, set MULT_MST_EN
// to 1. This will increase current drawn by approximately 30uA.
//
// In circuits where multi-master capability is required, the state of the I2C
// bus must always be monitored by each separate I2C Master. Before an I2C
// Master can assume arbitration of the bus, it must first confirm that no other
// I2C Master has arbitration of the bus. When MULT_MST_EN is set to 1, the
// MPU-60X0's bus arbitration detection logic is turned on, enabling it to
// detect when the bus is available.
//
// @return Current multi-master enabled value
// @see MPU6050_RA_I2C_MST_CTRL
bool Mpu6050::getMultiMasterEnabled()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_I2C_MST_CTRL, MPU6050_MULT_MST_EN_BIT );
}

// Set multi-master enabled value.
// @param enabled New multi-master enabled value
// @see getMultiMasterEnabled()
// @see MPU6050_RA_I2C_MST_CTRL
void Mpu6050::setMultiMasterEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_I2C_MST_CTRL, MPU6050_MULT_MST_EN_BIT, enabled );
}
*/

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
  return i2c.readBitFromByte( device_address, MPU6050_RA_I2C_MST_CTRL, MPU6050_WAIT_FOR_ES_BIT );
}

// Set wait-for-external-sensor-data enabled value.
// @param enabled New wait-for-external-sensor-data enabled value
// @see getWaitForExternalSensorEnabled()
// @see MPU6050_RA_I2C_MST_CTRL
void Mpu6050::setWaitForExternalSensorEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_I2C_MST_CTRL, MPU6050_WAIT_FOR_ES_BIT, enabled );
}

/*
// Get slave read/write transition enabled value.
// The I2C_MST_P_NSR bit configures the I2C Master's transition from one slave
// read to the next slave read. If the bit equals 0, there will be a restart
// between reads. If the bit equals 1, there will be a stop followed by a start
// of the following read. When a write transaction follows a read transaction,
// the stop followed by a start of the successive write will be always used.
//
// @return Current slave read/write transition enabled value
// @see MPU6050_RA_I2C_MST_CTRL
bool Mpu6050::getSlaveReadWriteTransitionEnabled()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_I2C_MST_CTRL, MPU6050_I2C_MST_P_NSR_BIT );
}

// Set slave read/write transition enabled value.
// @param enabled New slave read/write transition enabled value
// @see getSlaveReadWriteTransitionEnabled()
// @see MPU6050_RA_I2C_MST_CTRL
void Mpu6050::setSlaveReadWriteTransitionEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_I2C_MST_CTRL, MPU6050_I2C_MST_P_NSR_BIT, enabled );
}


// ================================================================================================== I2C_SLV*_DO register

// Write byte to Data Output container for specified slave.
// This register holds the output data written into Slave when Slave is set to
// write mode. For further information regarding Slave control, please
// refer to Registers 37 to 39 and immediately following.
// @param slave_idx Slave number (0-3)
// @param data Byte to write
// @see MPU6050_RA_I2C_SLV0_DO
void Mpu6050::setSlaveOutputByte( u8 slave_idx, u8 data )
{
  if ( slave_idx > 3 )
    return;

  i2c.writeByte( device_address, MPU6050_RA_I2C_SLV0_DO + slave_idx, data );
}


// ================================================================================================== EXT_SENS_DATA_* registers

// Read single byte from external sensor data register.
// These registers store data read from external sensors by the Slave 0, 1, 2,
// and 3 on the auxiliary I2C interface. Data read by Slave 4 is stored in
// I2C_SLV4_DI (Register 53).
//
// External sensor data is written to these registers at the Sample Rate as
// defined in Register 25. This access rate can be reduced by using the Slave
// Delay Enable registers (Register 103).
//
// External sensor data registers, along with the gyroscope measurement
// registers, accelerometer measurement registers, and temperature measurement
// registers, are composed of two sets of registers: an internal register set
// and a user-facing read register set.
//
// The data within the external sensors' internal register set is always updated
// at the Sample Rate (or the reduced access rate) whenever the serial interface
// is idle. This guarantees that a burst read of sensor registers will read
// measurements from the same sampling instant. Note that if burst reads are not
// used, the user is responsible for ensuring a set of single byte reads
// correspond to a single sampling instant by checking the Data Ready interrupt.
//
// Data is placed in these external sensor data registers according to
// I2C_SLV0_CTRL, I2C_SLV1_CTRL, I2C_SLV2_CTRL, and I2C_SLV3_CTRL (Registers 39,
// 42, 45, and 48). When more than zero bytes are read (I2C_SLVx_LEN > 0) from
// an enabled slave (I2C_SLVx_EN = 1), the slave is read at the Sample Rate (as
// defined in Register 25) or delayed rate (if specified in Register 52 and
// 103). During each Sample cycle, slave reads are performed in order of Slave
// number. If all slaves are enabled with more than zero bytes to be read, the
// order will be Slave 0, followed by Slave 1, Slave 2, and Slave 3.
//
// Each enabled slave will have EXT_SENS_DATA registers associated with it by
// number of bytes read (I2C_SLVx_LEN) in order of slave number, starting from
// EXT_SENS_DATA_00. Note that this means enabling or disabling a slave may
// change the higher numbered slaves' associated registers. Furthermore, if
// fewer total bytes are being read from the external sensors as a result of
// such a change, then the data remaining in the registers which no longer have
// an associated slave device (i.e. high numbered registers) will remain in
// these previously allocated registers unless reset.
//
// If the sum of the read lengths of all SLVx transactions exceed the number of
// available EXT_SENS_DATA registers, the excess bytes will be dropped. There
// are 24 EXT_SENS_DATA registers and hence the total read lengths between all
// the slaves cannot be greater than 24 or some bytes will be lost.
//
// Note: Slave 4's behavior is distinct from that of Slaves 0-3. For further
// information regarding the characteristics of Slave 4, please refer to
// Registers 49 to 53.
//
// EXAMPLE:
// Suppose that Slave 0 is enabled with 4 bytes to be read (I2C_SLV0_EN = 1 and
// I2C_SLV0_LEN = 4) while Slave 1 is enabled with 2 bytes to be read so that
// I2C_SLV1_EN = 1 and I2C_SLV1_LEN = 2. In such a situation, EXT_SENS_DATA _00
// through _03 will be associated with Slave 0, while EXT_SENS_DATA _04 and 05
// will be associated with Slave 1. If Slave 2 is enabled as well, registers
// starting from EXT_SENS_DATA_06 will be allocated to Slave 2.
//
// If Slave 2 is disabled while Slave 3 is enabled in this same situation, then
// registers starting from EXT_SENS_DATA_06 will be allocated to Slave 3
// instead.
//
// REGISTER ALLOCATION FOR DYNAMIC DISABLE VS. NORMAL DISABLE:
// If a slave is disabled at any time, the space initially allocated to the
// slave in the EXT_SENS_DATA register, will remain associated with that slave.
// This is to avoid dynamic adjustment of the register allocation.
//
// The allocation of the EXT_SENS_DATA registers is recomputed only when (1) all
// slaves are disabled, or (2) the I2C_MST_RST bit is set (Register 106).
//
// This above is also true if one of the slaves gets NACKed and stops
// functioning.
//
// @param position Starting position (0-23)
// @return Byte read from register
u8 Mpu6050::getExternalSensorByte( u8 position )
{
  return i2c.readByteSimple( device_address, MPU6050_RA_EXT_SENS_DATA_00 + position );
}

// Read word (2 bytes) from external sensor data registers.
// @param position Starting position (0-21)
// @return Word read from register
// @see getExternalSensorByte()
u16 MPU6050_getExternalSensorWord( u8 position )
{
  i2c.readBytes( device_address, MPU6050_RA_EXT_SENS_DATA_00 + position, buffer, 2, 0 ); // TODO: uses readWordSimple
  return (((u16)buffer[0]) << 8) | buffer[1];
}

// Read double word (4 bytes) from external sensor data registers.
// @param position Starting position (0-20)
// @return Double word read from registers
// @see getExternalSensorByte()
u32 MPU6050_getExternalSensorU32( u8 position )
{
  i2c.readBytes( device_address, MPU6050_RA_EXT_SENS_DATA_00 + position, 4 );
  return (((u32)buffer[0]) << 24) | (((u32)buffer[1]) << 16) | (((u16)buffer[2]) << 8) | buffer[3]; // TODO: uses readU32Simple
}
*/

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

  return i2c.readByteSimple( device_address, MPU6050_RA_I2C_SLV0_ADDR + slave_idx * 3 );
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

  i2c.writeByte( device_address, MPU6050_RA_I2C_SLV0_ADDR + slave_idx * 3, address );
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

  return i2c.readByteSimple( device_address, MPU6050_RA_I2C_SLV0_REG + slave_idx * 3 );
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

  i2c.writeByte( device_address, MPU6050_RA_I2C_SLV0_REG + slave_idx * 3, reg );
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

  return i2c.readBitFromByte( device_address, MPU6050_RA_I2C_SLV0_CTRL + slave_idx * 3, MPU6050_I2C_SLV_EN_BIT );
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

  i2c.writeBitToByte( device_address, MPU6050_RA_I2C_SLV0_CTRL + slave_idx * 3, MPU6050_I2C_SLV_EN_BIT, enabled );
}

/*
// Get word pair byte-swapping enabled for the specified slave (0-3).
// When set to 1, this bit enables byte swapping. When byte swapping is enabled,
// the high and low bytes of a word pair are swapped. Please refer to
// I2C_SLV0_GRP for the pairing convention of the word pairs. When cleared to 0,
// bytes transferred to and from Slave 0 will be written to EXT_SENS_DATA
// registers in the order they were transferred.
//
// @param slave_idx Slave number (0-3)
// @return Current word pair byte-swapping enabled value for specified slave
// @see MPU6050_RA_I2C_SLV0_CTRL
bool Mpu6050::getSlaveWordByteSwap( u8 slave_idx )
{
  if ( slave_idx > 3 )
    return 0;

  return i2c.readBitFromByte( device_address, MPU6050_RA_I2C_SLV0_CTRL + slave_idx * 3, MPU6050_I2C_SLV_BYTE_SW_BIT );
}

// Set word pair byte-swapping enabled for the specified slave (0-3).
// @param slave_idx Slave number (0-3)
// @param enabled New word pair byte-swapping enabled value for specified slave
// @see getSlaveWordByteSwap()
// @see MPU6050_RA_I2C_SLV0_CTRL
void Mpu6050::setSlaveWordByteSwap( u8 slave_idx, bool enabled )
{
  if ( slave_idx > 3 )
    return;

  i2c.writeBitToByte( device_address, MPU6050_RA_I2C_SLV0_CTRL + slave_idx * 3, MPU6050_I2C_SLV_BYTE_SW_BIT, enabled );
}

// Get write mode for the specified slave (0-3).
// When set to 1, the transaction will read or write data only. When cleared to
// 0, the transaction will write a register address prior to reading or writing
// data. This should equal 0 when specifying the register address within the
// Slave device to/from which the ensuing data transaction will take place.
//
// @param slave_idx Slave number (0-3)
// @return Current write mode for specified slave (0 = register address + data, 1 = data only)
// @see MPU6050_RA_I2C_SLV0_CTRL
bool Mpu6050::getSlaveWriteMode( u8 slave_idx )
{
  if ( slave_idx > 3 )
    return 0;

  return i2c.readBitFromByte( device_address, MPU6050_RA_I2C_SLV0_CTRL + slave_idx * 3, MPU6050_I2C_SLV_REG_DIS_BIT );
}

// Set write mode for the specified slave (0-3).
// @param slave_idx Slave number (0-3)
// @param mode New write mode for specified slave (0 = register address + data, 1 = data only)
// @see getSlaveWriteMode()
// @see MPU6050_RA_I2C_SLV0_CTRL
void Mpu6050::setSlaveWriteMode( u8 slave_idx, bool mode )
{
  if ( slave_idx > 3 )
    return;

  i2c.writeBitToByte( device_address, MPU6050_RA_I2C_SLV0_CTRL + slave_idx * 3, MPU6050_I2C_SLV_REG_DIS_BIT, mode );
}

// Get word pair grouping order offset for the specified slave (0-3).
// This sets specifies the grouping order of word pairs received from registers.
// When cleared to 0, bytes from register addresses 0 and 1, 2 and 3, etc (even,
// then odd register addresses) are paired to form a word. When set to 1, bytes
// from register addresses are paired 1 and 2, 3 and 4, etc. (odd, then even
// register addresses) are paired to form a word.
//
// @param slave_idx Slave number (0-3)
// @return Current word pair grouping order offset for specified slave
// @see MPU6050_RA_I2C_SLV0_CTRL
bool Mpu6050::getSlaveWordGroupOffset( u8 slave_idx )
{
  if ( slave_idx > 3 )
    return 0;

  return i2c.readBitFromByte( device_address, MPU6050_RA_I2C_SLV0_CTRL + slave_idx * 3, MPU6050_I2C_SLV_GRP_BIT );
}

// Set word pair grouping order offset for the specified slave (0-3).
// @param slave_idx Slave number (0-3)
// @param enabled New word pair grouping order offset for specified slave
// @see getSlaveWordGroupOffset()
// @see MPU6050_RA_I2C_SLV0_CTRL
void Mpu6050::setSlaveWordGroupOffset( u8 slave_idx, bool enabled )
{
  if ( slave_idx > 3 )
    return;

  i2c.writeBitToByte( device_address, MPU6050_RA_I2C_SLV0_CTRL + slave_idx * 3, MPU6050_I2C_SLV_GRP_BIT, enabled );
}
*/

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

  return i2c.readBitsFromByte( device_address, MPU6050_RA_I2C_SLV0_CTRL + slave_idx * 3, MPU6050_I2C_SLV_LEN_BIT, MPU6050_I2C_SLV_LEN_LENGTH );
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

  i2c.writeBitsToByte( device_address, MPU6050_RA_I2C_SLV0_CTRL + slave_idx * 3, MPU6050_I2C_SLV_LEN_BIT, MPU6050_I2C_SLV_LEN_LENGTH, length );
}

/*
// ================================================================================================== I2C_SLV* registers (Slave 4)

// Get the I2C address of Slave 4.
// Note that Bit 7 (MSB) controls read/write mode. If Bit 7 is set, it's a read
// operation, and if it is cleared, then it's a write operation. The remaining
// bits (6-0) are the 7-bit device address of the slave device.
//
// @return Current address for Slave 4
// @see getSlaveAddress()
// @see MPU6050_RA_I2C_SLV4_ADDR
u8 Mpu6050::getSlave4Address()
{
  return i2c.readByteSimple( device_address, MPU6050_RA_I2C_SLV4_ADDR );
}

// Set the I2C address of Slave 4.
// @param address New address for Slave 4
// @see getSlave4Address()
// @see MPU6050_RA_I2C_SLV4_ADDR
void Mpu6050::setSlave4Address( u8 address )
{
  i2c.writeByte( device_address, MPU6050_RA_I2C_SLV4_ADDR, address );
}

// Get the active internal register for the Slave 4.
// Read/write operations for this slave will be done to whatever internal
// register address is stored in this MPU register.
//
// @return Current active register for Slave 4
// @see MPU6050_RA_I2C_SLV4_REG
u8 Mpu6050::getSlave4Register()
{
  return i2c.readByteSimple( device_address, MPU6050_RA_I2C_SLV4_REG );
}

// Set the active internal register for Slave 4.
// @param reg New active register for Slave 4
// @see getSlave4Register()
// @see MPU6050_RA_I2C_SLV4_REG
void Mpu6050::setSlave4Register( u8 reg )
{
  i2c.writeByte( device_address, MPU6050_RA_I2C_SLV4_REG, reg );
}

// Set new byte to write to Slave 4.
// This register stores the data to be written into the Slave 4. If I2C_SLV4_RW
// is set 1 (set to read), this register has no effect.
// @param data New byte to write to Slave 4
// @see MPU6050_RA_I2C_SLV4_DO
void Mpu6050::setSlave4OutputByte( u8 data )
{
  i2c.writeByte( device_address, MPU6050_RA_I2C_SLV4_DO, data );
}

// Get the enabled value for the Slave 4.
// When set to 1, this bit enables Slave 4 for data transfer operations. When
// cleared to 0, this bit disables Slave 4 from data transfer operations.
// @return Current enabled value for Slave 4
// @see MPU6050_RA_I2C_SLV4_CTRL
bool Mpu6050::getSlave4Enabled()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_I2C_SLV4_CTRL, MPU6050_I2C_SLV4_EN_BIT );
}

// Set the enabled value for Slave 4.
// @param enabled New enabled value for Slave 4
// @see getSlave4Enabled()
// @see MPU6050_RA_I2C_SLV4_CTRL
void Mpu6050::setSlave4Enabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_I2C_SLV4_CTRL, MPU6050_I2C_SLV4_EN_BIT, enabled );
}

// Get the enabled value for Slave 4 transaction interrupts.
// When set to 1, this bit enables the generation of an interrupt signal upon
// completion of a Slave 4 transaction. When cleared to 0, this bit disables the
// generation of an interrupt signal upon completion of a Slave 4 transaction.
// The interrupt status can be observed in Register 54.
//
// @return Current enabled value for Slave 4 transaction interrupts.
// @see MPU6050_RA_I2C_SLV4_CTRL
bool Mpu6050::getSlave4InterruptEnabled()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_I2C_SLV4_CTRL, MPU6050_I2C_SLV4_INT_EN_BIT );
}

// Set the enabled value for Slave 4 transaction interrupts.
// @param enabled New enabled value for Slave 4 transaction interrupts.
// @see getSlave4InterruptEnabled()
// @see MPU6050_RA_I2C_SLV4_CTRL
void Mpu6050::setSlave4InterruptEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_I2C_SLV4_CTRL, MPU6050_I2C_SLV4_INT_EN_BIT, enabled );
}

// Get write mode for Slave 4.
// When set to 1, the transaction will read or write data only. When cleared to
// 0, the transaction will write a register address prior to reading or writing
// data. This should equal 0 when specifying the register address within the
// Slave device to/from which the ensuing data transaction will take place.
//
// @return Current write mode for Slave 4 (0 = register address + data, 1 = data only)
// @see MPU6050_RA_I2C_SLV4_CTRL
bool Mpu6050::getSlave4WriteMode()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_I2C_SLV4_CTRL, MPU6050_I2C_SLV4_REG_DIS_BIT );
}

// Set write mode for the Slave 4.
// @param mode New write mode for Slave 4 (0 = register address + data, 1 = data only)
// @see getSlave4WriteMode()
// @see MPU6050_RA_I2C_SLV4_CTRL
void Mpu6050::setSlave4WriteMode( bool mode )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_I2C_SLV4_CTRL, MPU6050_I2C_SLV4_REG_DIS_BIT, mode );
}

// Get Slave 4 master delay value.
// This configures the reduced access rate of I2C slaves relative to the Sample
// Rate. When a slave's access rate is decreased relative to the Sample Rate,
// the slave is accessed every:
//
//     1 / (1 + I2C_MST_DLY) samples
//
// This base Sample Rate in turn is determined by SMPLRT_DIV (register 25) and
// DLPF_CFG (register 26). Whether a slave's access rate is reduced relative to
// the Sample Rate is determined by I2C_MST_DELAY_CTRL (register 103). For
// further information regarding the Sample Rate, please refer to register 25.
//
// @return Current Slave 4 master delay value
// @see MPU6050_RA_I2C_SLV4_CTRL
u8 Mpu6050::getSlave4MasterDelay()
{
  return i2c.readBitsFromByte( device_address, MPU6050_RA_I2C_SLV4_CTRL, MPU6050_I2C_SLV4_MST_DLY_BIT, MPU6050_I2C_SLV4_MST_DLY_LENGTH );
}

// Set Slave 4 master delay value.
// @param delay New Slave 4 master delay value
// @see getSlave4MasterDelay()
// @see MPU6050_RA_I2C_SLV4_CTRL
void Mpu6050::setSlave4MasterDelay( u8 delay )
{
  i2c.writeBitsToByte( device_address, MPU6050_RA_I2C_SLV4_CTRL, MPU6050_I2C_SLV4_MST_DLY_BIT, MPU6050_I2C_SLV4_MST_DLY_LENGTH, delay );
}

// Get last available byte read from Slave 4.
// This register stores the data read from Slave 4. This field is populated
// after a read transaction.
// @return Last available byte read from to Slave 4
// @see MPU6050_RA_I2C_SLV4_DI
u8 Mpu6050::getSlate4InputByte()
{
  return i2c.readByteSimple( device_address, MPU6050_RA_I2C_SLV4_DI );
}


// ================================================================================================== I2C_MST_STATUS register

// Get FSYNC interrupt status.
// This bit reflects the status of the FSYNC interrupt from an external device
// into the MPU-60X0. This is used as a way to pass an external interrupt
// through the MPU-60X0 to the host application processor. When set to 1, this
// bit will cause an interrupt if FSYNC_INT_EN is asserted in INT_PIN_CFG
// (Register 55).
// @return FSYNC interrupt status
// @see MPU6050_RA_I2C_MST_STATUS
bool Mpu6050::getPassthroughStatus()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_I2C_MST_STATUS, MPU6050_MST_PASS_THROUGH_BIT );
}

// Get Slave 4 transaction done status.
// Automatically sets to 1 when a Slave 4 transaction has completed. This
// triggers an interrupt if the I2C_MST_INT_EN bit in the INT_ENABLE register
// (Register 56) is asserted and if the SLV_4_DONE_INT bit is asserted in the
// I2C_SLV4_CTRL register (Register 52).
// @return Slave 4 transaction done status
// @see MPU6050_RA_I2C_MST_STATUS
bool Mpu6050::getSlave4IsDone()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_I2C_MST_STATUS, MPU6050_MST_I2C_SLV4_DONE_BIT );
}

// Get master arbitration lost status.
// This bit automatically sets to 1 when the I2C Master has lost arbitration of
// the auxiliary I2C bus (an error condition). This triggers an interrupt if the
// I2C_MST_INT_EN bit in the INT_ENABLE register (Register 56) is asserted.
// @return Master arbitration lost status
// @see MPU6050_RA_I2C_MST_STATUS
bool Mpu6050::getLostArbitration()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_I2C_MST_STATUS, MPU6050_MST_I2C_LOST_ARB_BIT );
}

// Get Slave 4 NACK status.
// This bit automatically sets to 1 when the I2C Master receives a NACK in a
// transaction with Slave 4. This triggers an interrupt if the I2C_MST_INT_EN
// bit in the INT_ENABLE register (Register 56) is asserted.
// @return Slave 4 NACK interrupt status
// @see MPU6050_RA_I2C_MST_STATUS
bool Mpu6050::getSlave4Nack()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_I2C_MST_STATUS, MPU6050_MST_I2C_SLV4_NACK_BIT );
}

// Get Slave 3 NACK status.
// This bit automatically sets to 1 when the I2C Master receives a NACK in a
// transaction with Slave 3. This triggers an interrupt if the I2C_MST_INT_EN
// bit in the INT_ENABLE register (Register 56) is asserted.
// @return Slave 3 NACK interrupt status
// @see MPU6050_RA_I2C_MST_STATUS
bool Mpu6050::getSlave3Nack()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_I2C_MST_STATUS, MPU6050_MST_I2C_SLV3_NACK_BIT );
}

// Get Slave 2 NACK status.
// This bit automatically sets to 1 when the I2C Master receives a NACK in a
// transaction with Slave 2. This triggers an interrupt if the I2C_MST_INT_EN
// bit in the INT_ENABLE register (Register 56) is asserted.
// @return Slave 2 NACK interrupt status
// @see MPU6050_RA_I2C_MST_STATUS
bool Mpu6050::getSlave2Nack()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_I2C_MST_STATUS, MPU6050_MST_I2C_SLV2_NACK_BIT );
}

// Get Slave 1 NACK status.
// This bit automatically sets to 1 when the I2C Master receives a NACK in a
// transaction with Slave 1. This triggers an interrupt if the I2C_MST_INT_EN
// bit in the INT_ENABLE register (Register 56) is asserted.
// @return Slave 1 NACK interrupt status
// @see MPU6050_RA_I2C_MST_STATUS
bool Mpu6050::getSlave1Nack()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_I2C_MST_STATUS, MPU6050_MST_I2C_SLV1_NACK_BIT );
}

// Get Slave 0 NACK status.
// This bit automatically sets to 1 when the I2C Master receives a NACK in a
// transaction with Slave 0. This triggers an interrupt if the I2C_MST_INT_EN
// bit in the INT_ENABLE register (Register 56) is asserted.
// @return Slave 0 NACK interrupt status
// @see MPU6050_RA_I2C_MST_STATUS
bool Mpu6050::getSlave0Nack()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_I2C_MST_STATUS, MPU6050_MST_I2C_SLV0_NACK_BIT );
}


// ================================================================================================== I2C_MST_DELAY_CTRL register

// Get external data shadow delay enabled status.
// This register is used to specify the timing of external sensor data shadowing.
// When DELAY_ES_SHADOW is set to 1, shadowing of external sensor data is delayed until all data has been received.
// @return Current external data shadow delay enabled status.
// @see MPU6050_RA_I2C_MST_DELAY_CTRL
// @see MPU6050_DELAYCTRL_DELAY_ES_SHADOW_BIT
bool Mpu6050::getExternalShadowDelayEnabled()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_I2C_MST_DELAY_CTRL, MPU6050_DELAYCTRL_DELAY_ES_SHADOW_BIT );
}

// Set external data shadow delay enabled status.
// @param enabled New external data shadow delay enabled status.
// @see getExternalShadowDelayEnabled()
// @see MPU6050_RA_I2C_MST_DELAY_CTRL
// @see MPU6050_DELAYCTRL_DELAY_ES_SHADOW_BIT
void Mpu6050::setExternalShadowDelayEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_I2C_MST_DELAY_CTRL, MPU6050_DELAYCTRL_DELAY_ES_SHADOW_BIT, enabled );
}

// Get slave delay enabled status.
// When a particular slave delay is enabled, the rate of access for the that
// slave device is reduced. When a slave's access rate is decreased relative to
// the Sample Rate, the slave is accessed every:
//
//     1 / (1 + I2C_MST_DLY) Samples
//
// This base Sample Rate in turn is determined by SMPLRT_DIV (register  * 25)
// and DLPF_CFG (register 26).
//
// For further information regarding I2C_MST_DLY, please refer to register 52.
// For further information regarding the Sample Rate, please refer to register 25.
//
// @param slave_idx Slave number (0-4)
// @return Current slave delay enabled status.
// @see MPU6050_RA_I2C_MST_DELAY_CTRL
// @see MPU6050_DELAYCTRL_I2C_SLV0_DLY_EN_BIT
bool Mpu6050::getSlaveDelayEnabled( u8 slave_idx )
{
  // MPU6050_DELAYCTRL_I2C_SLV4_DLY_EN_BIT is 4, SLV3 is 3, etc.
  if ( slave_idx > 4 )
    return 0;

  return i2c.readBitFromByte( device_address, MPU6050_RA_I2C_MST_DELAY_CTRL, slave_idx );
}

// Set slave delay enabled status.
// @param slave_idx Slave number (0-4)
// @param enabled New slave delay enabled status.
// @see MPU6050_RA_I2C_MST_DELAY_CTRL
// @see MPU6050_DELAYCTRL_I2C_SLV0_DLY_EN_BIT
void Mpu6050::setSlaveDelayEnabled( u8 slave_idx, bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_I2C_MST_DELAY_CTRL, slave_idx, enabled );
}
*/

#endif // USE_MPU6050
