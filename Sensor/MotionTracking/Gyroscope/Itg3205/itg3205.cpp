#include "itg3205.h"
#include "igt3205_consts.h"
#include "Dbg/dbg.h"
#include "Common/common.h"


#ifdef USE_ITG3205

Itg3205::Itg3205( I2C_HandleTypeDef * i2c_hal )
  : dev_address ( ITG3200_ADDR_AD0_LOW << 1 )
  , gyro_off_x ( 0.0f )
  , gyro_off_y ( 0.0f )
  , gyro_off_z ( 0.0f )

  , i2c ( i2c_hal )
{
  setGains( 1.0, 1.0, 1.0 );
  setOffsets( 0, 0, 0 );
  setRevPolarity( 0, 0, 0 );
}

Itg3205::~Itg3205()
{
}

void Itg3205::init()
{
  // fast sample rate - divisor = 0 filter = 0 clocksrc = 0, 1, 2, or 3  (raw values)
  //init( NOSRDIVIDER, RANGE2000, BW256_SR8, PLL_XGYRO_REF, true, true );

  // slow sample rate - divisor = 0  filter = 1,2,3,4,5, or 6  clocksrc = 0, 1, 2, or 3  (raw values)
  init( NOSRDIVIDER, RANGE2000, BW010_SR1, INTERNALOSC, true, true );

  // fast sample rate 32Khz external clock - divisor = 0  filter = 0  clocksrc = 4  (raw values)
  //init( NOSRDIVIDER, RANGE2000, BW256_SR8, PLL_EXTERNAL32, true, true );

  // slow sample rate 32Khz external clock - divisor = 0  filter = 1,2,3,4,5, or 6  clocksrc = 4  (raw values)
  //init( NOSRDIVIDER, RANGE2000, BW010_SR1, PLL_EXTERNAL32, true, true );
}

void Itg3205::init( u8 sample_rate_divider, u8 range, u8 filter_value, u8 clock_src, bool itg_ready, bool raw_data_ready )
{
  u8 rd = getSampleRateDiv();
  logg( "Itg3205::init()  sample_rate_divider was %u  new %u", rd, sample_rate_divider );

  setSampleRateDiv  ( sample_rate_divider );
  setFSRange        ( range );
  setFilterBandWidth( filter_value );
  setClockSource    ( clock_src );
  setItgReady       ( itg_ready );
  setRawDataReady   ( raw_data_ready );

  isITGReadyOn();
  isRawDataReadyOn();

  HAL_Delay( GYROSTART_UP_DELAY );
}

bool Itg3205::detect()
{
  u8 sig = i2c.readByteSimple( dev_address, WHO_AM_I );
  logg( "Itg3205::detect()   sig %d", sig );
  return sig == 0x69;
}

u8 Itg3205::getSampleRateDiv()
{
  return i2c.readByteSimple( dev_address, SMPLRT_DIV );
}

void Itg3205::setSampleRateDiv( u8 sample_rate_divider )
{
  i2c.writeByte( dev_address, SMPLRT_DIV, sample_rate_divider );
}

u8 Itg3205::getFSRange()
{
  u8 res = i2c.readByteSimple( dev_address, DLPF_FS );
  return (res & DLPFFS_FS_SEL) >> 3;
}

void Itg3205::setFSRange( u8 range )
{
  u8 k = i2c.readByteSimple( dev_address,DLPF_FS );
  u8 k1 = (k & ~DLPFFS_FS_SEL) | (range << 3);

  logg( "Itg3205::setFSRange( %d )   k %u   k1 %u", range, k, k1 );

  i2c.writeByte( dev_address, DLPF_FS, k1 );
}

u8 Itg3205::getFilterBW()
{
  u8 res = i2c.readByteSimple( dev_address, DLPF_FS );
  return res & DLPFFS_DLPF_CFG;
}

void Itg3205::setFilterBandWidth( u8 bw )
{
  u8 k = i2c.readByteSimple( dev_address, DLPF_FS );
  u8 k1 = (k & ~DLPFFS_DLPF_CFG) | bw;

  logg( "Itg3205::setFilterBandWidth( %d )   k %u   k1 %u", bw, k, k1 );

  i2c.writeByte( dev_address, DLPF_FS, k1 );
}

bool Itg3205::isINTActiveOnLow()
{
  u8 res = i2c.readByteSimple( dev_address, INT_CFG );
  return (res & INTCFG_ACTL) >> 7;
}

void Itg3205::setINTLogiclvl( bool state )
{
  u8 k = i2c.readByteSimple( dev_address,INT_CFG );
  u8 k1 = (k & ~INTCFG_ACTL) | (B2INT(state) << 7);
  i2c.writeByte( dev_address, INT_CFG, k1 );
}

bool Itg3205::isINTOpenDrain()
{
  u8 res = i2c.readByteSimple( dev_address, INT_CFG );
  return (res & INTCFG_OPEN) >> 6;
}

void Itg3205::setINTDriveType( bool state )
{
  u8 k = i2c.readByteSimple( dev_address, INT_CFG );
  u8 k1 = (k & ~INTCFG_OPEN) | (B2INT(state) << 6);
  i2c.writeByte( dev_address, INT_CFG, k1 );
}

bool Itg3205::isLatchUntilCleared()
{
  u8 res = i2c.readByteSimple( dev_address, INT_CFG );
  return (res & INTCFG_LATCH_INT_EN) >> 5;
}

void Itg3205::setLatchMode( bool state )
{
  u8 k = i2c.readByteSimple( dev_address, INT_CFG );
  u8 k1 = (k & ~INTCFG_LATCH_INT_EN) | (B2INT(state) << 5);
  i2c.writeByte( dev_address, INT_CFG, k1 );
}

bool Itg3205::isAnyRegClrMode()
{
  u8 res = i2c.readByteSimple( dev_address, INT_CFG );
  return (res & INTCFG_INT_ANYRD_2CLEAR) >> 4;
}

void Itg3205::setLatchClearMode( bool state )
{
  u8 k = i2c.readByteSimple( dev_address, INT_CFG );
  u8 k1 = (k & ~INTCFG_INT_ANYRD_2CLEAR) | (B2INT(state) << 4);
  i2c.writeByte( dev_address, INT_CFG, k1 );
}

bool Itg3205::isITGReadyOn()
{
  u8 res = i2c.readByteSimple( dev_address, INT_CFG );
  logg( "Itg3205::isITGReadyOn()   res %u", res );
  return (res & INTCFG_ITG_RDY_EN) >> 2;
}

void Itg3205::setItgReady( bool state )
{
  u8 k = i2c.readByteSimple( dev_address, INT_CFG );
  u8 k1 = (k & ~INTCFG_ITG_RDY_EN) | (B2INT(state) << 2);

  logg( "Itg3205::setItgReady( %s )   k %u   k1 %u", B2STR(state), k, k1 );
  i2c.writeByte( dev_address, INT_CFG, k1 );
}

bool Itg3205::isRawDataReadyOn()
{
  u8 res = i2c.readByteSimple( dev_address, INT_CFG );
  logg( "Itg3205::isRawDataReadyOn()   res %u", res );
  return (res & INTCFG_RAW_RDY_EN);
}

void Itg3205::setRawDataReady( bool state )
{
  u8 k = i2c.readByteSimple( dev_address, INT_CFG );
  u8 k1 = (k & ~INTCFG_RAW_RDY_EN) | B2INT(state);

  logg( "Itg3205::setRawDataReady( %s )   k %u   k1 %u", B2STR(state), k, k1 );
  i2c.writeByte( dev_address,INT_CFG, k1 );
}

bool Itg3205::isITGReady()
{
  u8 res = i2c.readByteSimple( dev_address, INT_STATUS );
  return (res & INTSTATUS_ITG_RDY) >> 2;
}

bool Itg3205::isRawDataReady()
{
  u8 res = i2c.readByteSimple( dev_address, INT_STATUS );
  return (res & INTSTATUS_RAW_DATA_RDY);
}

void Itg3205::readTemperature( float &temperature )
{
  u8 buf[2];
  i2c.readBytes( dev_address, TEMP_OUT, buf, 2 );

  i16 k = ((i16)buf[0] << 8) | (i16)buf[1];

  temperature = 35 + (k + 13200) / 280.0;    // F = C*9/5 + 32
}

void Itg3205::readGyroRaw( i16 &gx, i16 &gy, i16 &gz )
{
  u8 buf[6];

  i2c.readBytes( dev_address, GYRO_XOUT, buf, 6 );

  gx = ((i16)buf[0] << 8) + (i16)buf[1];
  gy = ((i16)buf[2] << 8) + (i16)buf[3];
  gz = ((i16)buf[4] << 8) + (i16)buf[5];
}

void Itg3205::readGyroRawAndTemperature( i16 &gx, i16 &gy, i16 &gz, i16 &temperature )
{
  u8 buf[8];

  i2c.readBytes( dev_address, TEMP_OUT, buf, 8 );

  gx = ((i16)buf[2] << 8) + (i16)buf[3];
  gy = ((i16)buf[4] << 8) + (i16)buf[5];
  gz = ((i16)buf[6] << 8) + (i16)buf[7];

  temperature = ((i16)buf[0] << 8) + (i16)buf[1];
}

void Itg3205::readGyroRaw( i16 * data )
{
  i2c.readBytes( dev_address, GYRO_XOUT, (u8*)data, 6 );
}

void Itg3205::setRevPolarity( bool x_polarity, bool y_polarity, bool z_polarity )
{
  polarities[0] = x_polarity ? -1 : 1;
  polarities[1] = y_polarity ? -1 : 1;
  polarities[2] = z_polarity ? -1 : 1;
}

void Itg3205::setGains( float x_gain, float y_gain, float z_gain )
{
  gains[0] = x_gain;
  gains[1] = y_gain;
  gains[2] = z_gain;
}

void Itg3205::setOffsets( i16 x_offset, i16 y_offset, i16 z_offset )
{
  offsets[0] = x_offset;
  offsets[1] = y_offset;
  offsets[2] = z_offset;
}

void Itg3205::calibrateZero( u16 samples_count, u16 sample_delay_ms )
{
  i16 xyz[3];
  float tmp_offsets[] = { 0.0f, 0.0f, 0.0f };

  for ( i16 i = 0; i < samples_count; i++ )
  {
    HAL_Delay( sample_delay_ms );
    readGyroRaw( xyz );

    tmp_offsets[0] += xyz[0];
    tmp_offsets[1] += xyz[1];
    tmp_offsets[2] += xyz[2];
  }

  setOffsets(
    -tmp_offsets[0] / samples_count + 0.5f,
    -tmp_offsets[1] / samples_count + 0.5f,
    -tmp_offsets[2] / samples_count + 0.5f
    );
}

void Itg3205::readGyroRawCal( i16 &gx, i16 &gy, i16 &gz )
{
  readGyroRaw( gx, gy, gz );

  gx += offsets[0];
  gy += offsets[1];
  gz += offsets[2];
}

void Itg3205::readGyroRawCalAndTemperature( i16 &gx, i16 &gy, i16 &gz, i16 & temperature )
{
  readGyroRawAndTemperature( gx, gy, gz, temperature );

  gx += offsets[0];
  gy += offsets[1];
  gz += offsets[2];
}

void Itg3205::readGyroRawCal( i16 * data )
{
  readGyroRawCal( data[0], data[1], data[2] );
}

void Itg3205::readGyro( float &gx, float &gy, float &gz )
{
  i16 x, y, z;
  readGyroRawCal( x, y, z ); // x,y,z will contain calibrated integer values from the sensor

  gx =  x / 14.375f * polarities[0] * gains[0];
  gy =  y / 14.375f * polarities[1] * gains[1];
  gz =  z / 14.375f * polarities[2] * gains[2];
}

void Itg3205::readGyro( float * data )
{
  readGyro( data[0], data[1], data[2] );
}

void Itg3205::readGyroAndTemperature( float &gx, float &gy, float &gz, float &temperature )
{
  i16 x, y, z, temperature_i;
  readGyroRawCalAndTemperature( x, y, z, temperature_i ); // x,y,z will contain calibrated integer values from the sensor

  gx =  x / 14.375f * polarities[0] * gains[0];
  gy =  y / 14.375f * polarities[1] * gains[1];
  gz =  z / 14.375f * polarities[2] * gains[2];

  temperature = 35 + (temperature_i + 13200) / 280.0;    // F = C*9/5 + 32
}

void Itg3205::reset()
{
  i2c.writeByte( dev_address, PWR_MGM, PWRMGM_HRESET );
  HAL_Delay( GYROSTART_UP_DELAY );
}

bool Itg3205::isLowPower()
{
  u8 res = i2c.readByteSimple( dev_address, PWR_MGM );
  return (res & PWRMGM_SLEEP) >> 6;
}

void Itg3205::setPowerMode( bool state )
{
  u8 k = i2c.readByteSimple( dev_address, PWR_MGM );
  u8 k1 = (k & ~PWRMGM_SLEEP) | (B2INT(state) << 6);
  i2c.writeByte( dev_address, PWR_MGM, k1 );
}

bool Itg3205::isXgyroStandby()
{
  u8 res = i2c.readByteSimple( dev_address, PWR_MGM );
  return (res & PWRMGM_STBY_XG) >> 5;
}

bool Itg3205::isYgyroStandby()
{
  u8 res = i2c.readByteSimple( dev_address, PWR_MGM );
  return (res & PWRMGM_STBY_YG) >> 4;
}

bool Itg3205::isZgyroStandby()
{
  u8 res = i2c.readByteSimple( dev_address, PWR_MGM );
  return (res & PWRMGM_STBY_ZG) >> 3;
}

void Itg3205::setXgyroStandby( bool state )
{
  u8 k = i2c.readByteSimple( dev_address, PWR_MGM );
  u8 k1 = (k & PWRMGM_STBY_XG) | (B2INT(state) << 5);
  i2c.writeByte( dev_address, PWR_MGM, k1 );
}

void Itg3205::setYgyroStandby( bool state )
{
  u8 k = i2c.readByteSimple( dev_address, PWR_MGM );
  u8 k1 = (k & PWRMGM_STBY_YG) | (B2INT(state) << 4);
  i2c.writeByte( dev_address, PWR_MGM, k1 );
}

void Itg3205::setZgyroStandby( bool state )
{
  u8 k = i2c.readByteSimple( dev_address, PWR_MGM );
  u8 k1 = (k & PWRMGM_STBY_ZG) | (B2INT(state) << 3);
  i2c.writeByte( dev_address, PWR_MGM, k1 );
}

u8 Itg3205::getClockSource()
{
  u8 res = i2c.readByteSimple( dev_address, PWR_MGM );
  return res & PWRMGM_CLK_SEL;
}

void Itg3205::setClockSource( u8 clock_source )
{
  u8 k = i2c.readByteSimple( dev_address, PWR_MGM );
  u8 k1 = (k & ~PWRMGM_CLK_SEL) | clock_source;

  logg( "Itg3205::setClockSource( %d )   k %u   k1 %u", clock_source, k, k1 );

  i2c.writeByte( dev_address, PWR_MGM, k1 );
}

//void Itg3205::zeroGyro() {
//  const i16 samples_count = 3;
//  float raw[3];
//  float tmp_offsets[] = {0,0,0};
//
//  for (i16 i = 0; i < samples_count; i++){
//    readGyro(raw);
//    tmp_offsets[0] += raw[3];
//    tmp_offsets[1] += raw[4];
//    tmp_offsets[2] += raw[5];
//  }
//
//  gyro_off_x = tmp_offsets[0] / samples_count;
//  gyro_off_y = tmp_offsets[1] / samples_count;
//  gyro_off_z = tmp_offsets[2] / samples_count;
//}

#endif // USE_ITG3205
