#include "vl53l1.h"


#define _I2CWrite( data, size ) \
  (busWriteBuf( 0xff, data, size ) ? 0 : -1)

#define _I2CRead( data, size ) \
  (busReadBuf( 0xff, data, size ) ? 0 : -1)


Vl53l1_RangeFinder::Vl53l1_RangeFinder()
{
}

Vl53l1_RangeFinder::~Vl53l1_RangeFinder()
{
}


ErrType Vl53l1::writeBytes( u16 index, u8 *pdata, u32 count )
{
  if ( count > sizeof(_I2CBuffer) - 1 )
    return VL53L1_ERROR_INVALID_PARAMS;

  _I2CBuffer[0] = index >> 8;
  _I2CBuffer[1] = index & 0xff;

  memcpy( &_I2CBuffer[2], pdata, count );

  if ( _I2CWrite( _I2CBuffer, count + 2 ) )
    return VL53L1_ERROR_CONTROL_INTERFACE;

  return VL53L1_ERROR_NONE;
}

// the ranging_sensor_comms.dll will take care of the page selection
ErrType Vl53l1::readBytes( u16 index, u8 *pdata, u32 count )
{
  _I2CBuffer[0] = index >> 8;
  _I2CBuffer[1] = index & 0xff;

  if ( _I2CWrite( _I2CBuffer, 2 ) )
    return VL53L1_ERROR_CONTROL_INTERFACE;

  if ( _I2CRead( pdata, count ) )
    return VL53L1_ERROR_CONTROL_INTERFACE;

  return VL53L1_ERROR_NONE;
}

ErrType Vl53l1::writeByte( u16 index, u8 data )
{
  _I2CBuffer[0] = index >> 8;
  _I2CBuffer[1] = index & 0xff;
  _I2CBuffer[2] = data;

  if ( _I2CWrite( _I2CBuffer, 3 ) )
    return VL53L1_ERROR_CONTROL_INTERFACE;

  return VL53L1_ERROR_NONE;
}

ErrType Vl53l1::writeWord( u16 index, u16 data )
{
  _I2CBuffer[0] = index >> 8;
  _I2CBuffer[1] = index & 0xff;
  _I2CBuffer[2] = data >> 8;
  _I2CBuffer[3] = data & 0x00FF;

  if ( _I2CWrite( _I2CBuffer, 4 ) )
    status = VL53L1_ERROR_CONTROL_INTERFACE;

  return VL53L1_ERROR_NONE;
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
    return VL53L1_ERROR_CONTROL_INTERFACE;

  return VL53L1_ERROR_NONE;
}

ErrType Vl53l1::readByte( u16 index, u8 *data )
{
  _I2CBuffer[0] = index >> 8;
  _I2CBuffer[1] = index & 0xff;

  if ( _I2CWrite( _I2CBuffer, 2 ) )
    return VL53L1_ERROR_CONTROL_INTERFACE;

  if ( _I2CRead( data, 1 ) )
    return VL53L1_ERROR_CONTROL_INTERFACE;

  return VL53L1_ERROR_NONE;
}

ErrType Vl53l1::updateByte( u16 index, u8 and_data, u8 or_data )
{
  ErrType status = readByte( index, &data );
  if ( status )
    return status;

  u8 data = (data & and_data) | or_data;
  return writeByte( index, data );
}

ErrType Vl53l1::readWord( u16 index, u16 *data )
{
  _I2CBuffer[0] = index >> 8;
  _I2CBuffer[1] = index & 0xff;

  if( _I2CWrite( _I2CBuffer, 2 ) )
    return VL53L1_ERROR_CONTROL_INTERFACE;

  if ( _I2CRead( _I2CBuffer, 2 ) )
    return VL53L1_ERROR_CONTROL_INTERFACE;

  *data = ((u16)_I2CBuffer[0]<<8) + (u16)_I2CBuffer[1];

  return VL53L1_ERROR_NONE;
}

ErrType Vl53l1::readU32( u16 index, u32 *data )
{
  _I2CBuffer[0] = index >> 8;
  _I2CBuffer[1] = index & 0xff;

  if ( _I2CWrite( _I2CBuffer, 2 ) )
    return VL53L1_ERROR_CONTROL_INTERFACE;

  if ( _I2CRead( _I2CBuffer, 4 ) )
    return VL53L1_ERROR_CONTROL_INTERFACE;

  *data = ((u32)_I2CBuffer[0]<<24) + ((u32)_I2CBuffer[1]<<16) + ((u32)_I2CBuffer[2]<<8) + (u32)_I2CBuffer[3];

  return VL53L1_ERROR_NONE;
}

// ErrType Vl53l1::getSWVersion( VL53L1X_Version_t *pVersion )
// {
//   ErrType status = 0;

//   pVersion->major = VL53L1X_IMPLEMENTATION_VER_MAJOR;
//   pVersion->minor = VL53L1X_IMPLEMENTATION_VER_MINOR;
//   pVersion->build = VL53L1X_IMPLEMENTATION_VER_SUB;
//   pVersion->revision = VL53L1X_IMPLEMENTATION_VER_REVISION;
//   return status;
// }

// ErrType Vl53l1::SetI2CAddress( u8 new_address )
// {
//   ErrType status = 0;

//   status = writeByte( VL53L1_I2C_SLAVE__DEVICE_ADDRESS, new_address >> 1);
//   return status;
// }

ErrType Vl53l1::sensorInit()
{
  status = 0;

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

  status = writeByte( VL53L1_VHV_CONFIG__TIMEOUT_MACROP_LOOP_BOUND, 0x09 ); // two bounds VHV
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
//   ErrType status = 0;

//   status = readByte( GPIO_HV_MUX__CTRL, &tmp);
//   tmp = tmp & 0xEF;
//   status = writeByte( GPIO_HV_MUX__CTRL, tmp | (!(interrupt_polarity & 1)) << 4);
//   return status;
// }

ErrType Vl53l1::getInterruptPolarity( u8 *interrupt_polarity )
{
  u8 tmp;
  ErrType status = 0;

  status = readByte( GPIO_HV_MUX__CTRL, &tmp );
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

ErrType Vl53l1::checkForDataReady( u8 *isDataReady )
{
  u8 tmp;
  u8 interrupt_polarity;
  ErrType status = 0;

  status = VL53L1X_getInterruptPolarity( &interrupt_polarity );
  status = readByte( GPIO__TIO_HV_STATUS, &tmp );

  // Read in the register to check if a new value is available
  if ( status == 0 )
  {
    if ( (tmp & 1) == interrupt_polarity )
      *isDataReady = 1;
    else
      *isDataReady = 0;
  }

  return status;
}

ErrType Vl53l1::setTimingBudgetInMs( u16 TimingBudgetInMs)
{
  u16 distance_mode;
  ErrType status = 0;

  status = VL53L1X_getDistanceMode( &distance_mode );
  if ( distance_mode == 0 )
    return 1;

  if ( distance_mode == 1 ) // Short DistanceMode
  {
    switch ( TimingBudgetInMs )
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
      status = 1;
      break;
    }
  } else
  { // Long DistanceMode
    switch ( TimingBudgetInMs )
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
      status = 1;
      break;
    }
  }

  return status;
}

ErrType Vl53l1::getTimingBudgetInMs( u16 *pTimingBudget )
{
  u16 tmp;
  ErrType status = readWord( RANGE_CONFIG__TIMEOUT_MACROP_A_HI, &tmp );

  switch ( tmp )
  {
  case 0x001D:
    *pTimingBudget = 15;
    break;
  case 0x0051:
  case 0x001E:
    *pTimingBudget = 20;
    break;
  case 0x00D6:
  case 0x0060:
    *pTimingBudget = 33;
    break;
  case 0x01AE:
  case 0x00AD:
    *pTimingBudget = 50;
    break;
  case 0x02E1:
  case 0x01CC:
    *pTimingBudget = 100;
    break;
  case 0x03E1:
  case 0x02D9:
    *pTimingBudget = 200;
    break;
  case 0x0591:
  case 0x048F:
    *pTimingBudget = 500;
    break;
  default:
    status = 1;
    *pTimingBudget = 0;
  }

  return status;
}

ErrType Vl53l1::SetDistanceMode( u16 distance_mode )
{
  u16 tb;
  ErrType status = 0;

  status = VL53L1X_getTimingBudgetInMs( &tb );
  if ( status != 0 )
    return 1;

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
    status = 1;
    break;
  }

  if ( status == 0 )
    status = setTimingBudgetInMs( tb );

  return status;
}

ErrType Vl53l1::getDistanceMode( u16 *distance_mode ) // DistanceMode
{
  u8 TempDM, status = 0;

  status = readByte( PHASECAL_CONFIG__TIMEOUT_MACROP, &TempDM );

  if ( TempDM == 0x14 )
    *distance_mode = 1; // TODO

  if ( TempDM == 0x0A )
    *distance_mode = 2;

  return status;
}

ErrType Vl53l1::SetInterMeasurementInMs( u32 InterMeasMs )
{
  u16 clock_pll;
  ErrType status = readWord( VL53L1_RESULT__OSC_CALIBRATE_VAL, &clock_pll );

  clock_pll = clock_pll & 0x03ff;

  u32 k = (u32)((u32)clock_pll * InterMeasMs * 1.075f);
  writeU32( VL53L1_SYSTEM__INTERMEASUREMENT_PERIOD, k );

  return status;
}

// ErrType Vl53l1::getInterMeasurementInMs( u16 *pIM)
// {
//   u16 clock_pll;
//   ErrType status = 0;
//   u32 tmp;

//   status = readU32(VL53L1_SYSTEM__INTERMEASUREMENT_PERIOD, &tmp);
//   *pIM = (u16)tmp;
//   status = readWord( VL53L1_RESULT__OSC_CALIBRATE_VAL, &clock_pll);
//   clock_pll = clock_pll&0x3FF;
//   *pIM= (u16)(*pIM/(clock_pll*1.065f));
//   return status;
// }

// ErrType Vl53l1::BootState( u8 *state)
// {
//   ErrType status = 0;
//   u8 tmp = 0;

//   status = readByte(VL53L1_FIRMWARE__SYSTEM_STATUS, &tmp);
//   *state = tmp;
//   return status;
// }

// ErrType Vl53l1::getSensorId( u16 *sensorId)
// {
//   ErrType status = 0;
//   u16 tmp = 0;

//   status = readWord( VL53L1_IDENTIFICATION__MODEL_ID, &tmp);
//   *sensorId = tmp;
//   return status;
// }

ErrType Vl53l1::getDistance( u16 *distance )
{
  ErrType status = 0;
  u16 tmp;

  status = readWord( VL53L1_RESULT__FINAL_CROSSTALK_CORRECTED_RANGE_MM_SD0, &tmp );
  *distance = tmp;
  return status;
}

// ErrType Vl53l1::getSignalPerSpad( u16 *signalRate )
// {
//   ErrType status = 0;
//   u16 SpNb=1, signal;

//   status = readWord( VL53L1_RESULT__PEAK_SIGNAL_COUNT_RATE_CROSSTALK_CORRECTED_MCPS_SD0, &signal );
//   status = readWord( VL53L1_RESULT__DSS_ACTUAL_EFFECTIVE_SPADS_SD0, &SpNb );
//   *signalRate = (u16) (200.0*signal/SpNb);
//   return status;
// }

// ErrType Vl53l1::getAmbientPerSpad( u16 *ambPerSp )
// {
//   ErrType status = 0;
//   u16 AmbientRate, SpNb = 1;

//   status = readWord( RESULT__AMBIENT_COUNT_RATE_MCPS_SD, &AmbientRate );
//   status = readWord( VL53L1_RESULT__DSS_ACTUAL_EFFECTIVE_SPADS_SD0, &SpNb );
//   *ambPerSp=(u16) (200.0 * AmbientRate / SpNb);
//   return status;
// }

// ErrType Vl53l1::getSignalRate( u16 *signal )
// {
//   ErrType status = 0;
//   u16 tmp;

//   status = readWord( VL53L1_RESULT__PEAK_SIGNAL_COUNT_RATE_CROSSTALK_CORRECTED_MCPS_SD0, &tmp );
//   *signal = tmp*8;
//   return status;
// }

// ErrType Vl53l1::getSpadNb( u16 *spNb )
// {
//   ErrType status = 0;
//   u16 tmp;

//   status = readWord( VL53L1_RESULT__DSS_ACTUAL_EFFECTIVE_SPADS_SD0, &tmp );
//   *spNb = tmp >> 8;
//   return status;
// }

// ErrType Vl53l1::getAmbientRate( u16 *amb_rate )
// {
//   ErrType status = 0;
//   u16 tmp;

//   status = readWord( RESULT__AMBIENT_COUNT_RATE_MCPS_SD, &tmp );
//   *amb_rate = tmp * 8;
//   return status;
// }

// ErrType Vl53l1::getRangeStatus( u8 *range_status )
// {
//   ErrType status = 0;
//   u8 RgSt;

//   *range_status = 255;
//   status = readByte( VL53L1_RESULT__RANGE_STATUS, &RgSt );
//   RgSt = RgSt & 0x1F;
//   if ( RgSt < 24 )
//     *range_status = status_rtn[RgSt];
//   return status;
// }

// ErrType Vl53l1::getResult( VL53L1X_Result_t *result )
// {
//   ErrType status = 0;
//   u8 tmp[17];
//   u8 RgSt = 255;

//   status = VL53L1_ReadMulti( VL53L1_RESULT__RANGE_STATUS, tmp, 17 );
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
//   ErrType status = 0;
//   i16 tmp;

//   tmp = (OffsetValue*4);
//   writeWord( ALGO__PART_TO_PART_RANGE_OFFSET_MM, (u16)tmp );
//   writeWord( MM_CONFIG__INNER_OFFSET_MM, 0x0 );
//   writeWord( MM_CONFIG__OUTER_OFFSET_MM, 0x0 );
//   return status;
// }

// ErrType Vl53l1::getOffset( i16 *offset )
// {
//   ErrType status = 0;
//   u16 tmp;

//   status = readWord(ALGO__PART_TO_PART_RANGE_OFFSET_MM, &tmp );
//   tmp = tmp<<3;
//   tmp = tmp>>5;
//   *offset = (i16)(tmp);
//   return status;
// }

// ErrType Vl53l1::SetXtalk( u16 XtalkValue )
// {
// // XTalkValue in count per second to avoid float type
//   ErrType status = 0;

//   status = writeWord( ALGO__CROSSTALK_COMPENSATION_X_PLANE_GRADIENT_KCPS, 0x0000 );
//   status = writeWord( ALGO__CROSSTALK_COMPENSATION_Y_PLANE_GRADIENT_KCPS, 0x0000 );
//   status = writeWord( ALGO__CROSSTALK_COMPENSATION_PLANE_OFFSET_KCPS, (XtalkValue<<9)/1000 ); // * << 9 (7.9 format) and /1000 to convert cps to kpcs
//   return status;
// }

// ErrType Vl53l1::getXtalk( u16 *xtalk )
// {
//   ErrType status = 0;

//   status = readWord( ALGO__CROSSTALK_COMPENSATION_PLANE_OFFSET_KCPS, xtalk );
//   *xtalk = (u16)((*xtalk*1000)>>9); // * 1000 to convert kcps to cps and >> 9 (7.9 format)
//   return status;
// }

// ErrType Vl53l1::SetDistanceThreshold( u16 ThreshLow,
//           u16 ThreshHigh, u8 Window,
//           u8 IntOnNoTarget)
// {
//   ErrType status = 0;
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
//   ErrType status = 0;
//   u8 tmp;
//   status = readByte( SYSTEM__INTERRUPT_CONFIG_GPIO, &tmp );
//   *window = (u16)(tmp & 0x7);
//   return status;
// }

// ErrType Vl53l1::getDistanceThresholdLow( u16 *low )
// {
//   ErrType status = 0;
//   u16 tmp;

//   status = readWord( SYSTEM__THRESH_LOW, &tmp );
//   *low = tmp;
//   return status;
// }

// ErrType Vl53l1::getDistanceThresholdHigh( u16 *high )
// {
//   ErrType status = 0;
//   u16 tmp;

//   status = readWord( SYSTEM__THRESH_HIGH, &tmp );
//   *high = tmp;
//   return status;
// }

// ErrType Vl53l1::setROICenter( u8 ROICenter )
// {
//   ErrType status = 0;
//   status = writeByte( ROI_CONFIG__USER_ROI_CENTRE_SPAD, ROICenter );
//   return status;
// }

// ErrType Vl53l1::getROICenter( u8 *ROICenter )
// {
//   ErrType status = 0;
//   u8 tmp;
//   status = readByte( ROI_CONFIG__USER_ROI_CENTRE_SPAD, &tmp );
//   *ROICenter = tmp;
//   return status;
// }

// ErrType Vl53l1::setROI( u16 X, u16 Y )
// {
//   u8 OpticalCenter;
//   ErrType status = 0;

//   status = readByte( VL53L1_ROI_CONFIG__MODE_ROI_CENTRE_SPAD, &OpticalCenter );
//   if ( X > 16)
//     X = 16;
//   if ( Y > 16)
//     Y = 16;
//   if ( X > 10 || Y > 10){
//     OpticalCenter = 199;
//   }
//   status = writeByte( ROI_CONFIG__USER_ROI_CENTRE_SPAD, OpticalCenter );
//   status = writeByte( ROI_CONFIG__USER_ROI_REQUESTED_GLOBAL_XY_SIZE,
//        (Y - 1) << 4 | (X - 1));
//   return status;
// }

// ErrType Vl53l1::getROI_XY( u16 *roi_x, u16 *roi_y )
// {
//   ErrType status = 0;
//   u8 tmp;

//   status = readByte( ROI_CONFIG__USER_ROI_REQUESTED_GLOBAL_XY_SIZE, &tmp );
//   *roi_x = ((u16)tmp & 0x0F) + 1;
//   *roi_y = (((u16)tmp & 0xF0) >> 4) + 1;
//   return status;
// }

// ErrType Vl53l1::setSignalThreshold( u16 Signal )
// {
//   ErrType status = 0;

//   writeWord( RANGE_CONFIG__MIN_COUNT_RATE_RTN_LIMIT_MCPS,Signal >> 3 );
//   return status;
// }

// ErrType Vl53l1::getSignalThreshold( u16 *signal )
// {
//   ErrType status = 0;
//   u16 tmp;

//   status = readWord( RANGE_CONFIG__MIN_COUNT_RATE_RTN_LIMIT_MCPS, &tmp );
//   *signal = tmp <<3;
//   return status;
// }

// ErrType Vl53l1::setSigmaThreshold( u16 Sigma )
// {
//   ErrType status = 0;

//   if(Sigma>(0xFFFF>>2)){
//     return 1;
//   }
//   // 16 bits register 14.2 format
//   status = writeWord( RANGE_CONFIG__SIGMA_THRESH,Sigma << 2 );
//   return status;
// }

// ErrType Vl53l1::getSigmaThreshold( u16 *sigma)
// {
//   ErrType status = 0;
//   u16 tmp;

//   status = readWord( RANGE_CONFIG__SIGMA_THRESH, &tmp );
//   *sigma = tmp >> 2;
//   return status;

// }

// ErrType Vl53l1::StartTemperatureUpdate()
// {
//   ErrType status = 0;
//   u8 tmp=0;

//   status = writeByte( VL53L1_VHV_CONFIG__TIMEOUT_MACROP_LOOP_BOUND, 0x81 ); // full VHV
//   status = writeByte( 0x0B,0x92);
//   status = startRanging();
//   while ( tmp == 0 )
//     status = checkForDataReady( &tmp );
//   tmp  = 0;
//   status = clearInterrupt();
//   status = stopRanging();
//   status = writeByte( VL53L1_VHV_CONFIG__TIMEOUT_MACROP_LOOP_BOUND, 0x09 ); // two bounds VHV
//   status = writeByte( 0x0B, 0 ); // start VHV from the previous temperature
//   return status;
// }


// int8_t VL53L1X_CalibrateOffset( u16 target_distance_in_mm, i16 *offset )
// {
//   u8 i, tmp;
//   i16 average_distance = 0;
//   u16 distance;
//   ErrType status = 0;

//   status = writeWord( ALGO__PART_TO_PART_RANGE_OFFSET_MM, 0x0 );
//   status = writeWord( MM_CONFIG__INNER_OFFSET_MM, 0x0 );
//   status = writeWord( MM_CONFIG__OUTER_OFFSET_MM, 0x0 );
//   status = startRanging(); // Enable VL53L1X sensor
//   for (i = 0; i < 50; i++ )
{
//     tmp = 0;
//     while (tmp == 0){
//       status = checkForDataReady( &tmp );
//     }
//     status = VL53L1X_getDistance( &distance );
//     status = clearInterrupt();
//     average_distance = average_distance + distance;
//   }
//   status = stopRanging();
//   average_distance = average_distance / 50;
//   *offset = target_distance_in_mm - average_distance;
//   status = writeWord( ALGO__PART_TO_PART_RANGE_OFFSET_MM, *offset*4 );
//   return status;
// }

// int8_t VL53L1X_CalibrateXtalk( u16 target_distance_in_mm, u16 *xtalk )
// {
//   u8 i, tmp;
//   float AverageSignalRate = 0;
//   float average_distance = 0;
//   float AverageSpadNb = 0;
//   u16 distance = 0, spadNum;
//   u16 sr;
//   ErrType status = 0;
//   u32 calXtalk;

//   status = writeWord( 0x0016,0 );
//   status = startRanging();
//   for (i = 0; i < 50; i++ )
{
//     tmp = 0;
//     while (tmp == 0){
//       status = checkForDataReady( &tmp);
//     }
//     status= VL53L1X_getSignalRate( &sr);
//     status= VL53L1X_getDistance( &distance);
//     status = clearInterrupt();
//     average_distance = average_distance + distance;
//     status = VL53L1X_getSpadNb( &spadNum);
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

void init()
{
  ErrType status = VL53L1_ERROR_NONE;
  isInitialized = false;

  status = sensorInit();

  if ( status == VL53L1_ERROR_NONE )
  {
    setDistanceMode( 2 ); // 1=short, 2=long
    setTimingBudgetInMs( 33 ); // in ms possible values [20, 50, 100, 200, 500]
    setInterMeasurementInMs( RANGEFINDER_VL53L1X_TASK_PERIOD_MS ); // in ms, IM must be >= tb

    status = startRanging();
  }

  isInitialized = (status == VL53L1_ERROR_NONE);
}

void update()
{
  u16 Distance;
  u8 dataReady;

  if ( !isInitialized )
    return;

  checkForDataReady( &dataReady );

  if ( dataReady != 0 )
  {
    getDistance( &Distance );
    lastMeasurementCm = Distance / 10;
    lastMeasurementIsNew = true;
  }

  clearInterrupt();
}

i32 getDistance()
{
  if ( !isResponding )
    return RANGEFINDER_HARDWARE_FAILURE;

  if (! isInitialized )
    return RANGEFINDER_HARDWARE_FAILURE;

  if ( !lastMeasurementIsNew )
    return RANGEFINDER_NO_NEW_DATA;

  lastMeasurementIsNew = false;

  return (lastMeasurementCm < VL53L1X_MAX_RANGE_CM)
      ? lastMeasurementCm
      : RANGEFINDER_OUT_OF_RANGE;
}

bool deviceDetect()
{
  for (int retry = 0; retry < 5; retry++ )
  {
    u8 model_id;

    delay( 150 );

    ErrType err = readByte( busDev, 0x010F, &model_id );
    if ( err == 0 && model_id == 0xEA )
      return true;
  };

  return false;
}

bool vl53l1xDetect()
{
   = busDeviceInit( BUSTYPE_I2C, DEVHW_VL53L1X, 0, OWNER_RANGEFINDER );
  if (  == NULL )
    return false;

  if ( !deviceDetect() )
  {
    busDeviceDeInit();
    return false;
  }

  rangefinder->delayMs = RANGEFINDER_VL53L1X_TASK_PERIOD_MS;
  rangefinder->maxRangeCm = VL53L1X_MAX_RANGE_CM;
  rangefinder->detectionConeDeciDegrees = VL53L1X_DETECTION_CONE_DECIDEGREES;
  rangefinder->detectionConeExtendedDeciDegrees = VL53L1X_DETECTION_CONE_DECIDEGREES;

  rangefinder->init = &init;
  rangefinder->update = &update;
  rangefinder->read = &getDistance;

  return true;
}

