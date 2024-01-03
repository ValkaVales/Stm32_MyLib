#include "mpu6050.h"
#include "mpu6050_consts.h"
#include "Connection/MyI2c/my_i2c.h"
#include "Common/common.h"
#include "Dbg/dbg.h"


#ifdef USE_MPU6050

Mpu6050::Mpu6050(
    I2C_HandleTypeDef * i2c_hal,

    i16 ax_calibration_addon,
    i16 ay_calibration_addon,
    i16 az_calibration_addon,

    i16 gx_calibration_addon,
    i16 gy_calibration_addon,
    i16 gz_calibration_addon
    )
  : i2c ( i2c_hal )
  , device_address ( MPU6050_ADDRESS_AD0_LOW << 1 )
  , is_valid ( false )

  , ax_calibration_addon ( ax_calibration_addon )
  , ay_calibration_addon ( ay_calibration_addon )
  , az_calibration_addon ( az_calibration_addon )

  , gx_calibration_addon ( gx_calibration_addon )
  , gy_calibration_addon ( gy_calibration_addon )
  , gz_calibration_addon ( gz_calibration_addon )
{
}


// Power on and prepare for general usage.
// This will activate the device and take it out of sleep mode (which must be done
// after start-up). This function also sets both the accelerometer and the gyroscope
// to their most sensitive settings, namely +/- 2g and +/- 250 degrees/sec, and sets
// the clock source to use the X Gyro for reference, which is slightly better than
// the default internal clock source.
void Mpu6050::init()
{
  if ( !is_valid )
    return;

  //logAll( "before reset" );

  reset();
  resetAllSignalPath();

  //logAll( "after reset" );

  setMyDefaults_PWR_MGMT_1(); // disable sleep, set clock source ZGYRO

  //setClockSource( MPU6050_CLOCK_PLL_XGYRO );
  setFullScaleGyroRange( MPU6050_GYRO_FS_1000 );
  setFullScaleAccelRange( MPU6050_ACCEL_FS_8 );

  //setSleepEnabled( false );
  //HAL_Delay( 100 );

  logAll( "after tuning" );

  //setDigitalLowPassFilterMode( MPU6050_DLPF_BW_188 );
  setDigitalLowPassFilterMode( MPU6050_DLPF_BW_256 );
  //HAL_Delay( 10 );
}

void Mpu6050::calibrateGyroAndAccel( i16 iterations_count )
{
  gx_calibration_addon = 0;
  gy_calibration_addon = 0;
  gz_calibration_addon = 0;

  ax_calibration_addon = 0;
  ay_calibration_addon = 0;
  az_calibration_addon = 0;

  i32 gxs = 0;
  i32 gys = 0;
  i32 gzs = 0;

  i32 axs = 0;
  i32 ays = 0;
  i32 azs = 0;

  //u8 dlpf = getDigitalLowPassFilterMode();
  //!!setDigitalLowPassFilterMode( MPU6050_DLPF_BW_5 );

  const i16 ACCEL_ADDON = 4096;

  for ( i16 i = 0; i < iterations_count; ++i )
  {
    i16 ax;
    i16 ay;
    i16 az;

    i16 gx;
    i16 gy;
    i16 gz;

    i16 tm;

    getMotion6( ax, ay, az,  gx, gy, gz,  tm );
    //getRotation( gx, gy, gz );

    gxs += gx;
    gys += gy;
    gzs += gz;

    axs += ax;
    ays += ay;
    azs += (az - ACCEL_ADDON);
  }

  gx_calibration_addon = gxs / iterations_count;
  gy_calibration_addon = gys / iterations_count;
  gz_calibration_addon = gzs / iterations_count;

  ax_calibration_addon = axs / iterations_count;
  ay_calibration_addon = ays / iterations_count;
  az_calibration_addon = azs / iterations_count;

  logg( "Mpu6050::calibrateGyroAndAccel()   gyro calibration addons: %d, %d, %d   acell calibration addons: %d, %d, %d   (%d, %d, %d)",
      gx_calibration_addon, gy_calibration_addon, gz_calibration_addon,
      ax_calibration_addon, ay_calibration_addon, az_calibration_addon,
      (ax_calibration_addon - ACCEL_ADDON), (ay_calibration_addon - ACCEL_ADDON), (az_calibration_addon - ACCEL_ADDON) );

  //!!setDigitalLowPassFilterMode( dlpf );
}

void Mpu6050::logAll( char const * title )
{
  logg( "\r\n----------------------------------------------------------------------------------- Mpu6050::logAll( %s )", title );

  // log all
  u8 rate = getRate();
  u8 gyro_range = getFullScaleGyroRange();
  u8 accel_range = getFullScaleAccelRange();
  u8 external_frame_sync = getExternalFrameSync();
  u8 otp_bank_valid = getOTPBankValid();
  logg( "rate %u   gyro_range %u   accel_range %u   external_frame_sync %u   otp_bank_valid %u", rate, gyro_range, accel_range, external_frame_sync, otp_bank_valid );


  u8 clock_speed = getMasterClockSpeed();
  bool dmp = getDMPEnabled();
  u8 high_pass_filter_mode  = getDigitalHighPassFilterMode();
  u8 low_pass_filter_mode   = getDigitalLowPassFilterMode();
  bool wait_for_external_sensor = getWaitForExternalSensorEnabled();
  logg( "clock_speed %u   dmp %s   high_pass_filter_mode %u   low_pass_filter_mode %u   wait_for_external_sensor %s", clock_speed, B2STR(dmp), high_pass_filter_mode, low_pass_filter_mode, B2STR(wait_for_external_sensor) );


  bool fifo_enabled = getFIFOEnabled();
  bool temp_fifo = getTempFIFOEnabled();
  bool xgyro_fifo = getXGyroFIFOEnabled();
  bool ygyro_fifo = getYGyroFIFOEnabled();
  bool zgyro_fifo = getZGyroFIFOEnabled();
  bool accel_fifo = getAccelFIFOEnabled();

  logg( "fifo_enabled %s   temp_fifo %s   xgyro_fifo %s   ygyro_fifo %s   zgyro_fifo %s   accel_fifo %s",
      B2STR(fifo_enabled), B2STR(temp_fifo), B2STR(xgyro_fifo), B2STR(ygyro_fifo), B2STR(zgyro_fifo), B2STR(accel_fifo) );

  // log all offsets
  i8 x_gyro_offset_tc = getXGyroOffsetTC();
  i8 y_gyro_offset_tc = getYGyroOffsetTC();
  i8 z_gyro_offset_tc = getZGyroOffsetTC();

  logg( "x_gyro_offset_tc %d   y_gyro_offset_tc %d   z_gyro_offset_tc %d", x_gyro_offset_tc, y_gyro_offset_tc, z_gyro_offset_tc );

  //
  i8 x_fine_gain = getXFineGain();
  i8 y_fine_gain = getYFineGain();
  i8 z_fine_gain = getZFineGain();

  logg( "x_fine_gain %d   y_fine_gain %d   z_fine_gain %d", x_fine_gain, y_fine_gain, z_fine_gain );

  //
  i16 x_accel_offset;
  i16 y_accel_offset;
  i16 z_accel_offset;

  getAccelOffsets( x_accel_offset, y_accel_offset, z_accel_offset );

  logg( "x_accel_offset %d   y_accel_offset %d   z_accel_offset %d", x_accel_offset, y_accel_offset, z_accel_offset );

  //
  i16 x_gyro_offset;
  i16 y_gyro_offset;
  i16 z_gyro_offset;

  getGyroOffsets( x_gyro_offset, y_gyro_offset, z_gyro_offset );

  logg( "x_gyro_offset %d   y_gyro_offset %d   z_gyro_offset %d", x_gyro_offset, y_gyro_offset, z_gyro_offset );
}

// Verify the I2C connection.
// Make sure the device is connected and responds as expected.
// @return True if connection is valid, false otherwise
bool Mpu6050::testConnection()
{
  is_valid = false;

  const u8 TRY_COUNT = 10;
  const u8 TRY_IDX_WHEN_RESET = 5;

  for ( u8 i = 0; i < TRY_COUNT; ++i )
  {
    u8 byte = getDeviceID();
    logg( "Mpu6050::testConnection()   byte %u", byte );

    if ( byte == 0x34 )
    {
      is_valid = true;
      return true;
    }

    if ( i == TRY_IDX_WHEN_RESET )
      reset();
  }

  return false;
}

// ================================================================================================== SMPLRT_DIV register

// Get gyroscope output rate divider.
// The sensor register output, FIFO output, DMP sampling, Motion detection, Zero Motion detection, and Free Fall detection are all based on the Sample Rate.
// The Sample Rate is generated by dividing the gyroscope output rate by
// SMPLRT_DIV:
//
// Sample Rate = Gyroscope Output Rate / (1 + SMPLRT_DIV)
//
// where Gyroscope Output Rate = 8kHz when the DigitalLowPassFilter is disabled (DLPF_CFG = 0 or
// 7), and 1kHz when the DigitalLowPassFilter is enabled (see Register 26).
//
// Note: The accelerometer output rate is 1kHz. This means that for a Sample Rate greater than 1kHz,
// the same accelerometer sample may be output to the FIFO, DMP, and sensor registers more than once.
//
// For a diagram of the gyroscope and accelerometer signal paths, see Section 8
// of the MPU-6000/MPU-6050 Product Specification document.
//
// @return Current sample rate
// @see MPU6050_RA_SMPLRT_DIV
u8 Mpu6050::getRate()
{
  return i2c.readByteSimple( device_address, MPU6050_RA_SMPLRT_DIV );
}

// Set gyroscope sample rate divider.
// @param rate New sample rate divider
// @see getRate()
// @see MPU6050_RA_SMPLRT_DIV
void Mpu6050::setRate( u8 rate )
{
  i2c.writeByte( device_address, MPU6050_RA_SMPLRT_DIV, rate );
}


// Get external FSYNC configuration.
// Configures the external Frame Synchronization (FSYNC) pin sampling.
// An external signal connected to the FSYNC pin can be sampled by configuring EXT_SYNC_SET.
// Signal changes to the FSYNC pin are latched so that short strobes may be captured.
// The latched FSYNC signal will be sampled at the Sampling Rate, as defined in register 25.
// After sampling, the latch will reset to the current FSYNC signal state.
//
// The sampled value will be reported in place of the least significant bit in a sensor data register determined by the value of EXT_SYNC_SET
// according to the following table.
//
// <pre>
// EXT_SYNC_SET | FSYNC Bit Location
// -------------+-------------------
// 0            | Input disabled
// 1            | TEMP_OUT_L[0]
// 2            | GYRO_XOUT_L[0]
// 3            | GYRO_YOUT_L[0]
// 4            | GYRO_ZOUT_L[0]
// 5            | ACCEL_XOUT_L[0]
// 6            | ACCEL_YOUT_L[0]
// 7            | ACCEL_ZOUT_L[0]
// </pre>
//
// @return FSYNC configuration value
u8 Mpu6050::getExternalFrameSync()
{
  return i2c.readBitsFromByte( device_address, MPU6050_RA_CONFIG, MPU6050_CFG_EXT_SYNC_SET_BIT, MPU6050_CFG_EXT_SYNC_SET_LENGTH );
}

// Set external FSYNC configuration.
// @see getExternalFrameSync()
// @see MPU6050_RA_CONFIG
// @param sync New FSYNC configuration value
void Mpu6050::setExternalFrameSync( u8 sync )
{
  i2c.writeBitsToByte( device_address, MPU6050_RA_CONFIG, MPU6050_CFG_EXT_SYNC_SET_BIT, MPU6050_CFG_EXT_SYNC_SET_LENGTH, sync );
}


// Get digital low-pass filter configuration.
// The DLPF_CFG parameter sets the digital low pass filter configuration.
// It also determines the internal sampling rate used by the device as shown in the table below.
//
// Note: The accelerometer output rate is 1kHz. This means that for a Sample Rate greater than 1kHz,
// the same accelerometer sample may be output to the FIFO, DMP, and sensor registers more than once.
//
// <pre>
//          |   ACCELEROMETER    |           GYROSCOPE
// DLPF_CFG | Bandwidth | Delay  | Bandwidth | Delay  | Sample Rate
// ---------+-----------+--------+-----------+--------+-------------
// 0        | 260Hz     | 0ms    | 256Hz     | 0.98ms | 8kHz
// 1        | 184Hz     | 2.0ms  | 188Hz     | 1.9ms  | 1kHz
// 2        | 94Hz      | 3.0ms  | 98Hz      | 2.8ms  | 1kHz
// 3        | 44Hz      | 4.9ms  | 42Hz      | 4.8ms  | 1kHz
// 4        | 21Hz      | 8.5ms  | 20Hz      | 8.3ms  | 1kHz
// 5        | 10Hz      | 13.8ms | 10Hz      | 13.4ms | 1kHz
// 6        | 5Hz       | 19.0ms | 5Hz       | 18.6ms | 1kHz
// 7        |   -- Reserved --   |   -- Reserved --   | Reserved
// </pre>
//
// @return DLFP configuration
// @see MPU6050_RA_CONFIG
// @see MPU6050_CFG_DLPF_CFG_BIT
// @see MPU6050_CFG_DLPF_CFG_LENGTH
u8 Mpu6050::getDigitalLowPassFilterMode()
{
  return i2c.readBitsFromByte( device_address, MPU6050_RA_CONFIG, MPU6050_CFG_DLPF_CFG_BIT, MPU6050_CFG_DLPF_CFG_LENGTH );
}

void Mpu6050::setDigitalLowPassFilterMode( u8 mode )
{
  i2c.writeBitsToByte( device_address, MPU6050_RA_CONFIG, MPU6050_CFG_DLPF_CFG_BIT, MPU6050_CFG_DLPF_CFG_LENGTH, mode );
}

// ================================================================================================== GYRO_CONFIG register

// Set full-scale gyroscope range.
// The FS_SEL parameter allows setting the full-scale range of the gyro sensors,
// as described in the table below.
//
// <pre>
// 0 = +/- 250 degrees/sec
// 1 = +/- 500 degrees/sec
// 2 = +/- 1000 degrees/sec
// 3 = +/- 2000 degrees/sec
// </pre>
//
// @return Current full-scale gyroscope range setting
// @see MPU6050_GYRO_FS_250
// @see MPU6050_RA_GYRO_CONFIG
// @see MPU6050_GCONFIG_FS_SEL_BIT
// @see MPU6050_GCONFIG_FS_SEL_LENGTH
u8 Mpu6050::getFullScaleGyroRange()
{
  return i2c.readBitsFromByte( device_address, MPU6050_RA_GYRO_CONFIG, MPU6050_GCONFIG_FS_SEL_BIT, MPU6050_GCONFIG_FS_SEL_LENGTH );
}


// Set full-scale gyroscope range.
// @param range New full-scale gyroscope range value
// @see getFullScaleRange()
// @see MPU6050_GYRO_FS_250
// @see MPU6050_RA_GYRO_CONFIG
// @see MPU6050_GCONFIG_FS_SEL_BIT
// @see MPU6050_GCONFIG_FS_SEL_LENGTH
void Mpu6050::setFullScaleGyroRange( u8 range )
{
  //i2c.writeBitsToByte( device_address, MPU6050_RA_GYRO_CONFIG, MPU6050_GCONFIG_FS_SEL_BIT, MPU6050_GCONFIG_FS_SEL_LENGTH, range );
  i2c.writeByte( device_address, MPU6050_RA_GYRO_CONFIG, range << 3 );
  u8 byte = i2c.readByteSimple( device_address, MPU6050_RA_GYRO_CONFIG );
  logg( "setFullScaleGyroRange( range %u )   byte %u", range, byte );
}

/*
// ================================================================================================== ACCEL_CONFIG register

// Get self-test enabled setting for accelerometer X axis.
// @return Self-test enabled value
// @see MPU6050_RA_ACCEL_CONFIG
bool Mpu6050::getAccelXSelfTest()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_ACCEL_CONFIG, MPU6050_ACONFIG_XA_ST_BIT, buffer, 0 );
  return buffer[0];
}
// Get self-test enabled setting for accelerometer X axis.
// @param enabled Self-test enabled value
// @see MPU6050_RA_ACCEL_CONFIG

void Mpu6050::setAccelXSelfTest( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_ACCEL_CONFIG, MPU6050_ACONFIG_XA_ST_BIT, enabled );
}
// Get self-test enabled value for accelerometer Y axis.
// @return Self-test enabled value
// @see MPU6050_RA_ACCEL_CONFIG

bool Mpu6050::getAccelYSelfTest()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_ACCEL_CONFIG, MPU6050_ACONFIG_YA_ST_BIT, buffer, 0 );
  return buffer[0];
}
// Get self-test enabled value for accelerometer Y axis.
// @param enabled Self-test enabled value
// @see MPU6050_RA_ACCEL_CONFIG

void Mpu6050::setAccelYSelfTest( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_ACCEL_CONFIG, MPU6050_ACONFIG_YA_ST_BIT, enabled );
}
// Get self-test enabled value for accelerometer Z axis.
// @return Self-test enabled value
// @see MPU6050_RA_ACCEL_CONFIG

bool Mpu6050::getAccelZSelfTest()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_ACCEL_CONFIG, MPU6050_ACONFIG_ZA_ST_BIT, buffer, 0 );
  return buffer[0];
}
// Set self-test enabled value for accelerometer Z axis.
// @param enabled Self-test enabled value
// @see MPU6050_RA_ACCEL_CONFIG

void Mpu6050::setAccelZSelfTest( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_ACCEL_CONFIG, MPU6050_ACONFIG_ZA_ST_BIT, enabled );
}
// Get full-scale accelerometer range.
// The FS_SEL parameter allows setting the full-scale range of the accelerometer
// sensors, as described in the table below.
//
// <pre>
// 0 = +/- 2g
// 1 = +/- 4g
// 2 = +/- 8g
// 3 = +/- 16g
// </pre>
//
// @return Current full-scale accelerometer range setting
// @see MPU6050_ACCEL_FS_2
// @see MPU6050_RA_ACCEL_CONFIG
// @see MPU6050_ACONFIG_AFS_SEL_BIT
// @see MPU6050_ACONFIG_AFS_SEL_LENGTH
*/
u8 Mpu6050::getFullScaleAccelRange()
{
  return i2c.readBitsFromByte( device_address, MPU6050_RA_ACCEL_CONFIG, MPU6050_ACONFIG_AFS_SEL_BIT, MPU6050_ACONFIG_AFS_SEL_LENGTH );
}


// Set full-scale accelerometer range.
// @param range New full-scale accelerometer range setting
// @see getFullScaleAccelRange()
void Mpu6050::setFullScaleAccelRange( u8 range )
{
  //i2c.writeBitsToByte( device_address, MPU6050_RA_ACCEL_CONFIG, MPU6050_ACONFIG_AFS_SEL_BIT, MPU6050_ACONFIG_AFS_SEL_LENGTH, range );
  i2c.writeByte( device_address, MPU6050_RA_ACCEL_CONFIG, range << 3 );
  u8 byte = i2c.readByteSimple( device_address, MPU6050_RA_ACCEL_CONFIG );
  logg( "setFullScaleAccelRange( range %u )   byte %u", range, byte );
}


// Get the high-pass filter configuration.
// The DigitalHighPassFilter is a filter module in the path leading to motion detectors (Free Fall, Motion threshold, and Zero Motion).
// The high pass filter output is not available to the data registers (see Figure in Section 8 of the MPU-6000/MPU-6050 Product Specification document).
//
// The high pass filter has three modes:
//
// <pre>
//    Reset: The filter output settles to zero within one sample. This
//           effectively disables the high pass filter. This mode may be toggled
//           to quickly settle the filter.
//
//    On:    The high pass filter will pass signals above the cut off frequency.
//
//    Hold:  When triggered, the filter holds the present sample. The filter
//           output will be the difference between the input sample and the held
//           sample.
// </pre>
//
// <pre>
// ACCEL_HPF | Filter Mode | Cut-off Frequency
// ----------+-------------+------------------
// 0         | Reset       | None
// 1         | On          | 5Hz
// 2         | On          | 2.5Hz
// 3         | On          | 1.25Hz
// 4         | On          | 0.63Hz
// 7         | Hold        | None
// </pre>
//
// @return Current high-pass filter configuration
// @see MPU6050_DHPF_RESET
// @see MPU6050_RA_ACCEL_CONFIG
u8 Mpu6050::getDigitalHighPassFilterMode()
{
  return i2c.readBitsFromByte( device_address, MPU6050_RA_ACCEL_CONFIG, MPU6050_ACONFIG_ACCEL_HPF_BIT, MPU6050_ACONFIG_ACCEL_HPF_LENGTH );
}

// Set the high-pass filter configuration.
// @param bandwidth New high-pass filter configuration
// @see setDigitalHighPassFilterMode()
// @see MPU6050_DHPF_RESET
// @see MPU6050_RA_ACCEL_CONFIG
void Mpu6050::setDigitalHighPassFilterMode( u8 mode )
{
  i2c.writeBitsToByte( device_address, MPU6050_RA_ACCEL_CONFIG, MPU6050_ACONFIG_ACCEL_HPF_BIT, MPU6050_ACONFIG_ACCEL_HPF_LENGTH, mode );
}


// Get I2C master clock speed.
// I2C_MST_CLK is a 4 bit unsigned value which configures a divider on the
// MPU-60X0 internal 8MHz clock. It sets the I2C master clock speed according to
// the following table:
//
// <pre>
// I2C_MST_CLK | I2C Master Clock Speed | 8MHz Clock Divider
// ------------+------------------------+-------------------
// 0           | 348kHz                 | 23
// 1           | 333kHz                 | 24
// 2           | 320kHz                 | 25
// 3           | 308kHz                 | 26
// 4           | 296kHz                 | 27
// 5           | 286kHz                 | 28
// 6           | 276kHz                 | 29
// 7           | 267kHz                 | 30
// 8           | 258kHz                 | 31
// 9           | 500kHz                 | 16
// 10          | 471kHz                 | 17
// 11          | 444kHz                 | 18
// 12          | 421kHz                 | 19
// 13          | 400kHz                 | 20
// 14          | 381kHz                 | 21
// 15          | 364kHz                 | 22
// </pre>
//
// @return Current I2C master clock speed
// @see MPU6050_RA_I2C_MST_CTRL
u8 Mpu6050::getMasterClockSpeed()
{
  return i2c.readBitsFromByte( device_address, MPU6050_RA_I2C_MST_CTRL, MPU6050_I2C_MST_CLK_BIT, MPU6050_I2C_MST_CLK_LENGTH );
}
// Set I2C master clock speed.
// @reparam speed Current I2C master clock speed
// @see MPU6050_RA_I2C_MST_CTRL

void Mpu6050::setMasterClockSpeed( u8 speed )
{
  i2c.writeBitsToByte( device_address, MPU6050_RA_I2C_MST_CTRL, MPU6050_I2C_MST_CLK_BIT, MPU6050_I2C_MST_CLK_LENGTH, speed );
}


/*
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
  i2c.readBitFromByte( device_address, MPU6050_RA_INT_PIN_CFG, MPU6050_INTCFG_I2C_BYPASS_EN_BIT, buffer, 0 );
  return buffer[0];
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

// Get reference clock output enabled status.
// When this bit is equal to 1, a reference clock output is provided at the CLKOUT pin.
// When this bit is equal to 0, the clock output is disabled.
// For further information regarding CLKOUT, please refer to the MPU-60X0 Product Specification document.
// @return Current reference clock output enabled status
// @see MPU6050_RA_INT_PIN_CFG
// @see MPU6050_INTCFG_CLKOUT_EN_BIT
bool Mpu6050::getClockOutputEnabled()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_INT_PIN_CFG, MPU6050_INTCFG_CLKOUT_EN_BIT, buffer, 0 );
  return buffer[0];
}

// Set reference clock output enabled status.
// When this bit is equal to 1, a reference clock output is provided at the CLKOUT pin.
// When this bit is equal to 0, the clock output is disabled.
// For further information regarding CLKOUT, please refer to the MPU-60X0 Product Specification document.
// @param enabled New reference clock output enabled status
// @see MPU6050_RA_INT_PIN_CFG
// @see MPU6050_INTCFG_CLKOUT_EN_BIT
void Mpu6050::setClockOutputEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_INT_PIN_CFG, MPU6050_INTCFG_CLKOUT_EN_BIT, enabled );
}
*/


// ================================================================================================== ACCEL_*OUT_* registers
/*
// Get raw 9-axis motion sensor readings (accel/gyro/compass).
// FUNCTION NOT FULLY IMPLEMENTED YET.
// @param ax 16-bit signed integer container for accelerometer X-axis value
// @param ay 16-bit signed integer container for accelerometer Y-axis value
// @param az 16-bit signed integer container for accelerometer Z-axis value
// @param gx 16-bit signed integer container for gyroscope X-axis value
// @param gy 16-bit signed integer container for gyroscope Y-axis value
// @param gz 16-bit signed integer container for gyroscope Z-axis value
// @param mx 16-bit signed integer container for magnetometer X-axis value
// @param my 16-bit signed integer container for magnetometer Y-axis value
// @param mz 16-bit signed integer container for magnetometer Z-axis value
// @see getMotion6()
// @see getAcceleration()
// @see getRotation()
// @see MPU6050_RA_ACCEL_XOUT_H
void Mpu6050::getMotion9( i16 &ax, i16 &ay, i16 &az,  i16 &gx, i16 &gy, i16 &gz,  i16 &mx, i16 &my, i16 &mz,  i16 &tm )
{
  //getMotion6( ax, ay, az,  gx, gy, gz,  tm );

  i2c.readBytes( device_address, MPU6050_RA_ACCEL_XOUT_H, buffer, 22 );

  // accelerometer
  ax = (((i16)buffer[ 0]) << 8) | buffer[ 1]; // Big-endian -> Little endian
  ay = (((i16)buffer[ 2]) << 8) | buffer[ 3];
  az = (((i16)buffer[ 4]) << 8) | buffer[ 5];

  // temperature
  tm = (((i16)buffer[ 6]) << 8) | buffer[ 7];

  // gyroscope
  gx = (((i16)buffer[ 8]) << 8) | buffer[ 9];
  gy = (((i16)buffer[10]) << 8) | buffer[11];
  gz = (((i16)buffer[12]) << 8) | buffer[13];

  //buffer[14] is register 0x02 (ST1) of AK8975. Contains DRDY in BIT0

  // magnetometer
  mx = (((i16)buffer[16]) << 8) | buffer[15]; // equals register 0x03 (HXL) and 0x04 (HXH) of AK8975
  my = (((i16)buffer[18]) << 8) | buffer[17]; // equals register 0x05 (HYL) and 0x06 (HYH) of AK8975
  mz = (((i16)buffer[20]) << 8) | buffer[19]; // equals register 0x07 (HZL) and 0x08 (HZH) of AK8975

  //buffer[21] is register 0x09 (ST2) of AK8975. Contains Data Error (DERR) in BIT2 and Sensor Overflow (HOFL) in BIT3
}
*/
// Get raw 6-axis motion sensor readings (accel/gyro).
// Retrieves all currently available motion sensor values.
// @param ax 16-bit signed integer container for accelerometer X-axis value
// @param ay 16-bit signed integer container for accelerometer Y-axis value
// @param az 16-bit signed integer container for accelerometer Z-axis value
// @param gx 16-bit signed integer container for gyroscope X-axis value
// @param gy 16-bit signed integer container for gyroscope Y-axis value
// @param gz 16-bit signed integer container for gyroscope Z-axis value
// @see getAcceleration()
// @see getRotation()
// @see MPU6050_RA_ACCEL_XOUT_H
void Mpu6050::getMotion6( i16 &ax, i16 &ay, i16 &az,  i16 &gx, i16 &gy, i16 &gz,  i16 &tm )
{
  if ( !is_valid )
    return;

/*  i2c.readWords( device_address, MPU6050_RA_ACCEL_XOUT_H, 7, (u16*)buffer );
  u16 * tmp = (i16*)buffer;
  ax = _TO_LITTLE_ENDIAN( tmp[0] );
  ay = _TO_LITTLE_ENDIAN( tmp[1] );
  az = _TO_LITTLE_ENDIAN( tmp[2] );

  gx = _TO_LITTLE_ENDIAN( tmp[3] );
  gy = _TO_LITTLE_ENDIAN( tmp[4] );
  gz = _TO_LITTLE_ENDIAN( tmp[5] );
*/
  i2c.readBytes( device_address, MPU6050_RA_ACCEL_XOUT_H, buffer, 14 );
  ax = (((i16)buffer[ 0]) << 8) | buffer[ 1]; // Big-endian -> Little endian
  ay = (((i16)buffer[ 2]) << 8) | buffer[ 3];
  az = (((i16)buffer[ 4]) << 8) | buffer[ 5];

  tm = (((i16)buffer[ 6]) << 8) | buffer[ 7];

  gx = (((i16)buffer[ 8]) << 8) | buffer[ 9];
  gy = (((i16)buffer[10]) << 8) | buffer[11];
  gz = (((i16)buffer[12]) << 8) | buffer[13];

  ax -= ax_calibration_addon;
  ay -= ay_calibration_addon;
  az -= az_calibration_addon;

  gx -= gx_calibration_addon;
  gy -= gy_calibration_addon;
  gz -= gz_calibration_addon;
}

// Get 3-axis accelerometer readings.
// These registers store the most recent accelerometer measurements.
// Accelerometer measurements are written to these registers at the Sample Rate
// as defined in Register 25.
//
// The accelerometer measurement registers, along with the temperature
// measurement registers, gyroscope measurement registers, and external sensor
// data registers, are composed of two sets of registers: an internal register
// set and a user-facing read register set.
//
// The data within the accelerometer sensors' internal register set is always
// updated at the Sample Rate. Meanwhile, the user-facing read register set
// duplicates the internal register set's data values whenever the serial
// interface is idle. This guarantees that a burst read of sensor registers will
// read measurements from the same sampling instant. Note that if burst reads
// are not used, the user is responsible for ensuring a set of single byte reads
// correspond to a single sampling instant by checking the Data Ready interrupt.
//
// Each 16-bit accelerometer measurement has a full scale defined in ACCEL_FS
// (Register 28). For each full scale setting, the accelerometers' sensitivity
// per LSB in ACCEL_xOUT is shown in the table below:
//
// <pre>
// AFS_SEL | Full Scale Range | LSB Sensitivity
// --------+------------------+----------------
// 0       | +/- 2g           | 8192 LSB/mg
// 1       | +/- 4g           | 4096 LSB/mg
// 2       | +/- 8g           | 2048 LSB/mg
// 3       | +/- 16g          | 1024 LSB/mg
// </pre>
//
// @param x 16-bit signed integer container for X-axis acceleration
// @param y 16-bit signed integer container for Y-axis acceleration
// @param z 16-bit signed integer container for Z-axis acceleration
// @see MPU6050_RA_GYRO_XOUT_H
void Mpu6050::getAcceleration( i16 &ax, i16 &ay, i16 &az )
{
  i2c.readBytes( device_address, MPU6050_RA_ACCEL_XOUT_H, buffer, 6 );
  ax = (((i16)buffer[0]) << 8) | buffer[1];
  ay = (((i16)buffer[2]) << 8) | buffer[3];
  az = (((i16)buffer[4]) << 8) | buffer[5];

  ax -= ax_calibration_addon;
  ay -= ay_calibration_addon;
  az -= az_calibration_addon;
}

// Get X-axis accelerometer reading.
// @return X-axis acceleration measurement in 16-bit 2's complement format
// @see getMotion6()
// @see MPU6050_RA_ACCEL_XOUT_H
i16 Mpu6050::getAccelerationX()
{
  // TODO: readWord
  i2c.readBytes( device_address, MPU6050_RA_ACCEL_XOUT_H, buffer, 2 );
  return (((i16)buffer[0]) << 8) | buffer[1]; // - ax_calibration_addon
}

// Get Y-axis accelerometer reading.
// @return Y-axis acceleration measurement in 16-bit 2's complement format
// @see getMotion6()
// @see MPU6050_RA_ACCEL_YOUT_H
i16 Mpu6050::getAccelerationY()
{
  // TODO: readWord
  i2c.readBytes( device_address, MPU6050_RA_ACCEL_YOUT_H, buffer, 2 );
  return (((i16)buffer[0]) << 8) | buffer[1]; // - ay_calibration_addon
}

// Get Z-axis accelerometer reading.
// @return Z-axis acceleration measurement in 16-bit 2's complement format
// @see getMotion6()
// @see MPU6050_RA_ACCEL_ZOUT_H
i16 Mpu6050::getAccelerationZ()
{
  // TODO: readWord
  i2c.readBytes( device_address, MPU6050_RA_ACCEL_ZOUT_H, buffer, 2 );
  return (((i16)buffer[0]) << 8) | buffer[1]; // - az_calibration_addon
}

// ================================================================================================== TEMP_OUT_* registers

// Get current internal temperature.
// @return Temperature reading in 16-bit 2's complement format
// @see MPU6050_RA_TEMP_OUT_H

i16 Mpu6050::getTemperature()
{
  // TODO: readWord
  i2c.readBytes( device_address, MPU6050_RA_TEMP_OUT_H, buffer, 2 );
  return (((i16)buffer[0]) << 8) | buffer[1];
}


// ================================================================================================== GYRO_*OUT_* registers

// Get 3-axis gyroscope readings.
// These gyroscope measurement registers, along with the accelerometer
// measurement registers, temperature measurement registers, and external sensor
// data registers, are composed of two sets of registers: an internal register
// set and a user-facing read register set.
// The data within the gyroscope sensors' internal register set is always
// updated at the Sample Rate. Meanwhile, the user-facing read register set
// duplicates the internal register set's data values whenever the serial
// interface is idle. This guarantees that a burst read of sensor registers will
// read measurements from the same sampling instant. Note that if burst reads
// are not used, the user is responsible for ensuring a set of single byte reads
// correspond to a single sampling instant by checking the Data Ready interrupt.
//
// Each 16-bit gyroscope measurement has a full scale defined in FS_SEL
// (Register 27). For each full scale setting, the gyroscopes' sensitivity per
// LSB in GYRO_xOUT is shown in the table below:
//
// <pre>
// FS_SEL | Full Scale Range   | LSB Sensitivity
// -------+--------------------+----------------
// 0      | +/- 250 degrees/s  | 131 LSB/deg/s
// 1      | +/- 500 degrees/s  | 65.5 LSB/deg/s
// 2      | +/- 1000 degrees/s | 32.8 LSB/deg/s
// 3      | +/- 2000 degrees/s | 16.4 LSB/deg/s
// </pre>
//
// @param x 16-bit signed integer container for X-axis rotation
// @param y 16-bit signed integer container for Y-axis rotation
// @param z 16-bit signed integer container for Z-axis rotation
// @see getMotion6()
// @see MPU6050_RA_GYRO_XOUT_H
void Mpu6050::getRotationSpeed( i16 &gx, i16 &gy, i16 &gz )
{
  i2c.readBytes( device_address, MPU6050_RA_GYRO_XOUT_H, buffer, 6 );
  gx = (((i16)buffer[0]) << 8) | buffer[1];
  gy = (((i16)buffer[2]) << 8) | buffer[3];
  gz = (((i16)buffer[4]) << 8) | buffer[5];

  gx -= gx_calibration_addon;
  gy -= gy_calibration_addon;
  gz -= gz_calibration_addon;
}

// Get X-axis gyroscope reading.
// @return X-axis rotation measurement in 16-bit 2's complement format
// @see getMotion6()
// @see MPU6050_RA_GYRO_XOUT_H
i16 Mpu6050::getRotationSpeedX()
{
  // TODO: readWord
  i2c.readBytes( device_address, MPU6050_RA_GYRO_XOUT_H, buffer, 2 );
  return (((i16)buffer[0]) << 8) | buffer[1]; // - gx_calibration_addon
}

// Get Y-axis gyroscope reading.
// @return Y-axis rotation measurement in 16-bit 2's complement format
// @see getMotion6()
// @see MPU6050_RA_GYRO_YOUT_H
i16 Mpu6050::getRotationSpeedY()
{
  // TODO: readWord
  i2c.readBytes( device_address, MPU6050_RA_GYRO_YOUT_H, buffer, 2 );
  return (((i16)buffer[0]) << 8) | buffer[1]; // - gy_calibration_addon
}

// Get Z-axis gyroscope reading.
// @return Z-axis rotation measurement in 16-bit 2's complement format
// @see getMotion6()
// @see MPU6050_RA_GYRO_ZOUT_H
i16 Mpu6050::getRotationSpeedZ()
{
  // TODO: readWord
  i2c.readBytes( device_address, MPU6050_RA_GYRO_ZOUT_H, buffer, 2 );
  return (((i16)buffer[0]) << 8) | buffer[1]; // - gz_calibration_addon
}



// ================================================================================================== SIGNAL_PATH_RESET register

void Mpu6050::resetAllSignalPath()
{
  i2c.writeByte( device_address, MPU6050_RA_SIGNAL_PATH_RESET, 0x07 );
  HAL_Delay( 100 );
}

// Reset gyroscope signal path.
// The reset will revert the signal path analog to digital converters and filters to their power up configurations.
// @see MPU6050_RA_SIGNAL_PATH_RESET
// @see MPU6050_PATHRESET_GYRO_RESET_BIT
void Mpu6050::resetGyroscopePath()
{
  i2c.writeBitToByte( device_address, MPU6050_RA_SIGNAL_PATH_RESET, MPU6050_PATHRESET_GYRO_RESET_BIT, true );
}

// Reset accelerometer signal path.
// The reset will revert the signal path analog to digital converters and
// filters to their power up configurations.
// @see MPU6050_RA_SIGNAL_PATH_RESET
// @see MPU6050_PATHRESET_ACCEL_RESET_BIT
void Mpu6050::resetAccelerometerPath()
{
  i2c.writeBitToByte( device_address, MPU6050_RA_SIGNAL_PATH_RESET, MPU6050_PATHRESET_ACCEL_RESET_BIT, true );
}

// Reset temperature sensor signal path.
// The reset will revert the signal path analog to digital converters and
// filters to their power up configurations.
// @see MPU6050_RA_SIGNAL_PATH_RESET
// @see MPU6050_PATHRESET_TEMP_RESET_BIT
void Mpu6050::resetTemperaturePath()
{
  i2c.writeBitToByte( device_address, MPU6050_RA_SIGNAL_PATH_RESET, MPU6050_PATHRESET_TEMP_RESET_BIT, true );
}

/*
// ================================================================================================== USER_CTRL register

// Switch from I2C to SPI mode (MPU-6000 only)
// If this is set, the primary SPI interface will be enabled in place of the
// disabled primary I2C interface.
void Mpu6050::switchSPIEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_USER_CTRL, MPU6050_USERCTRL_I2C_IF_DIS_BIT, enabled );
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
*/

// Reset all sensor registers and signal paths.
// When set to 1, this bit resets the signal paths for all sensors (gyroscopes, accelerometers, and temperature sensor).
// This operation will also clear the sensor registers.
// This bit automatically clears to 0 after the reset has been triggered.
//
// When resetting only the signal path (and not the sensor registers), please
// use Register 104, SIGNAL_PATH_RESET.
//
// @see MPU6050_RA_USER_CTRL
// @see MPU6050_USERCTRL_SIG_COND_RESET_BIT
void Mpu6050::resetSensors()
{
  i2c.writeBitToByte( device_address, MPU6050_RA_USER_CTRL, MPU6050_USERCTRL_SIG_COND_RESET_BIT, true );
}


// ================================================================================================== PWR_MGMT_1 register

// Trigger a full device reset.
// A small delay of ~50ms may be desirable after triggering a reset.
// @see MPU6050_RA_PWR_MGMT_1
// @see MPU6050_PWR1_DEVICE_RESET_BIT
void Mpu6050::reset()
{
  logg( "Mpu6050::reset()" );
  i2c.writeBitToByte( device_address, MPU6050_RA_PWR_MGMT_1, MPU6050_PWR1_DEVICE_RESET_BIT, true );
  HAL_Delay( 100 );
}

void Mpu6050::setMyDefaults_PWR_MGMT_1()
{
  //logg( "Mpu6050::setMyDefaults_PWR_MGMT_1()" );
  i2c.writeByte( device_address, MPU6050_RA_PWR_MGMT_1, MPU6050_CLOCK_PLL_ZGYRO );
  HAL_Delay( 10 );
}

// Get sleep mode status.
// Setting the SLEEP bit in the register puts the device into very low power sleep mode.
// In this mode, only the serial interface and internal registers remain active, allowing for a very low standby current.
// Clearing this bit puts the device back into normal mode.
// To save power, the individual standby selections for each of the gyros should be used if any gyro axis is not used by the application.
// @return Current sleep mode enabled status
// @see MPU6050_RA_PWR_MGMT_1
// @see MPU6050_PWR1_SLEEP_BIT
bool Mpu6050::getSleepEnabled()
{
  return i2c.readBitFromByte( device_address, MPU6050_RA_PWR_MGMT_1, MPU6050_PWR1_SLEEP_BIT );
}

// Set sleep mode status.
// @param enabled New sleep mode enabled status
// @see getSleepEnabled()
// @see MPU6050_RA_PWR_MGMT_1
// @see MPU6050_PWR1_SLEEP_BIT
void Mpu6050::setSleepEnabled( bool enabled )
{
  i2c.writeBitToByte( device_address, MPU6050_RA_PWR_MGMT_1, MPU6050_PWR1_SLEEP_BIT, enabled );
}

/*
// Get temperature sensor enabled status.
// Control the usage of the internal temperature sensor.
//
// Note: this register stores the *disabled* value, but for consistency with the rest of the code,
// the function is named and used with standard true/false values to indicate whether the sensor is enabled or disabled, respectively.
//
// @return Current temperature sensor enabled status
// @see MPU6050_RA_PWR_MGMT_1
// @see MPU6050_PWR1_TEMP_DIS_BIT
bool Mpu6050::getTempSensorEnabled()
{
  i2c.readBitFromByte( device_address, MPU6050_RA_PWR_MGMT_1, MPU6050_PWR1_TEMP_DIS_BIT, buffer, 0 );
  return buffer[0] == 0; // 1 is actually disabled here
}

// Set temperature sensor enabled status.
// Note: this register stores the *disabled* value, but for consistency with the rest of the code,
// the function is named and used with standard true/false values to indicate whether the sensor is enabled or disabled, respectively.
//
// @param enabled New temperature sensor enabled status
// @see getTempSensorEnabled()
// @see MPU6050_RA_PWR_MGMT_1
// @see MPU6050_PWR1_TEMP_DIS_BIT
void Mpu6050::setTempSensorEnabled( bool enabled )
{
  // 1 is actually disabled here
  i2c.writeBitToByte( device_address, MPU6050_RA_PWR_MGMT_1, MPU6050_PWR1_TEMP_DIS_BIT, !enabled );
}
*/

// Get clock source setting.
// @return Current clock source setting
// @see MPU6050_RA_PWR_MGMT_1
// @see MPU6050_PWR1_CLKSEL_BIT
// @see MPU6050_PWR1_CLKSEL_LENGTH
u8 Mpu6050::getClockSource()
{
  return i2c.readBitsFromByte( device_address, MPU6050_RA_PWR_MGMT_1, MPU6050_PWR1_CLKSEL_BIT, MPU6050_PWR1_CLKSEL_LENGTH );
}

// Set clock source setting.
// An internal 8MHz oscillator, gyroscope based clock, or external sources can
// be selected as the MPU-60X0 clock source. When the internal 8 MHz oscillator
// or an external source is chosen as the clock source, the MPU-60X0 can operate
// in low power modes with the gyroscopes disabled.
//
// Upon power up, the MPU-60X0 clock source defaults to the internal oscillator.
// However, it is highly recommended that the device be configured to use one of
// the gyroscopes (or an external clock source) as the clock reference for
// improved stability. The clock source can be selected according to the following table:
//
// <pre>
// CLK_SEL | Clock Source
// --------+--------------------------------------
// 0       | Internal oscillator
// 1       | PLL with X Gyro reference
// 2       | PLL with Y Gyro reference
// 3       | PLL with Z Gyro reference
// 4       | PLL with external 32.768kHz reference
// 5       | PLL with external 19.2MHz reference
// 6       | Reserved
// 7       | Stops the clock and keeps the timing generator in reset
// </pre>
//
// @param source New clock source setting
// @see getClockSource()
// @see MPU6050_RA_PWR_MGMT_1
// @see MPU6050_PWR1_CLKSEL_BIT
// @see MPU6050_PWR1_CLKSEL_LENGTH
void Mpu6050::setClockSource( u8 source )
{
  i2c.writeBitsToByte( device_address, MPU6050_RA_PWR_MGMT_1, MPU6050_PWR1_CLKSEL_BIT, MPU6050_PWR1_CLKSEL_LENGTH, source );
}




// ================================================================================================== WHO_AM_I register

// Get Device ID.
// This register is used to verify the identity of the device (0b110100, 0x34).
// @return Device ID (6 bits only! should be 0x34)
// @see MPU6050_RA_WHO_AM_I
// @see MPU6050_WHO_AM_I_BIT
// @see MPU6050_WHO_AM_I_LENGTH
u8 Mpu6050::getDeviceID()
{
  return i2c.readBitsFromByte( device_address, MPU6050_RA_WHO_AM_I, MPU6050_WHO_AM_I_BIT, MPU6050_WHO_AM_I_LENGTH );
}

/*
// Set Device ID.
// Write a new ID into the WHO_AM_I register (no idea why this should ever be necessary though).
// @param id New device ID to set.
// @see getDeviceID()
// @see MPU6050_RA_WHO_AM_I
// @see MPU6050_WHO_AM_I_BIT
// @see MPU6050_WHO_AM_I_LENGTH
void Mpu6050::setDeviceID( u8 id )
{
  i2c.writeBitsToByte( device_address, MPU6050_RA_WHO_AM_I, MPU6050_WHO_AM_I_BIT, MPU6050_WHO_AM_I_LENGTH, id );
}
*/


#endif // USE_MPU6050


