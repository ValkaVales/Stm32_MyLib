#include "mpu6050.h"
#include "mpu6050_consts.h"


#ifdef USE_MPU6050

/*
// ================================================================================================== MOT_DETECT_STATUS register

// Get full motion detection status register content (all bits).
// @return Motion detection status byte
// @see MPU6050_RA_MOT_DETECT_STATUS
u8 Mpu6050::getMotionStatus()
{
  i2c.readByte(device_address, MPU6050_RA_MOT_DETECT_STATUS, buffer, 0 );
  return buffer[0];
}

// Get X-axis negative motion detection interrupt status.
// @return Motion detection status
// @see MPU6050_RA_MOT_DETECT_STATUS
// @see MPU6050_MOTION_MOT_XNEG_BIT
bool Mpu6050::getXNegMotionDetected()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_MOT_DETECT_STATUS, MPU6050_MOTION_MOT_XNEG_BIT, buffer, 0 );
  return buffer[0];
}

// Get X-axis positive motion detection interrupt status.
// @return Motion detection status
// @see MPU6050_RA_MOT_DETECT_STATUS
// @see MPU6050_MOTION_MOT_XPOS_BIT
bool Mpu6050::getXPosMotionDetected()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_MOT_DETECT_STATUS, MPU6050_MOTION_MOT_XPOS_BIT, buffer, 0 );
  return buffer[0];
}

// Get Y-axis negative motion detection interrupt status.
// @return Motion detection status
// @see MPU6050_RA_MOT_DETECT_STATUS
// @see MPU6050_MOTION_MOT_YNEG_BIT
bool Mpu6050::getYNegMotionDetected()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_MOT_DETECT_STATUS, MPU6050_MOTION_MOT_YNEG_BIT, buffer, 0 );
  return buffer[0];
}

// Get Y-axis positive motion detection interrupt status.
// @return Motion detection status
// @see MPU6050_RA_MOT_DETECT_STATUS
// @see MPU6050_MOTION_MOT_YPOS_BIT
bool Mpu6050::getYPosMotionDetected()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_MOT_DETECT_STATUS, MPU6050_MOTION_MOT_YPOS_BIT, buffer, 0 );
  return buffer[0];
}

// Get Z-axis negative motion detection interrupt status.
// @return Motion detection status
// @see MPU6050_RA_MOT_DETECT_STATUS
// @see MPU6050_MOTION_MOT_ZNEG_BIT
bool Mpu6050::getZNegMotionDetected()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_MOT_DETECT_STATUS, MPU6050_MOTION_MOT_ZNEG_BIT, buffer, 0 );
  return buffer[0];
}

// Get Z-axis positive motion detection interrupt status.
// @return Motion detection status
// @see MPU6050_RA_MOT_DETECT_STATUS
// @see MPU6050_MOTION_MOT_ZPOS_BIT
bool Mpu6050::getZPosMotionDetected()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_MOT_DETECT_STATUS, MPU6050_MOTION_MOT_ZPOS_BIT, buffer, 0 );
  return buffer[0];
}

// Get zero motion detection interrupt status.
// @return Motion detection status
// @see MPU6050_RA_MOT_DETECT_STATUS
// @see MPU6050_MOTION_MOT_ZRMOT_BIT
bool Mpu6050::getZeroMotionDetected()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_MOT_DETECT_STATUS, MPU6050_MOTION_MOT_ZRMOT_BIT, buffer, 0 );
  return buffer[0];
}


// ================================================================================================== MOT_DETECT_CTRL register

// Get Free Fall detection counter decrement configuration.
// Detection is registered by the Free Fall detection module after accelerometer measurements meet their respective threshold conditions
// over a specified number of samples.
// When the threshold conditions are met, the corresponding detection counter increments by 1.
// The user may control the rate at which the detection counter decrements when the threshold condition is not met by configuring FF_COUNT.
// The decrement rate can be set according to the following table:
//
// <pre>
// FF_COUNT | Counter Decrement
// ---------+------------------
// 0        | Reset
// 1        | 1
// 2        | 2
// 3        | 4
// </pre>
//
// When FF_COUNT is configured to 0 (reset), any non-qualifying sample will
// reset the counter to 0. For further information on Free Fall detection,
// please refer to Registers 29 to 32.
//
// @return Current decrement configuration
// @see MPU6050_RA_MOT_DETECT_CTRL
// @see MPU6050_DETECT_FF_COUNT_BIT
u8 Mpu6050::getFreefallDetectionCounterDecrement()
{
  return i2c.readBitsFromByte( device_address, MPU6050_RA_MOT_DETECT_CTRL, MPU6050_DETECT_FF_COUNT_BIT, MPU6050_DETECT_FF_COUNT_LENGTH );
}

// Set Free Fall detection counter decrement configuration.
// @param decrement New decrement configuration value
// @see getFreefallDetectionCounterDecrement()
// @see MPU6050_RA_MOT_DETECT_CTRL
// @see MPU6050_DETECT_FF_COUNT_BIT
void Mpu6050::setFreefallDetectionCounterDecrement( u8 decrement )
{
  i2c.writeBitsToByte( device_address, MPU6050_RA_MOT_DETECT_CTRL, MPU6050_DETECT_FF_COUNT_BIT, MPU6050_DETECT_FF_COUNT_LENGTH, decrement );
}

// Get Motion detection counter decrement configuration.
// Detection is registered by the Motion detection module after accelerometer
// measurements meet their respective threshold conditions over a specified
// number of samples. When the threshold conditions are met, the corresponding
// detection counter increments by 1. The user may control the rate at which the
// detection counter decrements when the threshold condition is not met by
// configuring MOT_COUNT. The decrement rate can be set according to the
// following table:
//
// <pre>
// MOT_COUNT | Counter Decrement
// ----------+------------------
// 0         | Reset
// 1         | 1
// 2         | 2
// 3         | 4
// </pre>
//
// When MOT_COUNT is configured to 0 (reset), any non-qualifying sample will
// reset the counter to 0. For further information on Motion detection,
// please refer to Registers 29 to 32.
//
u8 Mpu6050::getMotionDetectionCounterDecrement()
{
  return i2c.readBitsFromByte( device_address, MPU6050_RA_MOT_DETECT_CTRL, MPU6050_DETECT_MOT_COUNT_BIT, MPU6050_DETECT_MOT_COUNT_LENGTH );
}

// Set Motion detection counter decrement configuration.
// @param decrement New decrement configuration value
// @see getMotionDetectionCounterDecrement()
// @see MPU6050_RA_MOT_DETECT_CTRL
// @see MPU6050_DETECT_MOT_COUNT_BIT
void Mpu6050::setMotionDetectionCounterDecrement( u8 decrement )
{
  i2c.writeBitsToByte( device_address, MPU6050_RA_MOT_DETECT_CTRL, MPU6050_DETECT_MOT_COUNT_BIT, MPU6050_DETECT_MOT_COUNT_LENGTH, decrement );
}


// ================================================================================================== MOT_THR register

// Get motion detection event acceleration threshold.
// This register configures the detection threshold for Motion interrupt generation.
// The unit of MOT_THR is 1LSB = 2mg.
// Motion is detected when the absolute value of any of the accelerometer measurements exceeds this Motion detection threshold.
// This condition increments the Motion detection duration counter (Register 32).
// The Motion detection interrupt is triggered when the Motion Detection counter reaches the time count specified in MOT_DUR (Register 32).
//
// The Motion interrupt will indicate the axis and polarity of detected motion in MOT_DETECT_STATUS (Register 97).
//
// For more details on the Motion detection interrupt, see Section 8.3 of the MPU-6000/MPU-6050 Product Specification document
// as well as Registers 56 and 58 of this document.
//
// @return Current motion detection acceleration threshold value (LSB = 2mg)
// @see MPU6050_RA_MOT_THR
u8 Mpu6050::getMotionDetectionThreshold()
{
  i2c.readByte(device_address, MPU6050_RA_MOT_THR, buffer, 0 );
  return buffer[0];
}

// Set free-fall event acceleration threshold.
// @param threshold New motion detection acceleration threshold value (LSB = 2mg)
// @see getMotionDetectionThreshold()
// @see MPU6050_RA_MOT_THR
void Mpu6050::setMotionDetectionThreshold( u8 threshold )
{
  i2c.writeByte( device_address, MPU6050_RA_MOT_THR, threshold );
}

// ================================================================================================== MOT_DUR register

// Get motion detection event duration threshold.
// This register configures the duration counter threshold for Motion interrupt
// generation. The duration counter ticks at 1 kHz, therefore MOT_DUR has a unit
// of 1LSB = 1ms. The Motion detection duration counter increments when the
// absolute value of any of the accelerometer measurements exceeds the Motion
// detection threshold (Register 31). The Motion detection interrupt is
// triggered when the Motion detection counter reaches the time count specified
// in this register.
//
// For more details on the Motion detection interrupt, see Section 8.3 of the
// MPU-6000/MPU-6050 Product Specification document.
//
// @return Current motion detection duration threshold value (LSB = 1ms)
// @see MPU6050_RA_MOT_DUR
u8 Mpu6050::getMotionDetectionDuration()
{
  i2c.readByte(device_address, MPU6050_RA_MOT_DUR, buffer, 0 );
  return buffer[0];
}

// Set motion detection event duration threshold.
// @param duration New motion detection duration threshold value (LSB = 1ms)
// @see getMotionDetectionDuration()
// @see MPU6050_RA_MOT_DUR
void Mpu6050::setMotionDetectionDuration( u8 duration )
{
  i2c.writeByte( device_address, MPU6050_RA_MOT_DUR, duration );
}


// ================================================================================================== ZRMOT_THR register

// Get zero motion detection event acceleration threshold.
// This register configures the detection threshold for Zero Motion interrupt
// generation. The unit of ZRMOT_THR is 1LSB = 2mg. Zero Motion is detected when
// the absolute value of the accelerometer measurements for the 3 axes are each
// less than the detection threshold. This condition increments the Zero Motion
// duration counter (Register 34). The Zero Motion interrupt is triggered when
// the Zero Motion duration counter reaches the time count specified in
// ZRMOT_DUR (Register 34).
//
// Unlike Free Fall or Motion detection, Zero Motion detection triggers an
// interrupt both when Zero Motion is first detected and when Zero Motion is no
// longer detected.
//
// When a zero motion event is detected, a Zero Motion Status will be indicated
// in the MOT_DETECT_STATUS register (Register 97). When a motion-to-zero-motion
// condition is detected, the status bit is set to 1. When a zero-motion-to-
// motion condition is detected, the status bit is set to 0.
//
// For more details on the Zero Motion detection interrupt, see Section 8.4 of
// the MPU-6000/MPU-6050 Product Specification document as well as Registers 56
// and 58 of this document.
//
// @return Current zero motion detection acceleration threshold value (LSB = 2mg)
// @see MPU6050_RA_ZRMOT_THR
u8 Mpu6050::getZeroMotionDetectionThreshold()
{
  i2c.readByte(device_address, MPU6050_RA_ZRMOT_THR, buffer, 0 );
  return buffer[0];
}

// Set zero motion detection event acceleration threshold.
// @param threshold New zero motion detection acceleration threshold value (LSB = 2mg)
// @see getZeroMotionDetectionThreshold()
// @see MPU6050_RA_ZRMOT_THR
void Mpu6050::setZeroMotionDetectionThreshold( u8 threshold )
{
  i2c.writeByte( device_address, MPU6050_RA_ZRMOT_THR, threshold );
}

// ================================================================================================== ZRMOT_DUR register

// Get zero motion detection event duration threshold.
// This register configures the duration counter threshold for Zero Motion
// interrupt generation. The duration counter ticks at 16 Hz, therefore
// ZRMOT_DUR has a unit of 1 LSB = 64 ms. The Zero Motion duration counter
// increments while the absolute value of the accelerometer measurements are
// each less than the detection threshold (Register 33). The Zero Motion
// interrupt is triggered when the Zero Motion duration counter reaches the time
// count specified in this register.
//
// For more details on the Zero Motion detection interrupt, see Section 8.4 of
// the MPU-6000/MPU-6050 Product Specification document, as well as Registers 56
// and 58 of this document.
//
// @return Current zero motion detection duration threshold value (LSB = 64ms)
// @see MPU6050_RA_ZRMOT_DUR
u8 Mpu6050::getZeroMotionDetectionDuration()
{
  i2c.readByte(device_address, MPU6050_RA_ZRMOT_DUR, buffer, 0 );
  return buffer[0];
}

// Set zero motion detection event duration threshold.
// @param duration New zero motion detection duration threshold value (LSB = 1ms)
// @see getZeroMotionDetectionDuration()
// @see MPU6050_RA_ZRMOT_DUR
void Mpu6050::setZeroMotionDetectionDuration( u8 duration )
{
  i2c.writeByte( device_address, MPU6050_RA_ZRMOT_DUR, duration );
}


// ================================================================================================== FF_THR register

// Get free-fall event acceleration threshold.
// This register configures the detection threshold for Free Fall event
// detection. The unit of FF_THR is 1LSB = 2mg. Free Fall is detected when the
// absolute value of the accelerometer measurements for the three axes are each
// less than the detection threshold. This condition increments the Free Fall
// duration counter (Register 30). The Free Fall interrupt is triggered when the
// Free Fall duration counter reaches the time specified in FF_DUR.
//
// For more details on the Free Fall detection interrupt, see Section 8.2 of the
// MPU-6000/MPU-6050 Product Specification document as well as Registers 56 and
// 58 of this document.
//
// @return Current free-fall acceleration threshold value (LSB = 2mg)
// @see MPU6050_RA_FF_THR

u8 Mpu6050::getFreefallDetectionThreshold()
{
  i2c.readByte(device_address, MPU6050_RA_FF_THR, buffer, 0 );
  return buffer[0];
}
// Get free-fall event acceleration threshold.
// @param threshold New free-fall acceleration threshold value (LSB = 2mg)
// @see getFreefallDetectionThreshold()
// @see MPU6050_RA_FF_THR

void Mpu6050::setFreefallDetectionThreshold( u8 threshold )
{
  i2c.writeByte( device_address, MPU6050_RA_FF_THR, threshold );
}


// ================================================================================================== FF_DUR register

// Get free-fall event duration threshold.
// This register configures the duration counter threshold for Free Fall event
// detection. The duration counter ticks at 1kHz, therefore FF_DUR has a unit
// of 1 LSB = 1 ms.
//
// The Free Fall duration counter increments while the absolute value of the
// accelerometer measurements are each less than the detection threshold
// (Register 29). The Free Fall interrupt is triggered when the Free Fall
// duration counter reaches the time specified in this register.
//
// For more details on the Free Fall detection interrupt, see Section 8.2 of
// the MPU-6000/MPU-6050 Product Specification document as well as Registers 56
// and 58 of this document.
//
// @return Current free-fall duration threshold value (LSB = 1ms)
// @see MPU6050_RA_FF_DUR

u8 Mpu6050::getFreefallDetectionDuration()
{
  i2c.readByte(device_address, MPU6050_RA_FF_DUR, buffer, 0 );
  return buffer[0];
}
// Get free-fall event duration threshold.
// @param duration New free-fall duration threshold value (LSB = 1ms)
// @see getFreefallDetectionDuration()
// @see MPU6050_RA_FF_DUR

void Mpu6050::setFreefallDetectionDuration( u8 duration )
{
  i2c.writeByte( device_address, MPU6050_RA_FF_DUR, duration );
}
*/

#endif // USE_MPU6050
