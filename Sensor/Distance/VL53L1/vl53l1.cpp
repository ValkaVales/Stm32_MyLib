#include "vl53l1.h"
#include "vl53l1_consts.h"
#include <memory.h> // TODO: remove
#include "Dbg/dbg.h"
#include "Common/common.h"


#ifdef USE_VL53L1

#define _I2CWrite( data, size )  (i2c.writeBytes( device_address, data, size ) ? 0: 1)
#define _I2CRead( data, size )   (i2c.readBytes ( device_address, data, size ) ? 0: 1)


Vl53l1::Vl53l1( I2C_HandleTypeDef * i2c_hal )
  : i2c ( i2c_hal )
  , device_address ( VL53L1_I2C_DEVICE_ADDRESS << 1 )

  , lastMeasurementCm     ( OUT_OF_RANGE )
  , lastMeasurementIsNew  ( false )
  , isInitialized         ( false )
  , isResponding          ( true )

{
}

Vl53l1::~Vl53l1()
{
}


ErrType Vl53l1::writeBytes( u16 index, u8 *data, u32 count )
{
  if ( count > sizeof(_I2CBuffer) - 1 )
    return ErrType::VL53_INVALID_PARAMS;

  _I2CBuffer[0] = index >> 8;
  _I2CBuffer[1] = index & 0xff;

  memcpy( &_I2CBuffer[2], data, count );

  if ( _I2CWrite( _I2CBuffer, count + 2 ) )
    return ErrType::VL53_CONTROL_INTERFACE;

  return ErrType::VL53_OK;
}

// the ranging_sensor_comms.dll will take care of the page selection
ErrType Vl53l1::readBytes( u16 index, u8 *data, u32 count )
{
  _I2CBuffer[0] = index >> 8;
  _I2CBuffer[1] = index & 0xff;

  if ( _I2CWrite( _I2CBuffer, 2 ) )
    return ErrType::VL53_CONTROL_INTERFACE;

  if ( _I2CRead( data, count ) )
    return ErrType::VL53_CONTROL_INTERFACE;

  return ErrType::VL53_OK;
}

ErrType Vl53l1::writeByte( u16 index, u8 data )
{
  _I2CBuffer[0] = index >> 8;
  _I2CBuffer[1] = index & 0xff;
  _I2CBuffer[2] = data;

  if ( _I2CWrite( _I2CBuffer, 3 ) )
    return ErrType::VL53_CONTROL_INTERFACE;

  return ErrType::VL53_OK;
}

ErrType Vl53l1::writeWord( u16 index, u16 data )
{
  _I2CBuffer[0] = index >> 8;
  _I2CBuffer[1] = index & 0xff;
  _I2CBuffer[2] = data >> 8;
  _I2CBuffer[3] = data & 0x00FF;

  if ( _I2CWrite( _I2CBuffer, 4 ) )
    return ErrType::VL53_CONTROL_INTERFACE;

  return ErrType::VL53_OK;
}

ErrType Vl53l1::writeU32( u16 index, u32 data )
{
  _I2CBuffer[0] = index >> 8;
  _I2CBuffer[1] = index & 0xff;
  _I2CBuffer[2] = (data >> 24) & 0xff;
  _I2CBuffer[3] = (data >> 16) & 0xff;
  _I2CBuffer[4] = (data >> 8)  & 0xff;
  _I2CBuffer[5] = (data >> 0 ) & 0xff;

  if ( _I2CWrite( _I2CBuffer, 6 ) )
    return ErrType::VL53_CONTROL_INTERFACE;

  return ErrType::VL53_OK;
}

ErrType Vl53l1::readByte( u16 index, u8 *data )
{
  _I2CBuffer[0] = index >> 8;
  _I2CBuffer[1] = index & 0xff;

  if ( _I2CWrite( _I2CBuffer, 2 ) )
    return ErrType::VL53_CONTROL_INTERFACE;

  //logg( "Vl53l1::readByte() WRITE succeeded" );
  if ( _I2CRead( data, 1 ) )
    return ErrType::VL53_CONTROL_INTERFACE;

  return ErrType::VL53_OK;
}

ErrType Vl53l1::updateByte( u16 index, u8 and_data, u8 or_data )
{
  u8 data;
  ErrType status = readByte( index, &data );
  if ( status != ErrType::VL53_OK )
    return status;

  data = (data & and_data) | or_data;
  return writeByte( index, data );
}

ErrType Vl53l1::readWord( u16 index, u16 *data )
{
  _I2CBuffer[0] = index >> 8;
  _I2CBuffer[1] = index & 0xff;

  if( _I2CWrite( _I2CBuffer, 2 ) )
    return ErrType::VL53_CONTROL_INTERFACE;

  if ( _I2CRead( _I2CBuffer, 2 ) )
    return ErrType::VL53_CONTROL_INTERFACE;

  *data = ((u16)_I2CBuffer[0]<<8) + (u16)_I2CBuffer[1];

  return ErrType::VL53_OK;
}

ErrType Vl53l1::readU32( u16 index, u32 *data )
{
  _I2CBuffer[0] = index >> 8;
  _I2CBuffer[1] = index & 0xff;

  if ( _I2CWrite( _I2CBuffer, 2 ) )
    return ErrType::VL53_CONTROL_INTERFACE;

  if ( _I2CRead( _I2CBuffer, 4 ) )
    return ErrType::VL53_CONTROL_INTERFACE;

  *data = ((u32)_I2CBuffer[0]<<24) + ((u32)_I2CBuffer[1]<<16) + ((u32)_I2CBuffer[2]<<8) + (u32)_I2CBuffer[3];

  return ErrType::VL53_OK;
}

// ErrType Vl53l1::getSWVersion( Version *pVersion )
// {
//   ErrType status = ErrType::VL53_OK;

//   pVersion->major = IMPLEMENTATION_VER_MAJOR;
//   pVersion->minor = IMPLEMENTATION_VER_MINOR;
//   pVersion->build = IMPLEMENTATION_VER_SUB;
//   pVersion->revision = IMPLEMENTATION_VER_REVISION;
//   return status;
// }

// ErrType Vl53l1::SetI2CAddress( u8 new_address )
// {
//   ErrType status = ErrType::VL53_OK;

//   status = writeByte( I2C_SLAVE__DEVICE_ADDRESS, new_address >> 1);
//   return status;
// }

ErrType Vl53l1::sensorInit()
{
  ErrType status = ErrType::VL53_OK;

  for ( u8 addr = 0x2D; addr <= 0x87; addr++ )
    status = writeByte( addr, VL51L1X_DEFAULT_CONFIGURATION[addr - 0x2D] );

  status = startRanging();
  u8 tmp  = 0;

  while ( tmp == 0 )
  {
    status = checkForDataReady( &tmp );
  }

  status = clearInterrupt();
  status = stopRanging();

  status = writeByte( VHV_CONFIG__TIMEOUT_MACROP_LOOP_BOUND, 0x09 ); // two bounds VHV
  status = writeByte( 0x0B, 0 ); // start VHV from the previous temperature

  return status;
}

ErrType Vl53l1::clearInterrupt()
{
  return writeByte( SYSTEM__INTERRUPT_CLEAR, 0x01 );
}

// ErrType Vl53l1::setInterruptPolarity( u8 interrupt_polarity )
// {
//   u8 tmp;
//   ErrType status = ErrType::VL53_OK;

//   status = readByte( GPIO_HV_MUX__CTRL, &tmp);
//   tmp = tmp & 0xEF;
//   status = writeByte( GPIO_HV_MUX__CTRL, tmp | (!(interrupt_polarity & 1)) << 4);
//   return status;
// }

ErrType Vl53l1::getInterruptPolarity( u8 *interrupt_polarity )
{
  u8 tmp;
  ErrType status = readByte( GPIO_HV_MUX__CTRL, &tmp );
  tmp = tmp & 0x10;

  *interrupt_polarity = !(tmp>>4);
  return status;
}

ErrType Vl53l1::startRanging()
{
  return writeByte( SYSTEM__MODE_START, 0x40 );  // Enable VL53L1X
}

ErrType Vl53l1::stopRanging()
{
  return writeByte( SYSTEM__MODE_START, 0x00 );  // Disable VL53L1X
}

ErrType Vl53l1::checkForDataReady( u8 *is_data_ready )
{
  ErrType status = ErrType::VL53_OK;

  u8 interrupt_polarity;
  status = getInterruptPolarity( &interrupt_polarity );

  u8 tmp;
  status = readByte( GPIO__TIO_HV_STATUS, &tmp );

  if ( status != ErrType::VL53_OK )
    return status;

  if ( (tmp & 1) == interrupt_polarity )
    *is_data_ready = 1;
  else
    *is_data_ready = 0;

  return ErrType::VL53_OK;
}

ErrType Vl53l1::setTimingBudgetInMs( u16 timing_budget_ms )
{
  u16 distance_mode;
  ErrType status = ErrType::VL53_OK;

  status = getDistanceMode( &distance_mode );
  if ( distance_mode == 0 )
    return ErrType::VL53_ERROR;

  if ( distance_mode == 1 ) // Short DistanceMode
  {
    switch ( timing_budget_ms )
    {
    case 15: // only available in short distance mode
      writeWord( RANGE_CONFIG__TIMEOUT_MACROP_A_HI, 0x001D );
      writeWord( RANGE_CONFIG__TIMEOUT_MACROP_B_HI, 0x0027 );
      break;
    case 20:
      writeWord( RANGE_CONFIG__TIMEOUT_MACROP_A_HI, 0x0051 );
      writeWord( RANGE_CONFIG__TIMEOUT_MACROP_B_HI, 0x006E );
      break;
    case 33:
      writeWord( RANGE_CONFIG__TIMEOUT_MACROP_A_HI, 0x00D6 );
      writeWord( RANGE_CONFIG__TIMEOUT_MACROP_B_HI, 0x006E );
      break;
    case 50:
      writeWord( RANGE_CONFIG__TIMEOUT_MACROP_A_HI, 0x01AE );
      writeWord( RANGE_CONFIG__TIMEOUT_MACROP_B_HI, 0x01E8 );
      break;
    case 100:
      writeWord( RANGE_CONFIG__TIMEOUT_MACROP_A_HI, 0x02E1 );
      writeWord( RANGE_CONFIG__TIMEOUT_MACROP_B_HI, 0x0388 );
      break;
    case 200:
      writeWord( RANGE_CONFIG__TIMEOUT_MACROP_A_HI, 0x03E1 );
      writeWord( RANGE_CONFIG__TIMEOUT_MACROP_B_HI, 0x0496 );
      break;
    case 500:
      writeWord( RANGE_CONFIG__TIMEOUT_MACROP_A_HI, 0x0591 );
      writeWord( RANGE_CONFIG__TIMEOUT_MACROP_B_HI, 0x05C1 );
      break;
    default:
      status = ErrType::VL53_INVALID_PARAMS;
      break;
    }
  } else
  { // Long DistanceMode
    switch ( timing_budget_ms )
    {
    case 20:
      writeWord( RANGE_CONFIG__TIMEOUT_MACROP_A_HI, 0x001E );
      writeWord( RANGE_CONFIG__TIMEOUT_MACROP_B_HI, 0x0022 );
      break;
    case 33:
      writeWord( RANGE_CONFIG__TIMEOUT_MACROP_A_HI, 0x0060 );
      writeWord( RANGE_CONFIG__TIMEOUT_MACROP_B_HI, 0x006E );
      break;
    case 50:
      writeWord( RANGE_CONFIG__TIMEOUT_MACROP_A_HI, 0x00AD );
      writeWord( RANGE_CONFIG__TIMEOUT_MACROP_B_HI, 0x00C6 );
      break;
    case 100:
      writeWord( RANGE_CONFIG__TIMEOUT_MACROP_A_HI, 0x01CC );
      writeWord( RANGE_CONFIG__TIMEOUT_MACROP_B_HI, 0x01EA );
      break;
    case 200:
      writeWord( RANGE_CONFIG__TIMEOUT_MACROP_A_HI, 0x02D9 );
      writeWord( RANGE_CONFIG__TIMEOUT_MACROP_B_HI, 0x02F8 );
      break;
    case 500:
      writeWord( RANGE_CONFIG__TIMEOUT_MACROP_A_HI, 0x048F );
      writeWord( RANGE_CONFIG__TIMEOUT_MACROP_B_HI, 0x04A4 );
      break;
    default:
      status = ErrType::VL53_INVALID_PARAMS;
      break;
    }
  }

  return status;
}

ErrType Vl53l1::getTimingBudgetInMs( u16 *timing_budget_ms )
{
  u16 tmp = 0u;
  ErrType status = readWord( RANGE_CONFIG__TIMEOUT_MACROP_A_HI, &tmp );

  switch ( tmp )
  {
  case 0x001D:
    *timing_budget_ms = 15;
    break;
  case 0x0051:
  case 0x001E:
    *timing_budget_ms = 20;
    break;
  case 0x00D6:
  case 0x0060:
    *timing_budget_ms = 33;
    break;
  case 0x01AE:
  case 0x00AD:
    *timing_budget_ms = 50;
    break;
  case 0x02E1:
  case 0x01CC:
    *timing_budget_ms = 100;
    break;
  case 0x03E1:
  case 0x02D9:
    *timing_budget_ms = 200;
    break;
  case 0x0591:
  case 0x048F:
    *timing_budget_ms = 500;
    break;
  default:
    status = ErrType::VL53_INVALID_PARAMS;
    *timing_budget_ms = 0;
  }

  return status;
}

ErrType Vl53l1::setDistanceMode( u16 distance_mode )
{
  u16 tb;
  ErrType status = getTimingBudgetInMs( &tb );
  if ( status != ErrType::VL53_OK )
    return ErrType::VL53_ERROR;

  switch ( distance_mode )
  {
  case 1:
    status = writeByte( PHASECAL_CONFIG__TIMEOUT_MACROP , 0x14 );
    status = writeByte( RANGE_CONFIG__VCSEL_PERIOD_A    , 0x07 );
    status = writeByte( RANGE_CONFIG__VCSEL_PERIOD_B    , 0x05 );
    status = writeByte( RANGE_CONFIG__VALID_PHASE_HIGH  , 0x38 );

    status = writeWord( SD_CONFIG__WOI_SD0              , 0x0705 );
    status = writeWord( SD_CONFIG__INITIAL_PHASE_SD0    , 0x0606 );
    break;

  case 2:
    status = writeByte( PHASECAL_CONFIG__TIMEOUT_MACROP , 0x0A );
    status = writeByte( RANGE_CONFIG__VCSEL_PERIOD_A    , 0x0F );
    status = writeByte( RANGE_CONFIG__VCSEL_PERIOD_B    , 0x0D );
    status = writeByte( RANGE_CONFIG__VALID_PHASE_HIGH  , 0xB8 );

    status = writeWord( SD_CONFIG__WOI_SD0              , 0x0F0D );
    status = writeWord( SD_CONFIG__INITIAL_PHASE_SD0    , 0x0E0E );
    break;

  default:
    status = ErrType::VL53_INVALID_PARAMS;
    break;
  }

  if ( status == ErrType::VL53_OK )
    status = setTimingBudgetInMs( tb );

  return status;
}

ErrType Vl53l1::getDistanceMode( u16 *distance_mode ) // DistanceMode
{
  u8 TempDM;
  ErrType status = readByte( PHASECAL_CONFIG__TIMEOUT_MACROP, &TempDM );

  if ( TempDM == 0x14 )
    *distance_mode = 1; // TODO

  if ( TempDM == 0x0A )
    *distance_mode = 2;

  return status;
}

ErrType Vl53l1::setInterMeasurementInMs( u32 inter_measurement_ms )
{
  u16 clock_pll = 0u;
  ErrType status = readWord( RESULT__OSC_CALIBRATE_VAL, &clock_pll );

  clock_pll = clock_pll & 0x03ff;

  u32 k = (u32)((u32)clock_pll * inter_measurement_ms * 1.075f);
  writeU32( SYSTEM__INTERMEASUREMENT_PERIOD, k );

  return status;
}

// ErrType Vl53l1::getInterMeasurementInMs( u16 *inter_measurement_ms )
// {
//   u32 tmp;

//   ErrType status = readU32( SYSTEM__INTERMEASUREMENT_PERIOD, &tmp );
//   *inter_measurement_ms = (u16)tmp;

//   u16 clock_pll;
//   status = readWord( RESULT__OSC_CALIBRATE_VAL, &clock_pll );
//   clock_pll = clock_pll&0x3FF;
//   *inter_measurement_ms = (u16)(*inter_measurement_ms / (clock_pll * 1.065f));
//   return status;
// }

// ErrType Vl53l1::bootState( u8 *state )
// {
//   ErrType status = ErrType::VL53_OK;
//   u8 tmp = 0;

//   status = readByte( FIRMWARE__SYSTEM_STATUS, &tmp );
//   *state = tmp;
//   return status;
// }

// ErrType Vl53l1::getSensorId( u16 *sensor_id )
// {
//   ErrType status = ErrType::VL53_OK;
//   u16 tmp = 0;

//   status = readWord( IDENTIFICATION__MODEL_ID, &tmp );
//   *sensor_id = tmp;
//   return status;
// }

ErrType Vl53l1::getDistance( u16 *distance )
{
  ErrType status = ErrType::VL53_OK;
  u16 tmp = 0u;

  status = readWord( RESULT__FINAL_CROSSTALK_CORRECTED_RANGE_MM_SD0, &tmp );
  *distance = tmp;
  return status;
}

// ErrType Vl53l1::getSignalPerSpad( u16 *signalRate )
// {
//   ErrType status = ErrType::VL53_OK;
//   u16 SpNb=1, signal;

//   status = readWord( RESULT__PEAK_SIGNAL_COUNT_RATE_CROSSTALK_CORRECTED_MCPS_SD0, &signal );
//   status = readWord( RESULT__DSS_ACTUAL_EFFECTIVE_SPADS_SD0, &SpNb );
//   *signalRate = (u16) (200.0*signal/SpNb);
//   return status;
// }

// ErrType Vl53l1::getAmbientPerSpad( u16 *ambPerSp )
// {
//   ErrType status = ErrType::VL53_OK;
//   u16 AmbientRate, SpNb = 1;

//   status = readWord( RESULT__AMBIENT_COUNT_RATE_MCPS_SD, &AmbientRate );
//   status = readWord( RESULT__DSS_ACTUAL_EFFECTIVE_SPADS_SD0, &SpNb );
//   *ambPerSp=(u16) (200.0 * AmbientRate / SpNb);
//   return status;
// }

// ErrType Vl53l1::getSignalRate( u16 *signal )
// {
//   ErrType status = ErrType::VL53_OK;
//   u16 tmp;

//   status = readWord( RESULT__PEAK_SIGNAL_COUNT_RATE_CROSSTALK_CORRECTED_MCPS_SD0, &tmp );
//   *signal = tmp*8;
//   return status;
// }

// ErrType Vl53l1::getSpadNb( u16 *spNb )
// {
//   ErrType status = ErrType::VL53_OK;
//   u16 tmp;

//   status = readWord( RESULT__DSS_ACTUAL_EFFECTIVE_SPADS_SD0, &tmp );
//   *spNb = tmp >> 8;
//   return status;
// }

// ErrType Vl53l1::getAmbientRate( u16 *amb_rate )
// {
//   ErrType status = ErrType::VL53_OK;
//   u16 tmp;

//   status = readWord( RESULT__AMBIENT_COUNT_RATE_MCPS_SD, &tmp );
//   *amb_rate = tmp * 8;
//   return status;
// }

// ErrType Vl53l1::getRangeStatus( u8 *range_status )
// {
//   ErrType status = ErrType::VL53_OK;
//   u8 RgSt;

//   *range_status = 255;
//   status = readByte( RESULT__RANGE_STATUS, &RgSt );
//   RgSt = RgSt & 0x1F;
//   if ( RgSt < 24 )
//     *range_status = status_rtn[RgSt];
//   return status;
// }

// ErrType Vl53l1::getResult( Result *result )
// {
//   ErrType status = ErrType::VL53_OK;
//   u8 tmp[17];
//   u8 RgSt = 255;

//   status = ReadMulti( RESULT__RANGE_STATUS, tmp, 17 );
//   RgSt = tmp[0] & 0x1F;
//   if ( RgSt < 24 )
//     RgSt = status_rtn[RgSt];

//   result->status = RgSt;
//   result->Ambient = (tmp[7] << 8 | tmp[8]) * 8;
//   result->NumSPADs = tmp[3];
//   result->SigPerSPAD = (tmp[15] << 8 | tmp[16]) * 8;
//   result->Distance = tmp[13] << 8 | tmp[14];

//   return status;
// }

// ErrType Vl53l1::SetOffset( i16 OffsetValue )
// {
//   ErrType status = ErrType::VL53_OK;
//   i16 tmp;

//   tmp = (OffsetValue*4);
//   writeWord( ALGO__PART_TO_PART_RANGE_OFFSET_MM, (u16)tmp );
//   writeWord( MM_CONFIG__INNER_OFFSET_MM, 0x0 );
//   writeWord( MM_CONFIG__OUTER_OFFSET_MM, 0x0 );
//   return status;
// }

// ErrType Vl53l1::getOffset( i16 *offset )
// {
//   ErrType status = ErrType::VL53_OK;
//   u16 tmp;

//   status = readWord( ALGO__PART_TO_PART_RANGE_OFFSET_MM, &tmp );
//   tmp = tmp<<3;
//   tmp = tmp>>5;
//   *offset = (i16)tmp;
//   return status;
// }

// ErrType Vl53l1::SetXtalk( u16 XtalkValue )
// {
// // XTalkValue in count per second to avoid float type
//   ErrType status = ErrType::VL53_OK;

//   status = writeWord( ALGO__CROSSTALK_COMPENSATION_X_PLANE_GRADIENT_KCPS, 0x0000 );
//   status = writeWord( ALGO__CROSSTALK_COMPENSATION_Y_PLANE_GRADIENT_KCPS, 0x0000 );
//   status = writeWord( ALGO__CROSSTALK_COMPENSATION_PLANE_OFFSET_KCPS, (XtalkValue<<9)/1000 ); // * << 9 (7.9 format) and /1000 to convert cps to kpcs
//   return status;
// }

// ErrType Vl53l1::getXtalk( u16 *xtalk )
// {
//   ErrType status = ErrType::VL53_OK;

//   status = readWord( ALGO__CROSSTALK_COMPENSATION_PLANE_OFFSET_KCPS, xtalk );
//   *xtalk = (u16)((*xtalk*1000)>>9); // * 1000 to convert kcps to cps and >> 9 (7.9 format)
//   return status;
// }

// ErrType Vl53l1::SetDistanceThreshold( u16 ThreshLow,
//           u16 ThreshHigh, u8 Window,
//           u8 IntOnNoTarget)
// {
//   ErrType status = ErrType::VL53_OK;
//   u8 tmp = 0;

//   status = readByte( SYSTEM__INTERRUPT_CONFIG_GPIO, &tmp );
//   tmp = tmp & 0x47;
//   if ( IntOnNoTarget == 0 )
//     status = writeByte( SYSTEM__INTERRUPT_CONFIG_GPIO,  (tmp | (Window & 0x07)));
//   else
//     status = writeByte( SYSTEM__INTERRUPT_CONFIG_GPIO, ((tmp | (Window & 0x07)) | 0x40));

//   status = writeWord( SYSTEM__THRESH_HIGH, ThreshHigh );
//   status = writeWord( SYSTEM__THRESH_LOW , ThreshLow );
//   return status;
// }

// ErrType Vl53l1::getDistanceThresholdWindow( u16 *window )
// {
//   ErrType status = ErrType::VL53_OK;
//   u8 tmp;
//   status = readByte( SYSTEM__INTERRUPT_CONFIG_GPIO, &tmp );
//   *window = (u16)(tmp & 0x7);
//   return status;
// }

// ErrType Vl53l1::getDistanceThresholdLow( u16 *low )
// {
//   ErrType status = ErrType::VL53_OK;
//   u16 tmp;

//   status = readWord( SYSTEM__THRESH_LOW, &tmp );
//   *low = tmp;
//   return status;
// }

// ErrType Vl53l1::getDistanceThresholdHigh( u16 *high )
// {
//   ErrType status = ErrType::VL53_OK;
//   u16 tmp;

//   status = readWord( SYSTEM__THRESH_HIGH, &tmp );
//   *high = tmp;
//   return status;
// }

// ErrType Vl53l1::setROICenter( u8 ROICenter )
// {
//   ErrType status = ErrType::VL53_OK;
//   status = writeByte( ROI_CONFIG__USER_ROI_CENTRE_SPAD, ROICenter );
//   return status;
// }

// ErrType Vl53l1::getROICenter( u8 *ROICenter )
// {
//   ErrType status = ErrType::VL53_OK;
//   u8 tmp;
//   status = readByte( ROI_CONFIG__USER_ROI_CENTRE_SPAD, &tmp );
//   *ROICenter = tmp;
//   return status;
// }

// ErrType Vl53l1::setROI( u16 X, u16 Y )
// {
//   u8 OpticalCenter;
//   ErrType status = ErrType::VL53_OK;

//   status = readByte( ROI_CONFIG__MODE_ROI_CENTRE_SPAD, &OpticalCenter );
//   if ( X > 16 )
//     X = 16;
//   if ( Y > 16 )
//     Y = 16;
//   if ( X > 10 || Y > 10 )
//     OpticalCenter = 199;

//   status = writeByte( ROI_CONFIG__USER_ROI_CENTRE_SPAD, OpticalCenter );
//   status = writeByte( ROI_CONFIG__USER_ROI_REQUESTED_GLOBAL_XY_SIZE,
//        (Y - 1) << 4 | (X - 1));
//   return status;
// }

// ErrType Vl53l1::getROI_XY( u16 *roi_x, u16 *roi_y )
// {
//   ErrType status = ErrType::VL53_OK;
//   u8 tmp;

//   status = readByte( ROI_CONFIG__USER_ROI_REQUESTED_GLOBAL_XY_SIZE, &tmp );
//   *roi_x = ((u16)tmp & 0x0F) + 1;
//   *roi_y = (((u16)tmp & 0xF0) >> 4) + 1;
//   return status;
// }

// ErrType Vl53l1::setSignalThreshold( u16 Signal )
// {
//   ErrType status = ErrType::VL53_OK;

//   writeWord( RANGE_CONFIG__MIN_COUNT_RATE_RTN_LIMIT_MCPS,Signal >> 3 );
//   return status;
// }

// ErrType Vl53l1::getSignalThreshold( u16 *signal )
// {
//   ErrType status = ErrType::VL53_OK;
//   u16 tmp;

//   status = readWord( RANGE_CONFIG__MIN_COUNT_RATE_RTN_LIMIT_MCPS, &tmp );
//   *signal = tmp <<3;
//   return status;
// }

// ErrType Vl53l1::setSigmaThreshold( u16 sigma )
// {
//   ErrType status = ErrType::VL53_OK;

//   if(sigma>(0xFFFF>>2)){
//     return 1;
//   }
//   // 16 bits register 14.2 format
//   status = writeWord( RANGE_CONFIG__SIGMA_THRESH, sigma << 2 );
//   return status;
// }

// ErrType Vl53l1::getSigmaThreshold( u16 *sigma )
// {
//   ErrType status = ErrType::VL53_OK;
//   u16 tmp;

//   status = readWord( RANGE_CONFIG__SIGMA_THRESH, &tmp );
//   *sigma = tmp >> 2;
//   return status;

// }

// ErrType Vl53l1::StartTemperatureUpdate()
// {
//   ErrType status = ErrType::VL53_OK;
//   u8 tmp=0;

//   status = writeByte( VHV_CONFIG__TIMEOUT_MACROP_LOOP_BOUND, 0x81 ); // full VHV
//   status = writeByte( 0x0B,0x92);
//   status = startRanging();
//   while ( tmp == 0 )
//     status = checkForDataReady( &tmp );
//   tmp  = 0;
//   status = clearInterrupt();
//   status = stopRanging();
//   status = writeByte( VHV_CONFIG__TIMEOUT_MACROP_LOOP_BOUND, 0x09 ); // two bounds VHV
//   status = writeByte( 0x0B, 0 ); // start VHV from the previous temperature
//   return status;
// }


// i8 Vl53l1::CalibrateOffset( u16 target_distance_in_mm, i16 *offset )
// {
//   u8 i, tmp;
//   i16 average_distance = 0;
//   u16 distance;
//   ErrType status = ErrType::VL53_OK;

//   status = writeWord( ALGO__PART_TO_PART_RANGE_OFFSET_MM, 0x0 );
//   status = writeWord( MM_CONFIG__INNER_OFFSET_MM, 0x0 );
//   status = writeWord( MM_CONFIG__OUTER_OFFSET_MM, 0x0 );
//   status = startRanging(); // Enable VL53L1X sensor
//   for (i = 0; i < 50; i++ )
//   {
//     tmp = 0;
//     while (tmp == 0){
//       status = checkForDataReady( &tmp );
//     }
//     status = getDistance( &distance );
//     status = clearInterrupt();
//     average_distance = average_distance + distance;
//   }
//   status = stopRanging();
//   average_distance = average_distance / 50;
//   *offset = target_distance_in_mm - average_distance;
//   status = writeWord( ALGO__PART_TO_PART_RANGE_OFFSET_MM, *offset*4 );
//   return status;
// }

// i8 Vl53l1::CalibrateXtalk( u16 target_distance_in_mm, u16 *xtalk )
// {
//   u8 i, tmp;
//   float AverageSignalRate = 0;
//   float average_distance = 0;
//   float AverageSpadNb = 0;
//   u16 distance = 0, spadNum;
//   u16 sr;
//   ErrType status = ErrType::VL53_OK;
//   u32 calXtalk;

//   status = writeWord( 0x0016,0 );
//   status = startRanging();
//   for (i = 0; i < 50; i++ )
//   {
//     tmp = 0;
//     while (tmp == 0){
//       status = checkForDataReady( &tmp);
//     }
//     status= getSignalRate( &sr);
//     status= getDistance( &distance);
//     status = clearInterrupt();
//     average_distance = average_distance + distance;
//     status = getSpadNb( &spadNum);
//     AverageSpadNb = AverageSpadNb + spadNum;
//     AverageSignalRate =
//       AverageSignalRate + sr;
//   }
//   status = stopRanging();
//   average_distance = average_distance / 50;
//   AverageSpadNb = AverageSpadNb / 50;
//   AverageSignalRate = AverageSignalRate / 50;
//   // Calculate Xtalk value
//   calXtalk = (u16)(512*(AverageSignalRate*(1-(average_distance/target_distance_in_mm)))/AverageSpadNb);
//   *xtalk = (u16)((calXtalk*1000)>>9);
//   status = writeWord( 0x0016, (u16)calXtalk);
//   return status;
// }

void Vl53l1::init()
{
  ErrType status = ErrType::VL53_OK;
  isInitialized = false;

  status = sensorInit();

  if ( status == ErrType::VL53_OK )
  {
    setDistanceMode( 2 ); // 1=short, 2=long
    setTimingBudgetInMs( 33 ); // in ms possible values [20, 50, 100, 200, 500]

    setInterMeasurementInMs( TASK_PERIOD_MS ); // in ms, IM must be >= tb

    status = startRanging();
    logg( "startRanging() returned %u", status );
  }

  isInitialized = (status == ErrType::VL53_OK);
}

void Vl53l1::update()
{
  if ( !isInitialized )
    return;

  u8 dataReady = 0;
  checkForDataReady( &dataReady );

  if ( dataReady != 0 )
  {
    u16 Distance;
    getDistance( &Distance );
    lastMeasurementCm = Distance / 10;
    lastMeasurementIsNew = true;
  }

  clearInterrupt();
}

i32 Vl53l1::getDistance()
{
  //logg( "Vl53l1::getDistance()   isResponding %s   isInitialized %s   lastMeasurementIsNew %s   lastMeasurementCm %ld", B2STR(isResponding), B2STR(isInitialized), B2STR(lastMeasurementIsNew), lastMeasurementCm );
  if ( !isResponding )
    return HARDWARE_FAILURE;

  if (! isInitialized )
    return HARDWARE_FAILURE;

  if ( !lastMeasurementIsNew )
    return NO_NEW_DATA;

  lastMeasurementIsNew = false;

  return (lastMeasurementCm < MAX_RANGE_CM)
      ? lastMeasurementCm
      : OUT_OF_RANGE;
}

bool Vl53l1::deviceDetect()
{
  //for ( int addr = 1; addr < 127; ++addr )
  for ( int i = 0; i < 3; ++i )
  {
    //device_address = addr << 1;

    u8 model_id;

    HAL_Delay( 150 );

    ErrType res = readByte( 0x010F, &model_id );
    logg( "Vl53l1::deviceDetect()  res %u   model_id %u", res, model_id );

    if ( res == ErrType::VL53_OK && model_id == 0xEA )
      return true;
  };

  return false;
}
/*
bool Vl53l1::detect()
{
   = busDeviceInit( BUSTYPE_I2C, DEVHW_VL53L1X, 0, OWNER_RANGEFINDER );
  if (  == NULL )
    return false;

  if ( !deviceDetect() )
  {
    busDeviceDeInit();
    return false;
  }

  rangefinder->delayMs = TASK_PERIOD_MS;
  rangefinder->maxRangeCm = MAX_RANGE_CM;
  rangefinder->detectionConeDeciDegrees = DETECTION_CONE_DECIDEGREES;
  rangefinder->detectionConeExtendedDeciDegrees = DETECTION_CONE_DECIDEGREES;

  rangefinder->init = &init;
  rangefinder->update = &update;
  rangefinder->read = &getDistance;

  return true;
}
*/
#endif // USE_VL53L1
