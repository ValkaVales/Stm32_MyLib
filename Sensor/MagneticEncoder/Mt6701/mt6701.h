#pragma once

#include "main.h"
#include "Connection/MyI2c/my_i2c.h"
#include "Connection/MySpi/my_spi.h"
#include "Config/the_lib_config.hpp"
#include "mt6701_consts.h"
//#include <vector> // for DEBUG only!


#define MT6701_SPI


class Mt6701
{
private:
#ifdef MT6701_SPI
  MySpi spi;
#else
  MyI2c i2c;
  u8 address;
  //bool is_valid;
  //u8 id;
#endif
/*
  u32 last_t;

  u16 update_interval;
  u16 rpm_threshold;

  u16 rpm_filter_size;
  u16 rpm_filter_index;

  u32 encoder_count;
  u32 accumulator;

  float rpm;

  std::vector<float> rpm_filter;
*/

public:
#ifdef MT6701_SPI
  Mt6701(
      SPI_HandleTypeDef * spi_hal
    , SpiPorts & spi_ports
    );
#else
  Mt6701(
      I2C_HandleTypeDef * i2c_hal
    , u16 update_interval = MT6701_DEFAULT_UPDATE_INTERVAL
    , u16 rpm_threshold   = MT6701_DEFAULT_RPM_THRESHOLD
    , u16 rpm_filter_size = MT6701_DEFAULT_RPM_FILTER_SIZE
    );
#endif

  ~Mt6701();

  i16 readAngle();

/*
  void updateEncoderCount();

  inline float getAngle_inRadians() { return float(count) * MT6701_COUNTS_TO_RADIANS; } // Shaft angle of the encoder. Within the range [0, 2*PI).
  inline float getAngle_inDegrees() { return float(count) * MT6701_COUNTS_TO_DEGREES; } // Within the range [0, 360).

  inline u32   getFullTurns() { return accumulator / COUNTS_PER_REVOLUTION; }               // Accumulated number of full turns of the encoder shaft since initialization
  inline float getTurns    () { return (float)accumulator / float(COUNTS_PER_REVOLUTION); } // Accumulated number of      turns of the encoder shaft since initialization as a float.

  inline u16 getAccumulator() { return accumulator; } // Accumulated count the encoder has generated since initialization.
  inline u16 getEncoderCount() { return encoder_count; }

  float getRPM();
*/

private:
  static u8 calcCrc( u8 const *data, u8 length_bits );
  static u8 calcCrc2( u32 data18 );
  static u8 calcCrc3( u32 data18 );

  //i32 readEncoderCount();
  //void updateRPMFilter( float new_rpm );
};
