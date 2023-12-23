#pragma once

#include "Connection/MyI2c/my_i2c.h"
#include "Config/the_lib_config.hpp"


#ifdef USE_ITG3205

class Itg3205
{
private:
  float gains[3];
  i16 offsets[3];
  float polarities[3];

  u8 dev_address;

  float gyro_off_x;
  float gyro_off_y;
  float gyro_off_z;

  MyI2c i2c;

public:
  Itg3205( I2C_HandleTypeDef * i2c_hal );
  ~Itg3205();

  void init();
  void init( u8 sample_rate_divider, u8 range, u8 filter_value, u8 clock_src, bool itg_ready, bool raw_data_ready );

  void zeroGyro();
  void reset();

  bool detect();

  u8 getSampleRateDiv();
  void setSampleRateDiv( u8 sample_rate_divider );

  u8 getFSRange();
  void setFSRange( u8 range );

  u8 getFilterBW();
  void setFilterBandWidth( u8 bw );

  bool isINTActiveOnLow();
  void setINTLogiclvl( bool state );
  bool isINTOpenDrain();
  void setINTDriveType( bool state );

  bool isLatchUntilCleared();
  void setLatchMode( bool state );

  bool isAnyRegClrMode();
  void setLatchClearMode( bool state );

  bool isITGReadyOn();
  void setItgReady( bool state );

  bool isRawDataReadyOn();
  void setRawDataReady( bool state );

  bool isITGReady();
  bool isRawDataReady();

  void readTemperature( float &temperature );
  void readGyroRaw( i16 &gx, i16 &gy, i16 &gz );
  void readGyroRaw( i16 * data );
  void readGyroRawAndTemperature( i16 &gx, i16 &gy, i16 &gz, i16 &temperature );

  void setRevPolarity( bool x_polarity, bool y_polarity, bool z_polarity );
  void setGains( float x_gain, float y_gain, float z_gain );
  void setOffsets( i16 x_offset, i16 y_offset, i16 z_offset );

  void calibrateZero( u16 samples_count, u16 sample_delay_ms );

  void readGyroRawCal( i16 &gx, i16 &gy, i16 &gz );
  void readGyroRawCal( i16 * data );
  void readGyroRawCalAndTemperature( i16 &gx, i16 &gy, i16 &gz, i16 & temperature );

  void readGyro( float &gx, float &gy, float &gz );
  void readGyro( float * data );
  void readGyroAndTemperature( float &gx, float &gy, float &gz, float &temperature );

  bool isLowPower();
  void setPowerMode( bool state );

  bool isXgyroStandby();
  bool isYgyroStandby();
  bool isZgyroStandby();
  void setXgyroStandby( bool state );
  void setYgyroStandby( bool state );
  void setZgyroStandby( bool state );

  u8 getClockSource();
  void setClockSource( u8 clock_source );
};

#endif // USE_ITG3205
