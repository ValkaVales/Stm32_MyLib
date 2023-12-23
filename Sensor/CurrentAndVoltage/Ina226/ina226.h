#pragma once

#include "Connection/MyI2c/my_i2c.h"
#include "ina226_enums.h"


#ifdef USE_INA226

class Ina226
{
private:
  MyI2c i2c;

  u8 device_address;

  Ina226_AverageType average_type;
  //Ina226_ConversionTime conversion_time;
  Ina226_MeasureMode measure_mode;
  //Ina226_CurrentRange current_range;
  Ina226_AlertType alert_type;

  u16 calibration_value;
  u16 conf_reg_copy;

  bool was_overflow;
  bool was_conversion_alert;
  bool was_limit_alert;

  float corr_factor;
  float current_divider_mA;
  float power_multiplier_mW;

  u8 err_code;


public:
  Ina226( I2C_HandleTypeDef * i2c_hal );
  ~Ina226();

  void init();
  void reset()
  ;
  void setCorrectionFactor( float corr );
  void setAverage( Ina226_AverageType ave_type );
  void setConversionTime( Ina226_ConversionTime shunt_conv_time, Ina226_ConversionTime bus_conv_time );
  void setConversionTime( Ina226_ConversionTime convTime );
  void setMeasureMode( Ina226_MeasureMode mode );
  //void setCurrentRange( Ina226_CurrentRange range );

  // Set resistor and current range independently: resistor value in Ohms, current range in Amperes
  void setResistorRange( float resistor, float current_range );

  float getShuntVoltage_V();
  float getShuntVoltage_mV();
  float getBusVoltage_V();
  float getCurrent_mA();
  float getCurrent_A();
  float getBusPower();

  void doSingleMeasurement();
  void startSingleMeasurementNoWait();

  void powerDown();
  void powerUp();

  bool isBusy();
  //void clearConvReadyFlag();
  void waitUntilConversionCompleted();

  void setAlertPinActiveHigh();
  void enableAlertLatch();
  void enableConvReadyAlert();
  void setAlertType( Ina226_AlertType type, float limit );
  void readAndClearFlags();

  inline u8 getErrorCode() const { return err_code; }

/*
  float voltage();
  float current();
  float power();

  void setConfig( u16 data );
  u16 getConfig();

  u16 getShuntVoltage();
  u16 getVoltage();
  u16 getPower();
  u16 getCurrent();

  u16 getManufactoryID();
  u16 getDieID();

  void setCalibration( u16 data );
  u16 getCalibration();

  void setMaskEnable( u16 data );
  u16 getMaskEnable();

  void setAlertLimit( u16 data );
  u16 getAlertLimit();
*/
private:
  void showConfRegister();

  void clearConvReadyFlag();

  void writeWordToReg( u8 reg, u16 value );
  u16 readWordFromReg( u8 reg );
};

#endif // USE_INA226

