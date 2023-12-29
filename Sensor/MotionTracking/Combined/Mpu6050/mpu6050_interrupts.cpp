#include "mpu6050.h"
#include "mpu6050_consts.h"


#ifdef USE_MPU6050

/*
// ================================================================================================== INT_PIN_CFG register

// Get interrupt logic level mode.
// Will be set 0 for active-high, 1 for active-low.
// @return Current interrupt mode (0=active-high, 1=active-low)
// @see MPU6050_RA_INT_PIN_CFG
// @see MPU6050_INTCFG_INT_LEVEL_BIT
bool Mpu6050::getInterruptMode()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_INT_PIN_CFG, MPU6050_INTCFG_INT_LEVEL_BIT, buffer, 0 );
  return buffer[0];
}

// Set interrupt logic level mode.
// @param mode New interrupt mode (0=active-high, 1=active-low)
// @see getInterruptMode()
// @see MPU6050_RA_INT_PIN_CFG
// @see MPU6050_INTCFG_INT_LEVEL_BIT
void Mpu6050::setInterruptMode( bool mode )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_INT_PIN_CFG, MPU6050_INTCFG_INT_LEVEL_BIT, mode );
}

// Get interrupt drive mode.
// Will be set 0 for push-pull, 1 for open-drain.
// @return Current interrupt drive mode (0=push-pull, 1=open-drain)
// @see MPU6050_RA_INT_PIN_CFG
// @see MPU6050_INTCFG_INT_OPEN_BIT
bool Mpu6050::getInterruptDrive()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_INT_PIN_CFG, MPU6050_INTCFG_INT_OPEN_BIT, buffer, 0 );
  return buffer[0];
}

// Set interrupt drive mode.
// @param drive New interrupt drive mode (0=push-pull, 1=open-drain)
// @see getInterruptDrive()
// @see MPU6050_RA_INT_PIN_CFG
// @see MPU6050_INTCFG_INT_OPEN_BIT
void Mpu6050::setInterruptDrive( bool drive )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_INT_PIN_CFG, MPU6050_INTCFG_INT_OPEN_BIT, drive );
}

// Get interrupt latch mode.
// Will be set 0 for 50us-pulse, 1 for latch-until-int-cleared.
// @return Current latch mode (0=50us-pulse, 1=latch-until-int-cleared)
// @see MPU6050_RA_INT_PIN_CFG
// @see MPU6050_INTCFG_LATCH_INT_EN_BIT
bool Mpu6050::getInterruptLatch()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_INT_PIN_CFG, MPU6050_INTCFG_LATCH_INT_EN_BIT, buffer, 0 );
  return buffer[0];
}

// Set interrupt latch mode.
// @param latch New latch mode (0=50us-pulse, 1=latch-until-int-cleared)
// @see getInterruptLatch()
// @see MPU6050_RA_INT_PIN_CFG
// @see MPU6050_INTCFG_LATCH_INT_EN_BIT
void Mpu6050::setInterruptLatch( bool latch )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_INT_PIN_CFG, MPU6050_INTCFG_LATCH_INT_EN_BIT, latch );
}

// Get interrupt latch clear mode.
// Will be set 0 for status-read-only, 1 for any-register-read.
// @return Current latch clear mode (0=status-read-only, 1=any-register-read)
// @see MPU6050_RA_INT_PIN_CFG
// @see MPU6050_INTCFG_INT_RD_CLEAR_BIT
bool Mpu6050::getInterruptLatchClear()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_INT_PIN_CFG, MPU6050_INTCFG_INT_RD_CLEAR_BIT, buffer, 0 );
  return buffer[0];
}

// Set interrupt latch clear mode.
// @param clear New latch clear mode (0=status-read-only, 1=any-register-read)
// @see getInterruptLatchClear()
// @see MPU6050_RA_INT_PIN_CFG
// @see MPU6050_INTCFG_INT_RD_CLEAR_BIT
void Mpu6050::setInterruptLatchClear( bool clear )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_INT_PIN_CFG, MPU6050_INTCFG_INT_RD_CLEAR_BIT, clear );
}

// Get FSYNC interrupt logic level mode.
// @return Current FSYNC interrupt mode (0=active-high, 1=active-low)
// @see getFSyncInterruptMode()
// @see MPU6050_RA_INT_PIN_CFG
// @see MPU6050_INTCFG_FSYNC_INT_LEVEL_BIT
bool Mpu6050::getFSyncInterruptLevel()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_INT_PIN_CFG, MPU6050_INTCFG_FSYNC_INT_LEVEL_BIT, buffer, 0 );
  return buffer[0];
}

// Set FSYNC interrupt logic level mode.
// @param mode New FSYNC interrupt mode (0=active-high, 1=active-low)
// @see getFSyncInterruptMode()
// @see MPU6050_RA_INT_PIN_CFG
// @see MPU6050_INTCFG_FSYNC_INT_LEVEL_BIT
void Mpu6050::setFSyncInterruptLevel( bool level )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_INT_PIN_CFG, MPU6050_INTCFG_FSYNC_INT_LEVEL_BIT, level );
}

// Get FSYNC pin interrupt enabled setting.
// Will be set 0 for disabled, 1 for enabled.
// @return Current interrupt enabled setting
// @see MPU6050_RA_INT_PIN_CFG
// @see MPU6050_INTCFG_FSYNC_INT_EN_BIT
bool Mpu6050::getFSyncInterruptEnabled()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_INT_PIN_CFG, MPU6050_INTCFG_FSYNC_INT_EN_BIT, buffer, 0 );
  return buffer[0];
}

// Set FSYNC pin interrupt enabled setting.
// @param enabled New FSYNC pin interrupt enabled setting
// @see getFSyncInterruptEnabled()
// @see MPU6050_RA_INT_PIN_CFG
// @see MPU6050_INTCFG_FSYNC_INT_EN_BIT
void Mpu6050::setFSyncInterruptEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_INT_PIN_CFG, MPU6050_INTCFG_FSYNC_INT_EN_BIT, enabled );
}


// ================================================================================================== INT_ENABLE register

// Get full interrupt enabled status.
// Full register byte for all interrupts, for quick reading. Each bit will be
// set 0 for disabled, 1 for enabled.
// @return Current interrupt enabled status
// @see MPU6050_RA_INT_ENABLE
// @see MPU6050_INTERRUPT_FF_BIT
u8 Mpu6050::getIntEnabled()
{
  i2c.readByte(device_address, MPU6050_RA_INT_ENABLE, buffer, 0 );
  return buffer[0];
}

// Set full interrupt enabled status.
// Full register byte for all interrupts, for quick reading. Each bit should be
// set 0 for disabled, 1 for enabled.
// @param enabled New interrupt enabled status
// @see getIntFreefallEnabled()
// @see MPU6050_RA_INT_ENABLE
// @see MPU6050_INTERRUPT_FF_BIT
void Mpu6050::setIntEnabled( u8 enabled )
{
  i2c.writeByte( device_address, MPU6050_RA_INT_ENABLE, enabled );
}

// Get Free Fall interrupt enabled status.
// Will be set 0 for disabled, 1 for enabled.
// @return Current interrupt enabled status
// @see MPU6050_RA_INT_ENABLE
// @see MPU6050_INTERRUPT_FF_BIT
bool Mpu6050::getIntFreefallEnabled()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_INT_ENABLE, MPU6050_INTERRUPT_FF_BIT, buffer, 0 );
  return buffer[0];
}

// Set Free Fall interrupt enabled status.
// @param enabled New interrupt enabled status
// @see getIntFreefallEnabled()
// @see MPU6050_RA_INT_ENABLE
// @see MPU6050_INTERRUPT_FF_BIT
void Mpu6050::setIntFreefallEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_INT_ENABLE, MPU6050_INTERRUPT_FF_BIT, enabled );
}

// Get Motion Detection interrupt enabled status.
// Will be set 0 for disabled, 1 for enabled.
// @return Current interrupt enabled status
// @see MPU6050_RA_INT_ENABLE
// @see MPU6050_INTERRUPT_MOT_BIT
bool Mpu6050::getIntMotionEnabled()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_INT_ENABLE, MPU6050_INTERRUPT_MOT_BIT, buffer, 0 );
  return buffer[0];
}

// Set Motion Detection interrupt enabled status.
// @param enabled New interrupt enabled status
// @see getIntMotionEnabled()
// @see MPU6050_RA_INT_ENABLE
// @see MPU6050_INTERRUPT_MOT_BIT
void Mpu6050::setIntMotionEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_INT_ENABLE, MPU6050_INTERRUPT_MOT_BIT, enabled );
}

// Get Zero Motion Detection interrupt enabled status.
// Will be set 0 for disabled, 1 for enabled.
// @return Current interrupt enabled status
// @see MPU6050_RA_INT_ENABLE
// @see MPU6050_INTERRUPT_ZMOT_BIT
bool Mpu6050::getIntZeroMotionEnabled()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_INT_ENABLE, MPU6050_INTERRUPT_ZMOT_BIT, buffer, 0 );
  return buffer[0];
}

// Set Zero Motion Detection interrupt enabled status.
// @param enabled New interrupt enabled status
// @see getIntZeroMotionEnabled()
// @see MPU6050_RA_INT_ENABLE
// @see MPU6050_INTERRUPT_ZMOT_BIT
void Mpu6050::setIntZeroMotionEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_INT_ENABLE, MPU6050_INTERRUPT_ZMOT_BIT, enabled );
}

// Get FIFO MPU6050_buffer Overflow interrupt enabled status.
// Will be set 0 for disabled, 1 for enabled.
// @return Current interrupt enabled status
// @see MPU6050_RA_INT_ENABLE
// @see MPU6050_INTERRUPT_FIFO_OFLOW_BIT
bool Mpu6050::getIntFIFOBufferOverflowEnabled()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_INT_ENABLE, MPU6050_INTERRUPT_FIFO_OFLOW_BIT, buffer, 0 );
  return buffer[0];
}

// Set FIFO MPU6050_buffer Overflow interrupt enabled status.
// @param enabled New interrupt enabled status
// @see getIntFIFOBufferOverflowEnabled()
// @see MPU6050_RA_INT_ENABLE
// @see MPU6050_INTERRUPT_FIFO_OFLOW_BIT
void Mpu6050::setIntFIFOBufferOverflowEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_INT_ENABLE, MPU6050_INTERRUPT_FIFO_OFLOW_BIT, enabled );
}

// Get I2C Master interrupt enabled status.
// This enables any of the I2C Master interrupt sources to generate an
// interrupt. Will be set 0 for disabled, 1 for enabled.
// @return Current interrupt enabled status
// @see MPU6050_RA_INT_ENABLE
// @see MPU6050_INTERRUPT_I2C_MST_INT_BIT
bool Mpu6050::getIntI2CMasterEnabled()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_INT_ENABLE, MPU6050_INTERRUPT_I2C_MST_INT_BIT, buffer, 0 );
  return buffer[0];
}

// Set I2C Master interrupt enabled status.
// @param enabled New interrupt enabled status
// @see getIntI2CMasterEnabled()
// @see MPU6050_RA_INT_ENABLE
// @see MPU6050_INTERRUPT_I2C_MST_INT_BIT
void Mpu6050::setIntI2CMasterEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_INT_ENABLE, MPU6050_INTERRUPT_I2C_MST_INT_BIT, enabled );
}

// Get Data Ready interrupt enabled setting.
// This event occurs each time a write operation to all of the sensor registers
// has been completed. Will be set 0 for disabled, 1 for enabled.
// @return Current interrupt enabled status
// @see MPU6050_RA_INT_ENABLE
// @see MPU6050_INTERRUPT_DATA_RDY_BIT
bool Mpu6050::getIntDataReadyEnabled()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_INT_ENABLE, MPU6050_INTERRUPT_DATA_RDY_BIT, buffer, 0 );
  return buffer[0];
}

// Set Data Ready interrupt enabled status.
// @param enabled New interrupt enabled status
// @see getIntDataReadyEnabled()
// @see MPU6050_RA_INT_CFG
// @see MPU6050_INTERRUPT_DATA_RDY_BIT
void Mpu6050::setIntDataReadyEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_INT_ENABLE, MPU6050_INTERRUPT_DATA_RDY_BIT, enabled );
}


// ================================================================================================== INT_STATUS register

// Get full set of interrupt status bits.
// These bits clear to 0 after the register has been read. Very useful
// for getting multiple INT statuses, since each single bit read clears
// all of them because it has to read the whole byte.
// @return Current interrupt status
// @see MPU6050_RA_INT_STATUS
u8 Mpu6050::getIntStatus()
{
  i2c.readByte(device_address, MPU6050_RA_INT_STATUS, buffer, 0 );
  return buffer[0];
}

// Get Free Fall interrupt status.
// This bit automatically sets to 1 when a Free Fall interrupt has been
// generated. The bit clears to 0 after the register has been read.
// @return Current interrupt status
// @see MPU6050_RA_INT_STATUS
// @see MPU6050_INTERRUPT_FF_BIT
bool Mpu6050::getIntFreefallStatus()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_INT_STATUS, MPU6050_INTERRUPT_FF_BIT, buffer, 0 );
  return buffer[0];
}

// Get Motion Detection interrupt status.
// This bit automatically sets to 1 when a Motion Detection interrupt has been
// generated. The bit clears to 0 after the register has been read.
// @return Current interrupt status
// @see MPU6050_RA_INT_STATUS
// @see MPU6050_INTERRUPT_MOT_BIT
bool Mpu6050::getIntMotionStatus()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_INT_STATUS, MPU6050_INTERRUPT_MOT_BIT, buffer, 0 );
  return buffer[0];
}

// Get Zero Motion Detection interrupt status.
// This bit automatically sets to 1 when a Zero Motion Detection interrupt has
// been generated. The bit clears to 0 after the register has been read.
// @return Current interrupt status
// @see MPU6050_RA_INT_STATUS
// @see MPU6050_INTERRUPT_ZMOT_BIT
bool Mpu6050::getIntZeroMotionStatus()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_INT_STATUS, MPU6050_INTERRUPT_ZMOT_BIT, buffer, 0 );
  return buffer[0];
}

// Get FIFO MPU6050_buffer Overflow interrupt status.
// This bit automatically sets to 1 when a Free Fall interrupt has been
// generated. The bit clears to 0 after the register has been read.
// @return Current interrupt status
// @see MPU6050_RA_INT_STATUS
// @see MPU6050_INTERRUPT_FIFO_OFLOW_BIT
bool Mpu6050::getIntFIFOBufferOverflowStatus()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_INT_STATUS, MPU6050_INTERRUPT_FIFO_OFLOW_BIT, buffer, 0 );
  return buffer[0];
}

// Get I2C Master interrupt status.
// This bit automatically sets to 1 when an I2C Master interrupt has been
// generated. For a list of I2C Master interrupts, please refer to Register 54.
// The bit clears to 0 after the register has been read.
// @return Current interrupt status
// @see MPU6050_RA_INT_STATUS
// @see MPU6050_INTERRUPT_I2C_MST_INT_BIT
bool Mpu6050::getIntI2CMasterStatus()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_INT_STATUS, MPU6050_INTERRUPT_I2C_MST_INT_BIT, buffer, 0 );
  return buffer[0];
}

// Get Data Ready interrupt status.
// This bit automatically sets to 1 when a Data Ready interrupt has been
// generated. The bit clears to 0 after the register has been read.
// @return Current interrupt status
// @see MPU6050_RA_INT_STATUS
// @see MPU6050_INTERRUPT_DATA_RDY_BIT
bool Mpu6050::getIntDataReadyStatus()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_INT_STATUS, MPU6050_INTERRUPT_DATA_RDY_BIT, buffer, 0 );
  return buffer[0];
}
*/

#endif // USE_MPU6050
