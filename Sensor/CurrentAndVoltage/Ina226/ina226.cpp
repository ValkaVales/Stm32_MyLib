#include "ina226.h"
#include "ina226_consts.h"


Ina226::Ina226( I2C_HandleTypeDef * i2c_hal )
  : i2c ( i2c_hal )
  , device_address ( INA226_ADDRESS )
{
}

Ina226::~Ina226()
{
}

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
  buf[0] = (data & 0xFF00) >> 8;
  buf[1] = (data & 0x00FF);

  i2c.writeBytes( device_address, INA226_CONFIG, 2, buf );
}

u16 Ina226::getConfig()
{
  u8 buf2[2];
  i2c.readBytes( device_address, INA226_CONFIG, 2, buf2 );

  return ((u16)buf2[0]<<8 | buf2[1]);
}

u16 Ina226::getShuntVoltage()
{
  u8 buf2[2];
  i2c.readBytes( device_address, INA226_SHUNTV, 2, buf2 );

  return ((u16)buf2[0]<<8 | buf2[1]);
}

u16 Ina226::getVoltage()
{
  u8 buf2[2];
  i2c.readBytes( device_address, INA226_BUSV, 2, buf2 );

  return ((u16)buf2[0]<<8 | buf2[1]);
}

void Ina226::setCalibration( u16 data )
{
  u8 buf[2];
  buf[0] = (data & 0xFF00) >> 8;
  buf[1] = (data & 0x00FF);

  i2c.writeBytes( device_address, INA226_CALIB, 2, buf );
}

u16 Ina226::getCalibration()
{
  u8 buf2[2];
  i2c.readBytes( device_address, INA226_CALIB, 2, buf2 );

  return ((u16)buf2[0]<<8 | buf2[1]);
}

u16 Ina226::getPower()
{
  u8 buf2[2];
  i2c.readBytes( device_address, INA226_POWER, 2, buf2 );

  return ((u16)buf2[0]<<8 | buf2[1]);
}

u16 Ina226::getCurrent()
{
  u8 buf2[2];
  i2c.readBytes( device_address, INA226_CURRENT, 2, buf2 );

  return ((u16)buf2[0]<<8 | buf2[1]);
}

u16 Ina226::getManufactoryID()
{
  u8 buf2[2];
  i2c.readBytes( device_address, INA226_MANUF_ID, 2, buf2 );

  return ((u16)buf2[0]<<8 | buf2[1]);
}

u16 Ina226::getDieID()
{
  u8 buf2[2];
  i2c.readBytes( device_address, INA226_DIE_ID, 2, buf2 );

  return ((u16)buf2[0]<<8 | buf2[1]);
}

void Ina226::setMaskEnable( u16 data )
{
  u8 buf[2];
  buf[0] = (data & 0xFF00) >> 8;
  buf[1] = (data & 0x00FF);
  i2c.writeBytes( device_address, INA226_MASK, 2, buf );
}

u16 Ina226::getMaskEnable()
{
  u8 buf2[2];
  i2c.readBytes( device_address, INA226_MASK, 2, buf2 );

  return ((u16)buf2[0]<<8 | buf2[1]);
}

void Ina226::setAlertLimit( u16 data )
{
  u8 buf[2];
  buf[0] = (data & 0xFF00) >> 8;
  buf[1] = (data & 0x00FF);
  i2c.writeBytes( device_address, INA226_ALERTL, 2, buf );
}

u16 Ina226::getAlertLimit()
{
  u8 buf2[2];
  i2c.readBytes( device_address, INA226_ALERTL, 2, buf2 );

  return ((u16)buf2[0]<<8 | buf2[1]);
}

