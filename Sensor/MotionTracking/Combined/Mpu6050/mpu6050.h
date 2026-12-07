#pragma once

// Parts of this driver (register access, the undocumented DMP / memory functions) are derived from
// the MPU6050 class of the I2Cdev library, Copyright (c) 2012 Jeff Rowberg, MIT - see THIRD_PARTY_NOTICES.md

#include <zygo/core/types.h>
#include "Connection/MyI2c/my_i2c.h"
#include "Sensor/MotionTracking/Compass/Hmc5883/hmc5883.h"

using namespace zygo;


#ifdef USE_MPU6050

class Mpu6050
{
private:
  MyI2c i2c;
#ifdef USE_HMC5883
  Hmc5883 * slave_compass;
#endif

  u8 buffer[22];

  bool is_valid;

  i16 ax_calibration_addon;
  i16 ay_calibration_addon;
  i16 az_calibration_addon;

  i16 gx_calibration_addon;
  i16 gy_calibration_addon;
  i16 gz_calibration_addon;

  //
  float accel_coeff;
  float gyro_coeff;

public:
  Mpu6050(
      I2C_HandleTypeDef * i2c_hal,
#ifdef USE_HMC5883
      Hmc5883 * slave_compass,
#endif

      i16 ax_calibration_addon,
      i16 ay_calibration_addon,
      i16 az_calibration_addon,

      i16 gx_calibration_addon,
      i16 gy_calibration_addon,
      i16 gz_calibration_addon
      );

  // note: DMP code memory blocks defined at end of header file
  void init();
  bool testConnection();
  bool isValid() const { return is_valid; }
  void calibrateGyroAndAccel( i16 iterations_count );

  //
  inline float accelCoeff() const { return accel_coeff; }
  inline float gyroCoeff () const { return gyro_coeff; }

  // SMPLRT_DIV register
  u8 getRate();
  void setRate( u8 rate );

  // CONFIG register
  u8   getExternalFrameSync();
  void setExternalFrameSync( u8 sync );

  u8   getDigitalLowPassFilterMode();
  void setDigitalLowPassFilterMode( u8 mode );

  // GYRO_CONFIG register
  u8 getFullScaleGyroRange();
  void setFullScaleGyroRange( u8 range );
/*
  // ACCEL_CONFIG register
  bool getAccelXSelfTest();
  void setAccelXSelfTest( bool enabled );
  bool getAccelYSelfTest();
  void setAccelYSelfTest( bool enabled );
  bool getAccelZSelfTest();
  void setAccelZSelfTest( bool enabled );
*/
  u8   getFullScaleAccelRange();
  void setFullScaleAccelRange( u8 range );

  u8   getDigitalHighPassFilterMode();
  void setDigitalHighPassFilterMode( u8 mode );
/*
  // FF_THR register
  u8 getFreefallDetectionThreshold();
  void setFreefallDetectionThreshold(u8 threshold);

  // FF_DUR register
  u8 getFreefallDetectionDuration();
  void setFreefallDetectionDuration(u8 duration);

  // MOT_THR register
  u8 getMotionDetectionThreshold();
  void setMotionDetectionThreshold(u8 threshold);

  // MOT_DUR register
  u8 getMotionDetectionDuration();
  void setMotionDetectionDuration(u8 duration);

  // ZRMOT_THR register
  u8 getZeroMotionDetectionThreshold();
  void setZeroMotionDetectionThreshold(u8 threshold);

  // ZRMOT_DUR register
  u8 getZeroMotionDetectionDuration();
  void setZeroMotionDetectionDuration(u8 duration);
*/
  // FIFO_EN register
  bool getTempFIFOEnabled();
  void setTempFIFOEnabled( bool enabled );

  bool getXGyroFIFOEnabled();
  void setXGyroFIFOEnabled( bool enabled );

  bool getYGyroFIFOEnabled();
  void setYGyroFIFOEnabled( bool enabled );

  bool getZGyroFIFOEnabled();
  void setZGyroFIFOEnabled( bool enabled );

  bool getAccelFIFOEnabled();
  void setAccelFIFOEnabled( bool enabled );

  bool getSlave2FIFOEnabled();
  void setSlave2FIFOEnabled( bool enabled );

  bool getSlave1FIFOEnabled();
  void setSlave1FIFOEnabled( bool enabled );

  bool getSlave0FIFOEnabled();
  void setSlave0FIFOEnabled( bool enabled );

  bool getSlave3FIFOEnabled();
  void setSlave3FIFOEnabled( bool enabled );
/*
  // I2C_MST_CTRL register
  bool getMultiMasterEnabled();
  void setMultiMasterEnabled( bool enabled );
*/
  bool getWaitForExternalSensorEnabled();
  void setWaitForExternalSensorEnabled( bool enabled );
/*
  bool getSlaveReadWriteTransitionEnabled();
  void setSlaveReadWriteTransitionEnabled( bool enabled );
*/
  u8 getMasterClockSpeed();
  void setMasterClockSpeed(u8 speed);


  // I2C_SLV* registers (Slave 0-3)
  u8    getSlaveAddress ( u8 slave_idx );
  void  setSlaveAddress ( u8 slave_idx, u8 address );
  u8    getSlaveRegister( u8 slave_idx );
  void  setSlaveRegister( u8 slave_idx, u8 reg );
  bool  getSlaveEnabled ( u8 slave_idx );
  void  setSlaveEnabled ( u8 slave_idx, bool enabled );
/*
  bool getSlaveWordByteSwap( u8 slave_idx );
  void setSlaveWordByteSwap( u8 slave_idx, bool enabled );
  bool getSlaveWriteMode( u8 slave_idx );
  void setSlaveWriteMode( u8 slave_idx, bool mode );
  bool getSlaveWordGroupOffset( u8 slave_idx );
  void setSlaveWordGroupOffset( u8 slave_idx, bool enabled );
*/
  u8 getSlaveDataLength( u8 slave_idx );
  void setSlaveDataLength( u8 slave_idx, u8 length );
/*
  // I2C_SLV* registers (Slave 4)
  u8 getSlave4Address();
  void setSlave4Address( u8 address );
  u8 getSlave4Register();
  void setSlave4Register( u8 reg );
  void setSlave4OutputByte( u8 data );
  bool getSlave4Enabled();
  void setSlave4Enabled( bool enabled );
  bool getSlave4InterruptEnabled();
  void setSlave4InterruptEnabled( bool enabled );
  bool getSlave4WriteMode();
  void setSlave4WriteMode( bool mode );
  u8 getSlave4MasterDelay();
  void setSlave4MasterDelay( u8 delay );
  u8 getSlate4InputByte();

  // I2C_MST_STATUS register
  bool getPassthroughStatus();
  bool getSlave4IsDone();
  bool getLostArbitration();
  bool getSlave4Nack();
  bool getSlave3Nack();
  bool getSlave2Nack();
  bool getSlave1Nack();
  bool getSlave0Nack();

  // INT_PIN_CFG register
  bool getInterruptMode();
  void setInterruptMode( bool mode );
  bool getInterruptDrive();
  void setInterruptDrive( bool drive );
  bool getInterruptLatch();
  void setInterruptLatch( bool latch );
  bool getInterruptLatchClear();
  void setInterruptLatchClear( bool clear );
  bool getFSyncInterruptLevel();
  void setFSyncInterruptLevel( bool level );
  bool getFSyncInterruptEnabled();
  void setFSyncInterruptEnabled( bool enabled );
*/
  bool getI2CBypassEnabled();
  void setI2CBypassEnabled( bool enabled );
/*
  bool getClockOutputEnabled();
  void setClockOutputEnabled( bool enabled );

  // INT_ENABLE register
  u8 getIntEnabled();
  void setIntEnabled(u8 enabled);
  bool getIntFreefallEnabled();
  void setIntFreefallEnabled( bool enabled );
  bool getIntMotionEnabled();
  void setIntMotionEnabled( bool enabled );
  bool getIntZeroMotionEnabled();
  void setIntZeroMotionEnabled( bool enabled );
  bool getIntFIFOBufferOverflowEnabled();
  void setIntFIFOBufferOverflowEnabled( bool enabled );
  bool getIntI2CMasterEnabled();
  void setIntI2CMasterEnabled( bool enabled );
  bool getIntDataReadyEnabled();
  void setIntDataReadyEnabled( bool enabled );

  // INT_STATUS register
  u8 getIntStatus();
  bool getIntFreefallStatus();
  bool getIntMotionStatus();
  bool getIntZeroMotionStatus();
  bool getIntFIFOBufferOverflowStatus();
  bool getIntI2CMasterStatus();
  bool getIntDataReadyStatus();
*/
  // ACCEL_*OUT_* registers
  void getMotion9( i16 &ax, i16 &ay, i16 &az,  i16 &gx, i16 &gy, i16 &gz,  i16 &mx, i16 &my, i16 &mz,  i16 &tm );
  void getMotion6( i16 &ax, i16 &ay, i16 &az,  i16 &gx, i16 &gy, i16 &gz,  i16 &tm );
  void getAcceleration( i16 &ax, i16 &ay, i16 &az );

  i16 getAccelerationX();
  i16 getAccelerationY();
  i16 getAccelerationZ();

  // TEMP_OUT_* registers
  i16 getTemperature();

  // GYRO_*OUT_* registers
  void getRotationSpeed( i16 &gx, i16 &gy, i16 &gz );
  i16 getRotationSpeedX();
  i16 getRotationSpeedY();
  i16 getRotationSpeedZ();
/*
  // EXT_SENS_DATA_* registers
  u8  getExternalSensorByte( u8 position );
  u16 getExternalSensorWord( u8 position );
  u32 getExternalSensorU32 ( u8 position );

  // MOT_DETECT_STATUS register
  u8 getMotionStatus();
  bool getXNegMotionDetected();
  bool getXPosMotionDetected();
  bool getYNegMotionDetected();
  bool getYPosMotionDetected();
  bool getZNegMotionDetected();
  bool getZPosMotionDetected();
  bool getZeroMotionDetected();

  // I2C_SLV*_DO register
  void setSlaveOutputByte( u8 slave_idx, u8 data);

  // I2C_MST_DELAY_CTRL register
  bool getExternalShadowDelayEnabled();
  void setExternalShadowDelayEnabled( bool enabled );
  bool getSlaveDelayEnabled( u8 slave_idx );
  void setSlaveDelayEnabled( u8 slave_idx, bool enabled );
*/
  // SIGNAL_PATH_RESET register
  void resetAllSignalPath();
  void resetGyroscopePath();
  void resetAccelerometerPath();
  void resetTemperaturePath();
/*
  // MOT_DETECT_CTRL register
  u8 getAccelerometerPowerOnDelay();
  void setAccelerometerPowerOnDelay(u8 delay);
  u8 getFreefallDetectionCounterDecrement();
  void setFreefallDetectionCounterDecrement(u8 decrement);
  u8 getMotionDetectionCounterDecrement();
  void setMotionDetectionCounterDecrement(u8 decrement);
*/
  // USER_CTRL register
  bool getFIFOEnabled();
  void setFIFOEnabled( bool enabled );

  bool getI2CMasterModeEnabled();
  void setI2CMasterModeEnabled( bool enabled );
/*
  void switchSPIEnabled( bool enabled );
  void resetFIFO();
*/
  void resetI2CMaster();
  void resetSensors();

  // PWR_MGMT_1 register
  void reset();
  bool getSleepEnabled();
  void setSleepEnabled( bool enabled );

/*
  bool getWakeCycleEnabled();
  void setWakeCycleEnabled( bool enabled );
  bool getTempSensorEnabled();
  void setTempSensorEnabled( bool enabled );
*/
  u8 getClockSource();
  void setClockSource( u8 source );
/*
  // PWR_MGMT_2 register
  u8 getWakeFrequency();
  void setWakeFrequency( u8 frequency );
  bool getStandbyXAccelEnabled();
  void setStandbyXAccelEnabled( bool enabled );
  bool getStandbyYAccelEnabled();
  void setStandbyYAccelEnabled( bool enabled );
  bool getStandbyZAccelEnabled();
  void setStandbyZAccelEnabled( bool enabled );
  bool getStandbyXGyroEnabled();
  void setStandbyXGyroEnabled( bool enabled );
  bool getStandbyYGyroEnabled();
  void setStandbyYGyroEnabled( bool enabled );
  bool getStandbyZGyroEnabled();
  void setStandbyZGyroEnabled( bool enabled );

  // FIFO_COUNT_* registers
  u16 getFIFOCount();

  // FIFO_R_W register
  u8 getFIFOByte();
  void setFIFOByte ( u8  data );
  void getFIFOBytes( u8 *data, u8 length );
*/

  // WHO_AM_I register
  u8 getDeviceID();
  //void setDeviceID(u8 id);

  // ======== UNDOCUMENTED/DMP REGISTERS/METHODS ========

  // XG_OFFS_TC register
  u8 getOTPBankValid();
  void setOTPBankValid( bool enabled );

  i8 getXGyroOffsetTC();
  void setXGyroOffsetTC( i8 offset );

  // YG_OFFS_TC register
  i8 getYGyroOffsetTC();
  void setYGyroOffsetTC( i8 offset );

  // ZG_OFFS_TC register
  i8 getZGyroOffsetTC();
  void setZGyroOffsetTC( i8 offset );

  // X_FINE_GAIN register
  i8 getXFineGain();
  void setXFineGain( i8 gain );

  // Y_FINE_GAIN register
  i8 getYFineGain();
  void setYFineGain( i8 gain );

  // Z_FINE_GAIN register
  i8 getZFineGain();
  void setZFineGain( i8 gain );

  // *A_OFFS_* registers
  void getAccelOffsets( i16 &x_accel_offset, i16 &y_accel_offset, i16 &z_accel_offset );

  void setXAccelOffset( i16 offset );
  void setYAccelOffset( i16 offset );
  void setZAccelOffset( i16 offset );

  // XG_OFFS_USR* registers
  void getGyroOffsets( i16 &x_gyro_offset, i16 &y_gyro_offset, i16 &z_gyro_offset );

  void setXGyroOffset( i16 offset );
  void setYGyroOffset( i16 offset );
  void setZGyroOffset( i16 offset );
/*
  // INT_ENABLE register (DMP functions)
  bool getIntPLLReadyEnabled();
  void setIntPLLReadyEnabled( bool enabled );
  bool getIntDMPEnabled();
  void setIntDMPEnabled( bool enabled );

  // DMP_INT_STATUS
  bool getDMPInt5Status();
  bool getDMPInt4Status();
  bool getDMPInt3Status();
  bool getDMPInt2Status();
  bool getDMPInt1Status();
  bool getDMPInt0Status();

  // INT_STATUS register (DMP functions)
  bool getIntPLLReadyStatus();
  bool getIntDMPStatus();
*/
  // USER_CTRL register (DMP functions)
  bool getDMPEnabled();
  void setDMPEnabled( bool enabled );
  void resetDMP();
/*
  // BANK_SEL register
  void setMemoryBank( u8 bank, bool prefetch_enabled, bool user_bank );

  // MEM_START_ADDR register
  void setMemoryStartAddress( u8 address );

  // MEM_R_W register
  u8 readMemoryByte();
  void writeMemoryByte( u8 data );
  void readMemoryBlock( u8 *data, u16 data_sz, u8 bank, u8 address );
  bool writeMemoryBlock( u8 const *data, u16 data_sz, u8 bank, u8 address, bool verify, bool use_prog_mem );
  bool writeProgMemoryBlock( u8 const *data, u16 data_sz, u8 bank, u8 address, bool verify );

  bool writeDMPConfigurationSet( u8 const *data, u16 data_sz, bool use_prog_mem );
  bool writeProgDMPConfigurationSet( u8 const *data, u16 data_sz );

  // DMP_CFG_1 register
  u8 getDMPConfig1();
  void setDMPConfig1( u8 config );

  // DMP_CFG_2 register
  u8 getDMPConfig2();
  void setDMPConfig2( u8 config );
*/

private:
  void setMyDefaults_PWR_MGMT_1();

#ifdef USE_HMC5883
  void initSlaveCompass();
#endif

  void logAll( char const * title );
};

#endif // USE_MPU6050
