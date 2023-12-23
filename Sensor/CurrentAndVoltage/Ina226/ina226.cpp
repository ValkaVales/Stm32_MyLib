#include "ina226.h"
#include "ina226_consts.h"
#include "Common/common.h"
#include "Timer/cur_time.h"
#include "Dbg/dbg.h"

static const u16 DEFAULT_CALIBRATION_VALUE    = 2048u;
static const float DEFAULT_CURRENT_DIVIDER    = 40.0f;
static const float DEFAULT_POWER_MULTIPLIER   = 0.625f;


#ifdef USE_INA226

Ina226::Ina226( I2C_HandleTypeDef * i2c_hal )
  : i2c ( i2c_hal )
  , device_address ( INA226_ADDRESS << 1 )

  , calibration_value ( DEFAULT_CALIBRATION_VALUE )
  , conf_reg_copy     ( 0u )

  , was_overflow          ( false )
  , was_conversion_alert  ( false )
  , was_limit_alert       ( false )

  , corr_factor           ( 1.0f )
  , current_divider_mA    ( DEFAULT_CURRENT_DIVIDER )
  , power_multiplier_mW   ( DEFAULT_POWER_MULTIPLIER )

  , err_code ( 0u )
{
}

Ina226::~Ina226()
{
}

void Ina226::init()
{
  logg( "Ina226::init()" );
  reset();
  HAL_Delay( 100 );
  showConfRegister();

  writeWordToReg( INA226_CAL_REG, calibration_value );

  logg( "1" );

  setAverage        ( Ina226_AverageType    ::AVERAGE_1 );
  setConversionTime ( Ina226_ConversionTime ::CONV_TIME_1100 );
  setMeasureMode    ( Ina226_MeasureMode    ::CONTINUOUS );

  logg( "Ina226::init() FINISHED" );
}

void Ina226::reset()
{
  writeWordToReg( INA226_CONF_REG, INA226_RST );
}

void Ina226::showConfRegister()
{
  u16 conf_reg = readWordFromReg( INA226_CONF_REG );
  logg( "conf_reg %u   %x", conf_reg, conf_reg );
}


void Ina226::setCorrectionFactor( float corr )
{
  corr_factor = corr;
  calibration_value = (u16)(calibration_value * corr_factor);
  writeWordToReg( INA226_CAL_REG, calibration_value );
}

void Ina226::setAverage( Ina226_AverageType ave_type )
{
  average_type = ave_type;

  u16 conf_reg = readWordFromReg( INA226_CONF_REG );

  conf_reg &= ~0x0E00;
  conf_reg |= (u16)average_type;

  writeWordToReg( INA226_CONF_REG, conf_reg );
}

void Ina226::setConversionTime( Ina226_ConversionTime shunt_conv_time, Ina226_ConversionTime bus_conv_time )
{
  u16 conf_reg = readWordFromReg( INA226_CONF_REG );

  conf_reg &= ~0x01C0;
  conf_reg &= ~0x0038;

  u16 mask = ((u16)shunt_conv_time) << 3;
  conf_reg |= mask;

  mask = ((u16)bus_conv_time) << 6;
  conf_reg |= mask;

  writeWordToReg( INA226_CONF_REG, conf_reg );
}

void Ina226::setConversionTime( Ina226_ConversionTime convTime )
{
  setConversionTime( convTime, convTime );
}

void Ina226::setMeasureMode( Ina226_MeasureMode mode )
{
  measure_mode = mode;

  u16 conf_reg = readWordFromReg( INA226_CONF_REG );

  conf_reg &= ~0x0007;
  conf_reg |= (u16)measure_mode;

  writeWordToReg( INA226_CONF_REG, conf_reg );
}
/*
void Ina226::setCurrentRange( Ina226_CurrentRange range )
{ // deprecated, left for downward compatibility
  current_range = range;
}
*/

// Set resistor and current range independently: resistor value in Ohms, current range in Amperes
void Ina226::setResistorRange( float resistor, float current_range )
{
  float current_lsb = current_range / 32768.0f; // less significant bit

  calibration_value   = (u16)(0.00512f / (current_lsb * resistor));

  float current_lsb_in_mA = current_lsb * 1000.0f;

  current_divider_mA  =  1.0f / current_lsb_in_mA;
  power_multiplier_mW = 25.0f * current_lsb_in_mA;

  writeWordToReg( INA226_CAL_REG, calibration_value );
}

float Ina226::getShuntVoltage_V()
{
  return getShuntVoltage_mV() / 1000.0f;
}

float Ina226::getShuntVoltage_mV()
{
  i16 val = (i16)readWordFromReg( INA226_SHUNT_REG );
  return val * 0.0025f * corr_factor;
}

float Ina226::getBusVoltage_V()
{
  u16 val = readWordFromReg( INA226_BUS_REG );
  return val * 0.00125f;
}

float Ina226::getCurrent_mA()
{
  i16 val = (i16)readWordFromReg( INA226_CURRENT_REG );
  return val / current_divider_mA;
}

float Ina226::getCurrent_A()
{
  return getCurrent_mA() / 1000.0f;
}

float Ina226::getBusPower()
{
  u16 val = readWordFromReg( INA226_PWR_REG );
  return val * power_multiplier_mW;
}


void Ina226::doSingleMeasurement()
{
  const u32 MAX_DT = 2000;

  startSingleMeasurementNoWait();

  u32 start_time  = curMillisecond();
  u32 finish_time = start_time + MAX_DT;

  while( isBusy() && timeIsSmaller( curMillisecond(), start_time, finish_time ) )
    ;
}

// Don't wait for conversion to complete
void Ina226::startSingleMeasurementNoWait()
{
  clearConvReadyFlag();

  u16 val = readWordFromReg( INA226_CONF_REG );
  writeWordToReg( INA226_CONF_REG, val );        // Starts conversion
}

void Ina226::powerDown()
{
  conf_reg_copy = readWordFromReg( INA226_CONF_REG );
  setMeasureMode( Ina226_MeasureMode::POWER_DOWN );
}

void Ina226::powerUp()
{
  writeWordToReg( INA226_CONF_REG, conf_reg_copy );
  HAL_Delay( 40 );
}

// Returns true if conversion is still ongoing
bool Ina226::isBusy()
{
  u16 value = readWordFromReg( INA226_MASK_EN_REG );
  return (value & 0x0008) == 0;
}

void Ina226::clearConvReadyFlag()
{
  readWordFromReg( INA226_MASK_EN_REG ); // clears CNVR (Conversion Ready) Flag
}

void Ina226::waitUntilConversionCompleted()
{
  clearConvReadyFlag();

  while ( isBusy() )
    ;
}


void Ina226::setAlertPinActiveHigh()
{
  u16 val = readWordFromReg( INA226_MASK_EN_REG );
  val |= 0x0002;
  writeWordToReg( INA226_MASK_EN_REG, val );
}

void Ina226::enableAlertLatch()
{
  u16 val = readWordFromReg( INA226_MASK_EN_REG );
  val |= 0x0001;
  writeWordToReg( INA226_MASK_EN_REG, val );
}

void Ina226::enableConvReadyAlert()
{
  u16 val = readWordFromReg( INA226_MASK_EN_REG );
  val |= 0x0400;
  writeWordToReg( INA226_MASK_EN_REG, val );
}

void Ina226::setAlertType( Ina226_AlertType type, float limit )
{
  alert_type = type;
  u16 alert_limit = 0;

  switch ( alert_type )
  {
  case Ina226_AlertType::SHUNT_OVER:
  case Ina226_AlertType::SHUNT_UNDER:
    alert_limit = (u16)(limit * 400);
    break;

  case Ina226_AlertType::CURRENT_OVER:
  case Ina226_AlertType::CURRENT_UNDER:
    alert_limit = (u16)(limit * 2048 * current_divider_mA / calibration_value);
    break;

  case Ina226_AlertType::BUS_OVER:
  case Ina226_AlertType::BUS_UNDER:
    alert_limit = (u16)(limit * 800);
    break;

  case Ina226_AlertType::POWER_OVER:
    alert_limit = (u16)(limit / power_multiplier_mW);
    break;
  }

  switch ( alert_type )
  {
  case Ina226_AlertType::CURRENT_OVER :    alert_type = Ina226_AlertType::SHUNT_OVER ;    break;
  case Ina226_AlertType::CURRENT_UNDER:    alert_type = Ina226_AlertType::SHUNT_UNDER;    break;
  default:
    break;
  }

  writeWordToReg( INA226_ALERT_LIMIT_REG, alert_limit );

  u16 value = readWordFromReg( INA226_MASK_EN_REG );
  value &= ~(0xF800);
  value |= (u16)alert_type;
  writeWordToReg( INA226_MASK_EN_REG, value );
}

void Ina226::readAndClearFlags()
{
  u16 value = readWordFromReg( INA226_MASK_EN_REG );

  was_overflow          = (value >> 2) & 0x0001;
  was_conversion_alert  = (value >> 3) & 0x0001;
  was_limit_alert       = (value >> 4) & 0x0001;
}


/*
float Ina226::voltage()
{
  return getVoltage();
}

float Ina226::current()
{
  return getCurrent() * INA226_CURRENTLSB_INV;
}

float Ina226::power()
{
  return getPower() * INA226_POWERLSB_INV;
}

void Ina226::setConfig( u16 data )
{
  u8 buf[2];
  buf[0] = data >> 8;
  buf[1] = data & 0xff;

  i2c.writeBytes( device_address, INA226_CONFIG, buf, 2 );
}

u16 Ina226::getConfig()
{
  u8 buf[2];
  i2c.readBytes( device_address, INA226_CONFIG, buf, 2 );

  return ((u16)buf[0]<<8) | buf[1];
}

u16 Ina226::getShuntVoltage()
{
  u8 buf[2];
  i2c.readBytes( device_address, INA226_SHUNTV, buf, 2 );

  return ((u16)buf[0]<<8) | buf[1];
}

u16 Ina226::getVoltage()
{
  u8 buf[2];
  i2c.readBytes( device_address, INA226_BUSV, buf, 2 );

  return ((u16)buf[0]<<8) | buf[1];
}

void Ina226::setCalibration( u16 data )
{
  u8 buf[2];
  buf[0] = data >> 8;
  buf[1] = data & 0xff;

  i2c.writeBytes( device_address, INA226_CALIB, buf, 2 );
}

u16 Ina226::getCalibration()
{
  u8 buf[2];
  i2c.readBytes( device_address, INA226_CALIB, buf, 2 );

  return ((u16)buf[0]<<8) | buf[1];
}

u16 Ina226::getPower()
{
  u8 buf[2];
  i2c.readBytes( device_address, INA226_POWER, buf, 2 );

  return ((u16)buf[0]<<8) | buf[1];
}

u16 Ina226::getCurrent()
{
  u8 buf[2];
  i2c.readBytes( device_address, INA226_CURRENT, buf, 2 );

  return ((u16)buf[0]<<8) | buf[1];
}

u16 Ina226::getManufactoryID()
{
  u8 buf[2];
  i2c.readBytes( device_address, INA226_MANUF_ID, buf, 2 );

  return ((u16)buf[0]<<8) | buf[1];
}

u16 Ina226::getDieID()
{
  u8 buf[2];
  i2c.readBytes( device_address, INA226_DIE_ID, buf, 2 );

  return ((u16)buf[0]<<8) | buf[1];
}

void Ina226::setMaskEnable( u16 data )
{
  u8 buf[2];
  buf[0] = data >> 8;
  buf[1] = data & 0xff;
  i2c.writeBytes( device_address, INA226_MASK, buf, 2 );
}

u16 Ina226::getMaskEnable()
{
  u8 buf[2];
  i2c.readBytes( device_address, INA226_MASK, buf, 2 );

  return ((u16)buf[0]<<8) | buf[1];
}

void Ina226::setAlertLimit( u16 data )
{
  u8 buf[2];
  buf[0] = data >> 8;
  buf[1] = data & 0xff;
  i2c.writeBytes( device_address, INA226_ALERTL, buf, 2 );
}

u16 Ina226::getAlertLimit()
{
  u8 buf[2];
  i2c.readBytes( device_address, INA226_ALERTL, buf, 2 );

  return ((u16)buf[0]<<8) | buf[1];
}
*/

void Ina226::writeWordToReg( u8 reg, u16 value ) // TODO: use i2c.writeWord
{
  u8 buf[2];
  buf[0] = value >> 8;
  buf[1] = value & 0xff;

  i2c.writeTwoBytes( device_address, reg, buf );
  //i2c.writeWord( device_address, reg, _TO_LITTLE_ENDIAN( value ) );
  //i2c.writeWord( device_address, reg, value );
}

u16 Ina226::readWordFromReg( u8 reg ) // TODO: use i2c.readWord
{
  u8 buf[2] = { 0 };
  i2c.readTwoBytes( device_address, reg, buf );

  u16 res = (((u16)buf[0]) << 8) + (u16)buf[1];
  //logg( "buf[0] %u   buf[1] %u   res %u", buf[0], buf[1], res );

  return res;

  //u8 b1 = i2c.readByte( device_address, reg );
  //u8 b2 = i2c.readByte( device_address, reg + 1 );
  //logg( "b1 %u  b2 %u", b1, b2 );
  //return (b1 << 8) | b2;

  //return _TO_LITTLE_ENDIAN( i2c.readWord( device_address, reg ) );
}

#endif // USE_INA226
