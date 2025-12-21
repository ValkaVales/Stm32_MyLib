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


const u8 INITIAL_CRC = 0u;//0x3f;
const u8 POLY = 0x43;

u8 mt6701_crc6( const u8 *data, u8 data_bits )
{
  u8 crc = INITIAL_CRC;  // Начальное значение (все биты 1)

  for ( u8 i = 0; i < data_bits; i++ )
  {
    // Получаем очередной бит данных (MSB first)
    u8 bit = (data[i / 8] >> (7 - (i % 8))) & 0x01;

    // XOR старшего бита CRC с битом данных
    u8 crc_msb = (crc >> 5) & 0x01;
    u8 feedback = crc_msb ^ bit;

    // Сдвигаем CRC
    crc = (crc << 1) & 0x7F;  // Оставляем 7 бит, но используем только 6

    // Если feedback = 1, применяем полином
    if ( feedback )
      crc ^= POLY;
  }

  return crc & 0x3F;  // Возвращаем только младшие 6 бит
}

u8 Mt6701::calcCrc( u8 const *buf, u8 length_bits )
{
  // Calculates polynomial x^6 + x + 1
  u8 crc = INITIAL_CRC;

  for ( u8 i = 0; i < length_bits; i++ )
  {
    u8 bit = (buf[i / 8] >> (7 - (i % 8))) & 0x01;
    u8 crc_msb = (crc >> 5) & 0x01;

    u8 feedback = crc_msb ^ bit;

    crc = ((crc << 1) & 0x3F);// | (bit ^ crc_msb);

    if ( feedback )
      crc ^= POLY;//0x03;
  }

  return crc & 0x3F; // Only 6 bits left
}



u8 Mt6701::calcCrc3( u32 data18 )
{
  // Polynomial X^6 + X^4 + 1 (0b1010001 = 0x51, включая ведущий бит).
  // MSB first, initial=0, no XOR out."""

  u8 crc = data18 >> 12;//INITIAL_CRC;

  // Добавляем 6 нулевых бит в конец данных
  //u32 data = data18 << 6;

  //w &= ~0x3f;
  //MyAssertRet( data == w );
  //logg( "  data18 %x   data %x   w %x", data18, data, w );

  //u32 bit_mask = 1UL << (data_bits - 1);

  for ( i8 i = 17; i >= 0; --i )
  {
    u8 bit = (data18 >> i) & 1u;
    crc <<= 1;
    //crc &= 0x3fu;

    if ( bit )
      crc ^= POLY;
  }

  return crc & 0x3F;  // Возвращаем младшие 6 бит
}

u8 crc6_mt6701( u32 data_18bit )
{
  // Вычисляет 6-битный CRC для 18-битных данных (D[13:0] + Mg[3:0]).
  // Полином: X^6 + X^4 + 1 (0b1010001).
  // MSB first, initial=0, no final XOR.
  u8 genlen = 6;
  u32 msglen = 18;
  u32 total_len = msglen + genlen;
  u32 data = data_18bit << genlen;  // Добавляем 6 нулевых бит в конец
  u8 s = genlen - 1;
  int p = static_cast<int>(total_len - 1);
  u8 crc = INITIAL_CRC;

  for ( u32 i = 0; i < total_len; ++i )
  {
    u8 bit = (data >> p) & 0x01;  // Берем текущий бит данных (MSB first)
    u8 crc_msb = (crc >> s) & 0x01;  // Старший бит CRC
    crc = (crc << 1);           // Сдвиг влево и вставка b в LSB
    //crc &= 0x3fu;
    crc |= bit;

    if (crc_msb == 1)
    {
      crc ^= POLY;                 // XOR с полиномом, если старший бит был 1
    }

    p--;
  }

  u8 msk = (1 << genlen) - 1;
  return crc & msk;  // Возвращаем младшие 6 бит
}

u8 mt6701_crc6_msb_first_18bit( u32 bits18 )
{
  u8 crc = INITIAL_CRC;

  // process from MSB (bit17) to LSB (bit0)
  for (int i = 17; i >= 0; --i)
  {
    u8 bit = (bits18 >> i) & 1u;
    u8 crc_msb = (crc >> 5) & 1u;
    u8 feedback  = crc_msb ^ bit;  // feedback = msb(crc) XOR input_bit

    crc = (u8)((crc << 1) & 0x3Fu);    // shift left, keep 6 bits

    if ( feedback )
      crc ^= POLY;//0x03u;                       // taps for x^1 and x^0
  }

  return crc & 0x3Fu;
}

u8 Mt6701::calcCrc2( u32 data18 )
{
  u8 crc = INITIAL_CRC;

  for ( i8 i = 17; i >= 0; --i )
  {
    u8 in_bit = (data18 >> i) & 1u;
    u8 crc_msb = (crc >> 5) & 1u;
    u8 feedback = crc_msb ^ in_bit;  // feedback = msb(crc) XOR input

    crc = (u8)((crc << 1) & 0x3fu);

    if ( feedback )
    {
      crc ^= POLY;
      //crc ^= (1u << 1); // x
      //crc ^= (1u << 0); // 1
    }
  }

  return (u8)(crc & 0x3fu);
}


i16 Mt6701::readAngle()
{
  const u16 MT6701_Timeout = 50;

  const u8 BYTES_COUNT = 3;

  u8 buf[BYTES_COUNT];
  //u8 tx [BYTES_COUNT];

  SPI_HandleTypeDef * hspi = spi.getSpiHal();

  spi.chipSelect();

  //HAL_Delay( 1 );
  HAL_SPI_Receive( hspi, buf, BYTES_COUNT, MT6701_Timeout );
  //HAL_Delay( 1 );

  //HAL_SPI_TransmitReceive(&hspi2, tx, temp, 3, MT6701_Timeout);

  spi.chipRelease();

  HAL_Delay(1);

  u16 b0 = buf[0];
  u8  b1 = buf[1];
  u8  b2 = buf[2];

  u32 w = ((u32)buf[0] << 16) | ((u32)buf[1] << 8) | (u32)buf[2];

  u16 angle1      = (w >> 10) & 0x3FFF;  // Bits 23:10 - 14 bits
  u8  mag_status1 = (w >>  6) & 0x0F;    // Bits  9:6  -  4 bits
  u8  crc1        =  w        & 0x3F;    // Bits  5:0  -  6 bits


  u16 angle = (b0 << 6) | (b1 >> 2);
  u8 mag_status = ((b1 & 0x03) << 2) | (b2 >> 6);
  u8 crc = b2 & 0x3F;

  MyAssertRet( crc == crc1 );
  MyAssertRet( mag_status == mag_status1 );
  MyAssertRet( angle == angle1 );

  u8 stat = mag_status & 0x03;
  bool tracking_lost = (mag_status & 0x08) != 0u;

  buf[2] &= 0xC0; // for CRC calculation
  u32 data18 = ((u32)angle1 << 4) | (u32)mag_status1;

  u8 calculated_crc  = calcCrc( buf, 18 );
  u8 calculated_crc2 = calcCrc2( data18 );
  u8 calculated_crc3 = calcCrc3( data18 );

  u8 calc_crc1 = mt6701_crc6( buf, 18 );
  u8 calc_crc3 = crc6_mt6701( data18 );
  u8 calc_crc4 = mt6701_crc6_msb_first_18bit( data18 );


  //bool is_valid = (calculated_crc2 == crc);

  float angle_f = (float)angle * 360.0f / 16384.0f;

  if ( !tracking_lost )
  {
    logg( "Mt6701::readAngle()   [%02x,%02x,%02x]   crc %02d  calculated: %d %d %d (%d %d %d)  mag_status %x (%d, tracking_lost %s)   angle %d   angle_f %0.3f",
        b0, b1, b2, crc, calculated_crc, calculated_crc2, calculated_crc3, calc_crc1, calc_crc3, calc_crc4, mag_status, stat, B2STR(tracking_lost), angle, angle_f );
  }

  //logg( "Mt6701::readAngle()   crc %d   calculated: %d %d %d (%d %d %d)",
  //    crc, calculated_crc, calculated_crc2, calculated_crc3, calc_crc1, calc_crc3, calc_crc4 );

  //HAL_Delay( 100 );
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
