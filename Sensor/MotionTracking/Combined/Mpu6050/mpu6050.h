#pragma once

// Parts of this driver (register access, the undocumented DMP registers) are derived from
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
  u8   getFullScaleAccelRange();
  void setFullScaleAccelRange( u8 range );

  u8   getDigitalHighPassFilterMode();
  void setDigitalHighPassFilterMode( u8 mode );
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
  bool getWaitForExternalSensorEnabled();
  void setWaitForExternalSensorEnabled( bool enabled );
  u8 getMasterClockSpeed();
  void setMasterClockSpeed(u8 speed);


  // I2C_SLV* registers (Slave 0-3)
  u8    getSlaveAddress ( u8 slave_idx );
  void  setSlaveAddress ( u8 slave_idx, u8 address );
  u8    getSlaveRegister( u8 slave_idx );
  void  setSlaveRegister( u8 slave_idx, u8 reg );
  bool  getSlaveEnabled ( u8 slave_idx );
  void  setSlaveEnabled ( u8 slave_idx, bool enabled );
  u8 getSlaveDataLength( u8 slave_idx );
  void setSlaveDataLength( u8 slave_idx, u8 length );
  bool getI2CBypassEnabled();
  void setI2CBypassEnabled( bool enabled );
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
  // SIGNAL_PATH_RESET register
  void resetAllSignalPath();
  void resetGyroscopePath();
  void resetAccelerometerPath();
  void resetTemperaturePath();
  // USER_CTRL register
  bool getFIFOEnabled();
  void setFIFOEnabled( bool enabled );

  bool getI2CMasterModeEnabled();
  void setI2CMasterModeEnabled( bool enabled );
  void resetI2CMaster();
  void resetSensors();

  // PWR_MGMT_1 register
  void reset();
  bool getSleepEnabled();
  void setSleepEnabled( bool enabled );

  u8 getClockSource();
  void setClockSource( u8 source );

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
  // USER_CTRL register (DMP functions)
  bool getDMPEnabled();
  void setDMPEnabled( bool enabled );
  void resetDMP();

private:
  void setMyDefaults_PWR_MGMT_1();

#ifdef USE_HMC5883
  void initSlaveCompass();
#endif

  void logAll( char const * title );
};

#endif // USE_MPU6050
