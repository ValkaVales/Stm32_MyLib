#include "mt6701.h"
#include "Dbg/dbg.h"
#include "Common/common.h"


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


u8 Mt6701::calcCrc( u32 data18 )
{
  const u8 POLY = 0x03;// 0x43;
  u8 crc = 0;

  for ( i8 i = 17; i >= 0; --i )
  {
    u8 data_bit = (data18 >> i) & 1u;
    u8 crc_msb = (crc >> 5) & 1u;
    u8 feedback = crc_msb ^ data_bit;

    crc <<= 1;

    if ( feedback )
      crc ^= POLY;
  }

  return crc & 0x3fu;
}


i16 Mt6701::readAngle()
{
  const u16 MT6701_TIMEOUT = 50;
  const u8 BYTES_COUNT = 3;

  u8 buf[BYTES_COUNT];

  SPI_HandleTypeDef * hspi = spi.getSpiHal();

  spi.chipSelect();
  HAL_SPI_Receive( hspi, buf, BYTES_COUNT, MT6701_TIMEOUT );
  spi.chipRelease();

  HAL_Delay(1);

  u32 w = ((u32)buf[0] << 16) | ((u32)buf[1] << 8) | (u32)buf[2];

  u16 angle      = (w >> 10) & 0x3FFF;  // Bits 23:10 - 14 bits
  u8  mag_status = (w >>  6) & 0x0F;    // Bits  9:6  -  4 bits
  u8  crc        =  w        & 0x3F;    // Bits  5:0  -  6 bits

  u8 mag_status_2 = mag_status & 0x03; // 0 - NORMAL, 1 - magnetic filed is too BIG, 2 - magnetic field is too LOW
  bool tracking_lost = (mag_status & 0x08) != 0u;

  u32 data18 = ((u32)angle << 4) | (u32)mag_status;
  u8 calculated_crc  = calcCrc( data18 );
  bool is_valid = (calculated_crc == crc);

  float angle_f = (float)angle * 360.0f / 16384.0f;

  if ( is_valid && !tracking_lost )
  {
    //logg( "Mt6701::readAngle()   [%02x,%02x,%02x]   crc %02d  calculated: %d %d %d (%d %d %d)  mag_status %x (%d, tracking_lost %s)   angle %d   angle_f %0.3f",
    //    b0, b1, b2, crc, calculated_crc, calculated_crc2, calculated_crc3, calc_crc1, calc_crc3, calc_crc4, mag_status, stat, B2STR(tracking_lost), angle, angle_f );
    logg( "Mt6701::readAngle()   mag_status_2 %d   angle %d   angle_f %0.3f", mag_status_2, angle, angle_f );
  }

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
