#include "mt6701.h"
#include "Dbg/dbg.h"


#ifdef MT6701_SPI
Mt6701::Mt6701(
    SPI_HandleTypeDef * spi_hal
  , SpiPorts & spi_ports
  )

  : spi ( spi_hal, spi_ports )
  //, is_valid ( false )
{
}
#else
Mt6701::Mt6701(
    I2C_HandleTypeDef * i2c_hal
  , u16 update_interval = MT6701_DEFAULT_UPDATE_INTERVAL
  , u16 rpm_threshold   = MT6701_DEFAULT_RPM_THRESHOLD
  , u16 rpm_filter_size = MT6701_DEFAULT_RPM_FILTER_SIZE
  )
  : i2c ( i2c_hal, MT6701_I2C_ADDRESS )
  , is_valid ( false )
  , id ( 0 )
  , last_t ( 0UL )

  , update_interval( update_interval )

  , rpm_threshold( rpm_threshold )
  , rpm_filter_size( rpm_filter_size )
  , rpm_filter_index( 0 )

  , encoder_count ( 0UL )
  , accumulator ( 0UL )

  , rpm ( 0.0f )
{
  rpm_filter.resize( rpm_filter_size );
}
#endif

Mt6701::~Mt6701()
{
}

i16 Mt6701::readAngle()
{
  const u16 MT6701_Timeout = 50;

  const u8 BYTES_COUNT = 3;

  u8 buf[BYTES_COUNT];
  u8 tx [BYTES_COUNT];

  spi.chipSelect();

  SPI_HandleTypeDef * hspi = spi.getSpiHal();

  HAL_SPI_Receive( hspi, buf, BYTES_COUNT, MT6701_Timeout );

  //HAL_SPI_TransmitReceive(&hspi2, tx, temp, 3, MT6701_Timeout);

  spi.chipRelease();

  i16 angle = ((u16)buf[0] << 6) | (buf[1] >> 2);
  float angle_f = (float)angle * 360.0f / 16384.0f;

  logg( "Mt6701::readAngle()   angle %d   angle_f %0.3f", angle, angle_f );
  return angle;
}

/*
float Mt6701::getRPM() // RPM of the encoder shaft averaged over 'rpmFilterSize' samples.
{
  float sum = 0.0f;
  for ( float value : rpm_filter )
    sum += value;

  float rpm = sum / rpm_filter.size();
  return rpm;
}

// Updates the encoder encoder_count.
// This function is called automatically at regular intervals if hardware permits.
void Mt6701::updateEncoderCount()
{
  i32 new_count = 0;

  u8 MAX_TRY_COUNT = 4;
  for ( u8 i = 0; i < MAX_TRY_COUNT; ++i )
  {
    new_count = readEncoderCount();
    if ( new_count >= 0 )
      break;
  }

  if ( new_count < 0 )
  {
    logerr( "Mt6701::updateEncoderCount()  Could not read encoder count" );
    return;
  }

  i32 diff = new_count - encoder_count;
  i32 cpr_div2 = MT6701_COUNTS_PER_REVOLUTION / 2;

  if ( diff > cpr_div2 )
    diff -= MT6701_COUNTS_PER_REVOLUTION;
  else
  if ( diff < -cpr_div2 )
    diff += MT6701_COUNTS_PER_REVOLUTION;

  u32 now = millis();
  u32 dt = now - last_t;
  if (dt > 0)
  {
    // Calculate RPM
    rpm = (diff / (float)MT6701_COUNTS_PER_REVOLUTION) *
          (SECONDS_PER_MINUTE * 1000.0f / (float)dt);

    if ( abs(rpm) < rpm_threshold )
      updateRPMFilter( rpm );
    else
      logerr( "Mt6701::updateEncoderCount()   rpm is too big: %0.2f", rpm );
  }

  accumulator += diff;
  encoder_count = new_count;
  last_t = now;
}

void Mt6701::updateRPMFilter( float new_rpm )
{
  rpm_filter[rpm_filter_index] = new_rpm;
  rpm_filter_index = (rpm_filter_index + 1) % RPM_FILTER_SIZE;
}

i32 Mt6701::readEncoderCount()
{
  u8 data[2];

  if ( !i2c.writeByte( 0xa1, dig_H1 ) ) return false;
  if ( !i2c.readI16 ( 0xe1, dig_H2 ) ) return false;
  if ( !i2c.readByte( 0xe3, dig_H3 ) ) return false;
  if ( !i2c.readWord( 0xe4, h4     ) ) return false;

  i2c->beginTransmission(address);
  i2c->write(0x03);                  // Starting register ANGLE_H
  i2c->endTransmission(false);       // End transmission, but keep the I2C bus active
  i2c->requestFrom((int)address, 2); // Request two bytes

  //u32 startTime = millis();
  if (i2c->available() < 2)
  {
      return -1;
  }
  int angle_h = i2c->read();
  int angle_l = i2c->read();

  return (angle_h << 6) | (angle_l >> 2); // returns value from 0 to 16383
}

void Mt6701::updateTask(void *pvParameters)
{
    Mt6701 *mt6701 = static_cast<Mt6701 *>(pvParameters);
    TickType_t delay = pdMS_TO_TICKS(mt6701->updateIntervalMillis);
    while (true)
    {
        mt6701->updateEncoderCount();
        vTaskDelay(delay);
        //     unsigned int delayMS = mt6701->last_t +
        //     mt6701->updateIntervalMillis - millis(); if (delayMS > 0)
        //     {
        //         TickType_t delay = pdMS_TO_TICKS(delayMS);
        //         vTaskDelay(delay);
        //     }
    }
}
*/
