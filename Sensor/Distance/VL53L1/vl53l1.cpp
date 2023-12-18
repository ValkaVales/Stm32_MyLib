#include "vl53l1.h"

#define _I2CWrite(dev, data, size) \
  (busWriteBuf(dev, 0xFF, data, size) ? 0 : -1)

#define _I2CRead(dev, data, size) \
  (busReadBuf(dev, 0xFF, data, size) ? 0 : -1)


Vl53l1_RangeFinder::Vl53l1_RangeFinder()
{
}

Vl53l1_RangeFinder::~Vl53l1_RangeFinder()
{
}


ErrType Vl53l1::WriteMulti( uint16_t index, uint8_t *pdata, uint32_t count )
{
  ErrType Status = VL53L1_ERROR_NONE;

  if ( count > sizeof(_I2CBuffer) - 1 )
    return VL53L1_ERROR_INVALID_PARAMS;

  _I2CBuffer[0] = index>>8;
  _I2CBuffer[1] = index&0xFF;

  memcpy( &_I2CBuffer[2], pdata, count );

  int status_int = _I2CWrite( _I2CBuffer, count + 2 );
  if ( status_int != 0 )
    Status = VL53L1_ERROR_CONTROL_INTERFACE;

  return Status;
}

// the ranging_sensor_comms.dll will take care of the page selection
ErrType Vl53l1::ReadMulti( uint16_t index, uint8_t *pdata, uint32_t count )
{
  ErrType Status = VL53L1_ERROR_NONE;
  int32_t status_int;

  _I2CBuffer[0] = index>>8;
  _I2CBuffer[1] = index&0xFF;
  status_int = _I2CWrite( _I2CBuffer, 2);
  if ( status_int != 0 )
{
    Status = VL53L1_ERROR_CONTROL_INTERFACE;
    goto done;
  }
  status_int = _I2CRead(Dev, pdata, count);
  if ( status_int != 0 )
{
    Status = VL53L1_ERROR_CONTROL_INTERFACE;
  }
done:
  return Status;
}

ErrType Vl53l1::WrByte( uint16_t index, uint8_t data )
{
  ErrType Status = VL53L1_ERROR_NONE;
  int32_t status_int;

  _I2CBuffer[0] = index>>8;
  _I2CBuffer[1] = index&0xFF;
  _I2CBuffer[2] = data;

  status_int = _I2CWrite( _I2CBuffer, 3);
  if ( status_int != 0 )
{
    Status = VL53L1_ERROR_CONTROL_INTERFACE;
  }
  return Status;
}

ErrType Vl53l1::WrWord( uint16_t index, uint16_t data )
{
  ErrType Status = VL53L1_ERROR_NONE;
  int32_t status_int;

  _I2CBuffer[0] = index>>8;
  _I2CBuffer[1] = index&0xFF;
  _I2CBuffer[2] = data >> 8;
  _I2CBuffer[3] = data & 0x00FF;

  status_int = _I2CWrite( _I2CBuffer, 4);
  if ( status_int != 0 )
{
    Status = VL53L1_ERROR_CONTROL_INTERFACE;
  }
  return Status;
}

ErrType Vl53l1::WrDWord( uint16_t index, uint32_t data )
{
  ErrType Status = VL53L1_ERROR_NONE;
  int32_t status_int;
  _I2CBuffer[0] = index>>8;
  _I2CBuffer[1] = index&0xFF;
  _I2CBuffer[2] = (data >> 24) & 0xFF;
  _I2CBuffer[3] = (data >> 16) & 0xFF;
  _I2CBuffer[4] = (data >> 8)  & 0xFF;
  _I2CBuffer[5] = (data >> 0 ) & 0xFF;
  status_int = _I2CWrite( _I2CBuffer, 6);
  if ( status_int != 0 )
{
    Status = VL53L1_ERROR_CONTROL_INTERFACE;
  }
  return Status;
}

ErrType Vl53l1::RdByte( uint16_t index, uint8_t *data )
{
  ErrType Status = VL53L1_ERROR_NONE;
  int32_t status_int;

  _I2CBuffer[0] = index>>8;
  _I2CBuffer[1] = index&0xFF;
  status_int = _I2CWrite( _I2CBuffer, 2);
  if( status_int ){
    Status = VL53L1_ERROR_CONTROL_INTERFACE;
    goto done;
  }
  status_int = _I2CRead(Dev, data, 1);
  if ( status_int != 0 )
{
    Status = VL53L1_ERROR_CONTROL_INTERFACE;
  }
done:
  return Status;
}

ErrType Vl53l1::UpdateByte( uint16_t index, uint8_t AndData, uint8_t OrData )
{
  ErrType Status = VL53L1_ERROR_NONE;
  uint8_t data;

  Status = VL53L1_RdByte(Dev, index, &data);
  if ( Status )
{
    goto done;
  }
  data = (data & AndData) | OrData;
  Status = VL53L1_WrByte(Dev, index, data);
done:
  return Status;
}

ErrType Vl53l1::RdWord( uint16_t index, uint16_t *data )
{
  ErrType Status = VL53L1_ERROR_NONE;
  int32_t status_int;

  _I2CBuffer[0] = index>>8;
  _I2CBuffer[1] = index&0xFF;
  status_int = _I2CWrite( _I2CBuffer, 2);

  if( status_int ){
    Status = VL53L1_ERROR_CONTROL_INTERFACE;
    goto done;
  }
  status_int = _I2CRead(Dev, _I2CBuffer, 2);
  if ( status_int != 0 )
{
    Status = VL53L1_ERROR_CONTROL_INTERFACE;
    goto done;
  }

  *data = ((uint16_t)_I2CBuffer[0]<<8) + (uint16_t)_I2CBuffer[1];
done:
  return Status;
}

ErrType Vl53l1::readU32( uint16_t index, uint32_t *data )
{
  ErrType Status = VL53L1_ERROR_NONE;
  int32_t status_int;

  _I2CBuffer[0] = index>>8;
  _I2CBuffer[1] = index&0xFF;

  status_int = _I2CWrite( _I2CBuffer, 2 );

  if ( status_int != 0 )
  {
    Status = VL53L1_ERROR_CONTROL_INTERFACE;
    return Status;
  }

  status_int = _I2CRead(Dev, _I2CBuffer, 4);
  if ( status_int != 0 )
  {
    Status = VL53L1_ERROR_CONTROL_INTERFACE;
    return Status;
  }

  *data = ((uint32_t)_I2CBuffer[0]<<24) + ((uint32_t)_I2CBuffer[1]<<16) + ((uint32_t)_I2CBuffer[2]<<8) + (uint32_t)_I2CBuffer[3];

  return Status;
}

// ErrType VL53L1X_GetSWVersion(VL53L1X_Version_t *pVersion)
// {
//   ErrType Status = 0;

//   pVersion->major = VL53L1X_IMPLEMENTATION_VER_MAJOR;
//   pVersion->minor = VL53L1X_IMPLEMENTATION_VER_MINOR;
//   pVersion->build = VL53L1X_IMPLEMENTATION_VER_SUB;
//   pVersion->revision = VL53L1X_IMPLEMENTATION_VER_REVISION;
//   return Status;
// }

// ErrType VL53L1X_SetI2CAddress(busDevice_t * dev, uint8_t new_address)
// {
//   ErrType status = 0;

//   status = VL53L1_WrByte(dev, VL53L1_I2C_SLAVE__DEVICE_ADDRESS, new_address >> 1);
//   return status;
// }

ErrType VL53L1X_SensorInit(busDevice_t * dev)
{
  ErrType status = 0;
  uint8_t Addr = 0x00, tmp;

  for (Addr = 0x2D; Addr <= 0x87; Addr++){
    status = VL53L1_WrByte(dev, Addr, VL51L1X_DEFAULT_CONFIGURATION[Addr - 0x2D]);
  }
  status = VL53L1X_StartRanging(dev);
  tmp  = 0;
  while(tmp==0){
      status = VL53L1X_CheckForDataReady(dev, &tmp);
  }
  status = VL53L1X_ClearInterrupt(dev);
  status = VL53L1X_StopRanging(dev);
  status = VL53L1_WrByte(dev, VL53L1_VHV_CONFIG__TIMEOUT_MACROP_LOOP_BOUND, 0x09); /* two bounds VHV */
  status = VL53L1_WrByte(dev, 0x0B, 0 ); /* start VHV from the previous temperature */
  return status;
}

ErrType VL53L1X_ClearInterrupt(busDevice_t * dev)
{
  ErrType status = 0;

  status = VL53L1_WrByte(dev, SYSTEM__INTERRUPT_CLEAR, 0x01);
  return status;
}

// ErrType VL53L1X_SetInterruptPolarity(busDevice_t * dev, uint8_t NewPolarity)
// {
//   uint8_t Temp;
//   ErrType status = 0;

//   status = VL53L1_RdByte(dev, GPIO_HV_MUX__CTRL, &Temp);
//   Temp = Temp & 0xEF;
//   status = VL53L1_WrByte(dev, GPIO_HV_MUX__CTRL, Temp | (!(NewPolarity & 1)) << 4);
//   return status;
// }

ErrType VL53L1X_GetInterruptPolarity(busDevice_t * dev, uint8_t *pInterruptPolarity)
{
  uint8_t Temp;
  ErrType status = 0;

  status = VL53L1_RdByte(dev, GPIO_HV_MUX__CTRL, &Temp);
  Temp = Temp & 0x10;
  *pInterruptPolarity = !(Temp>>4);
  return status;
}

ErrType VL53L1X_StartRanging(busDevice_t * dev)
{
  ErrType status = 0;

  status = VL53L1_WrByte(dev, SYSTEM__MODE_START, 0x40 );  /* Enable VL53L1X */
  return status;
}

ErrType VL53L1X_StopRanging(busDevice_t * dev)
{
  ErrType status = 0;

  status = VL53L1_WrByte(dev, SYSTEM__MODE_START, 0x00 );  /* Disable VL53L1X */
  return status;
}

ErrType VL53L1X_CheckForDataReady(busDevice_t * dev, uint8_t *isDataReady)
{
  uint8_t Temp;
  uint8_t IntPol;
  ErrType status = 0;

  status = VL53L1X_GetInterruptPolarity(dev, &IntPol);
  status = VL53L1_RdByte(dev, GPIO__TIO_HV_STATUS, &Temp);
  /* Read in the register to check if a new value is available */
  if ( status == 0){
    if ( (Temp & 1) == IntPol)
      *isDataReady = 1;
    else
      *isDataReady = 0;
  }
  return status;
}

ErrType VL53L1X_SetTimingBudgetInMs(busDevice_t * dev, uint16_t TimingBudgetInMs)
{
  uint16_t DM;
  ErrType  status=0;

  status = VL53L1X_GetDistanceMode(dev, &DM);
  if ( DM == 0)
    return 1;
  else if ( DM == 1 )
{ /* Short DistanceMode */
    switch (TimingBudgetInMs )
{
    case 15: /* only available in short distance mode */
      VL53L1_WrWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_A_HI,
          0x01D);
      VL53L1_WrWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_B_HI,
          0x0027);
      break;
    case 20:
      VL53L1_WrWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_A_HI,
          0x0051);
      VL53L1_WrWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_B_HI,
          0x006E);
      break;
    case 33:
      VL53L1_WrWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_A_HI,
          0x00D6);
      VL53L1_WrWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_B_HI,
          0x006E);
      break;
    case 50:
      VL53L1_WrWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_A_HI,
          0x1AE);
      VL53L1_WrWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_B_HI,
          0x01E8);
      break;
    case 100:
      VL53L1_WrWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_A_HI,
          0x02E1);
      VL53L1_WrWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_B_HI,
          0x0388);
      break;
    case 200:
      VL53L1_WrWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_A_HI,
          0x03E1);
      VL53L1_WrWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_B_HI,
          0x0496);
      break;
    case 500:
      VL53L1_WrWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_A_HI,
          0x0591);
      VL53L1_WrWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_B_HI,
          0x05C1);
      break;
    default:
      status = 1;
      break;
    }
  } else {
    switch (TimingBudgetInMs )
{
    case 20:
      VL53L1_WrWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_A_HI,
          0x001E);
      VL53L1_WrWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_B_HI,
          0x0022);
      break;
    case 33:
      VL53L1_WrWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_A_HI,
          0x0060 );
      VL53L1_WrWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_B_HI,
          0x006E);
      break;
    case 50:
      VL53L1_WrWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_A_HI,
          0x00AD);
      VL53L1_WrWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_B_HI,
          0x00C6);
      break;
    case 100:
      VL53L1_WrWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_A_HI,
          0x01CC);
      VL53L1_WrWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_B_HI,
          0x01EA);
      break;
    case 200:
      VL53L1_WrWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_A_HI,
          0x02D9);
      VL53L1_WrWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_B_HI,
          0x02F8);
      break;
    case 500:
      VL53L1_WrWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_A_HI,
          0x048F);
      VL53L1_WrWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_B_HI,
          0x04A4);
      break;
    default:
      status = 1;
      break;
    }
  }
  return status;
}

ErrType VL53L1X_GetTimingBudgetInMs(busDevice_t * dev, uint16_t *pTimingBudget)
{
  uint16_t Temp;
  ErrType status = 0;

  status = VL53L1_RdWord(dev, RANGE_CONFIG__TIMEOUT_MACROP_A_HI, &Temp);
  switch (Temp )
{
    case 0x001D :
      *pTimingBudget = 15;
      break;
    case 0x0051 :
    case 0x001E :
      *pTimingBudget = 20;
      break;
    case 0x00D6 :
    case 0x0060 :
      *pTimingBudget = 33;
      break;
    case 0x1AE :
    case 0x00AD :
      *pTimingBudget = 50;
      break;
    case 0x02E1 :
    case 0x01CC :
      *pTimingBudget = 100;
      break;
    case 0x03E1 :
    case 0x02D9 :
      *pTimingBudget = 200;
      break;
    case 0x0591 :
    case 0x048F :
      *pTimingBudget = 500;
      break;
    default:
      status = 1;
      *pTimingBudget = 0;
  }
  return status;
}

ErrType VL53L1X_SetDistanceMode(busDevice_t * dev, uint16_t DM)
{
  uint16_t TB;
  ErrType status = 0;

  status = VL53L1X_GetTimingBudgetInMs(dev, &TB);
  if ( status != 0)
    return 1;
  switch (DM )
{
  case 1:
    status = VL53L1_WrByte(dev, PHASECAL_CONFIG__TIMEOUT_MACROP, 0x14);
    status = VL53L1_WrByte(dev, RANGE_CONFIG__VCSEL_PERIOD_A, 0x07);
    status = VL53L1_WrByte(dev, RANGE_CONFIG__VCSEL_PERIOD_B, 0x05);
    status = VL53L1_WrByte(dev, RANGE_CONFIG__VALID_PHASE_HIGH, 0x38);
    status = VL53L1_WrWord(dev, SD_CONFIG__WOI_SD0, 0x0705);
    status = VL53L1_WrWord(dev, SD_CONFIG__INITIAL_PHASE_SD0, 0x0606);
    break;
  case 2:
    status = VL53L1_WrByte(dev, PHASECAL_CONFIG__TIMEOUT_MACROP, 0x0A);
    status = VL53L1_WrByte(dev, RANGE_CONFIG__VCSEL_PERIOD_A, 0x0F);
    status = VL53L1_WrByte(dev, RANGE_CONFIG__VCSEL_PERIOD_B, 0x0D);
    status = VL53L1_WrByte(dev, RANGE_CONFIG__VALID_PHASE_HIGH, 0xB8);
    status = VL53L1_WrWord(dev, SD_CONFIG__WOI_SD0, 0x0F0D);
    status = VL53L1_WrWord(dev, SD_CONFIG__INITIAL_PHASE_SD0, 0x0E0E);
    break;
  default:
    status = 1;
    break;
  }

  if ( status == 0)
    status = VL53L1X_SetTimingBudgetInMs(dev, TB);
  return status;
}

ErrType VL53L1X_GetDistanceMode(busDevice_t * dev, uint16_t *DM)
{
  uint8_t TempDM, status=0;

  status = VL53L1_RdByte(dev,PHASECAL_CONFIG__TIMEOUT_MACROP, &TempDM);
  if ( TempDM == 0x14)
    *DM=1;
  if(TempDM == 0x0A)
    *DM=2;
  return status;
}

ErrType VL53L1X_SetInterMeasurementInMs(busDevice_t * dev, uint32_t InterMeasMs)
{
  uint16_t ClockPLL;
  ErrType status = 0;

  status = VL53L1_RdWord(dev, VL53L1_RESULT__OSC_CALIBRATE_VAL, &ClockPLL);
  ClockPLL = ClockPLL&0x3FF;
  VL53L1_WrDWord(dev, VL53L1_SYSTEM__INTERMEASUREMENT_PERIOD,
      (uint32_t)(ClockPLL * InterMeasMs * 1.075));
  return status;

}

// ErrType VL53L1X_GetInterMeasurementInMs(busDevice_t * dev, uint16_t *pIM)
// {
//   uint16_t ClockPLL;
//   ErrType status = 0;
//   uint32_t tmp;

//   status = VL53L1_RdDWord(dev,VL53L1_SYSTEM__INTERMEASUREMENT_PERIOD, &tmp);
//   *pIM = (uint16_t)tmp;
//   status = VL53L1_RdWord(dev, VL53L1_RESULT__OSC_CALIBRATE_VAL, &ClockPLL);
//   ClockPLL = ClockPLL&0x3FF;
//   *pIM= (uint16_t)(*pIM/(ClockPLL*1.065));
//   return status;
// }

// ErrType VL53L1X_BootState(busDevice_t * dev, uint8_t *state)
// {
//   ErrType status = 0;
//   uint8_t tmp = 0;

//   status = VL53L1_RdByte(dev,VL53L1_FIRMWARE__SYSTEM_STATUS, &tmp);
//   *state = tmp;
//   return status;
// }

// ErrType VL53L1X_GetSensorId(busDevice_t * dev, uint16_t *sensorId)
// {
//   ErrType status = 0;
//   uint16_t tmp = 0;

//   status = VL53L1_RdWord(dev, VL53L1_IDENTIFICATION__MODEL_ID, &tmp);
//   *sensorId = tmp;
//   return status;
// }

ErrType VL53L1X_GetDistance(busDevice_t * dev, uint16_t *distance)
{
  ErrType status = 0;
  uint16_t tmp;

  status = (VL53L1_RdWord(dev,
      VL53L1_RESULT__FINAL_CROSSTALK_CORRECTED_RANGE_MM_SD0, &tmp));
  *distance = tmp;
  return status;
}

// ErrType VL53L1X_GetSignalPerSpad(busDevice_t * dev, uint16_t *signalRate)
// {
//   ErrType status = 0;
//   uint16_t SpNb=1, signal;

//   status = VL53L1_RdWord(dev,
//     VL53L1_RESULT__PEAK_SIGNAL_COUNT_RATE_CROSSTALK_CORRECTED_MCPS_SD0, &signal);
//   status = VL53L1_RdWord(dev,
//     VL53L1_RESULT__DSS_ACTUAL_EFFECTIVE_SPADS_SD0, &SpNb);
//   *signalRate = (uint16_t) (200.0*signal/SpNb);
//   return status;
// }

// ErrType VL53L1X_GetAmbientPerSpad(busDevice_t * dev, uint16_t *ambPerSp)
// {
//   ErrType status = 0;
//   uint16_t AmbientRate, SpNb = 1;

//   status = VL53L1_RdWord(dev, RESULT__AMBIENT_COUNT_RATE_MCPS_SD, &AmbientRate);
//   status = VL53L1_RdWord(dev, VL53L1_RESULT__DSS_ACTUAL_EFFECTIVE_SPADS_SD0, &SpNb);
//   *ambPerSp=(uint16_t) (200.0 * AmbientRate / SpNb);
//   return status;
// }

// ErrType VL53L1X_GetSignalRate(busDevice_t * dev, uint16_t *signal)
// {
//   ErrType status = 0;
//   uint16_t tmp;

//   status = VL53L1_RdWord(dev,
//     VL53L1_RESULT__PEAK_SIGNAL_COUNT_RATE_CROSSTALK_CORRECTED_MCPS_SD0, &tmp);
//   *signal = tmp*8;
//   return status;
// }

// ErrType VL53L1X_GetSpadNb(busDevice_t * dev, uint16_t *spNb)
// {
//   ErrType status = 0;
//   uint16_t tmp;

//   status = VL53L1_RdWord(dev,
//           VL53L1_RESULT__DSS_ACTUAL_EFFECTIVE_SPADS_SD0, &tmp);
//   *spNb = tmp >> 8;
//   return status;
// }

// ErrType VL53L1X_GetAmbientRate(busDevice_t * dev, uint16_t *ambRate)
// {
//   ErrType status = 0;
//   uint16_t tmp;

//   status = VL53L1_RdWord(dev, RESULT__AMBIENT_COUNT_RATE_MCPS_SD, &tmp);
//   *ambRate = tmp*8;
//   return status;
// }

// ErrType VL53L1X_GetRangeStatus(busDevice_t * dev, uint8_t *rangeStatus)
// {
//   ErrType status = 0;
//   uint8_t RgSt;

//   *rangeStatus = 255;
//   status = VL53L1_RdByte(dev, VL53L1_RESULT__RANGE_STATUS, &RgSt);
//   RgSt = RgSt & 0x1F;
//   if ( RgSt < 24)
//     *rangeStatus = status_rtn[RgSt];
//   return status;
// }

// ErrType VL53L1X_GetResult(busDevice_t * dev, VL53L1X_Result_t *pResult)
// {
//   ErrType status = 0;
//   uint8_t Temp[17];
//   uint8_t RgSt = 255;

//   status = VL53L1_ReadMulti(dev, VL53L1_RESULT__RANGE_STATUS, Temp, 17);
//   RgSt = Temp[0] & 0x1F;
//   if ( RgSt < 24)
//     RgSt = status_rtn[RgSt];
//   pResult->Status = RgSt;
//   pResult->Ambient = (Temp[7] << 8 | Temp[8]) * 8;
//   pResult->NumSPADs = Temp[3];
//   pResult->SigPerSPAD = (Temp[15] << 8 | Temp[16]) * 8;
//   pResult->Distance = Temp[13] << 8 | Temp[14];

//   return status;
// }

// ErrType VL53L1X_SetOffset(busDevice_t * dev, int16_t OffsetValue)
// {
//   ErrType status = 0;
//   int16_t Temp;

//   Temp = (OffsetValue*4);
//   VL53L1_WrWord(dev, ALGO__PART_TO_PART_RANGE_OFFSET_MM,
//       (uint16_t)Temp);
//   VL53L1_WrWord(dev, MM_CONFIG__INNER_OFFSET_MM, 0x0 );
//   VL53L1_WrWord(dev, MM_CONFIG__OUTER_OFFSET_MM, 0x0 );
//   return status;
// }

// ErrType  VL53L1X_GetOffset(busDevice_t * dev, int16_t *offset)
// {
//   ErrType status = 0;
//   uint16_t Temp;

//   status = VL53L1_RdWord(dev,ALGO__PART_TO_PART_RANGE_OFFSET_MM, &Temp);
//   Temp = Temp<<3;
//   Temp = Temp>>5;
//   *offset = (int16_t)(Temp);
//   return status;
// }

// ErrType VL53L1X_SetXtalk(busDevice_t * dev, uint16_t XtalkValue)
// {
// /* XTalkValue in count per second to avoid float type */
//   ErrType status = 0;

//   status = VL53L1_WrWord(dev,
//       ALGO__CROSSTALK_COMPENSATION_X_PLANE_GRADIENT_KCPS,
//       0x0000 );
//   status = VL53L1_WrWord(dev, ALGO__CROSSTALK_COMPENSATION_Y_PLANE_GRADIENT_KCPS,
//       0x0000 );
//   status = VL53L1_WrWord(dev, ALGO__CROSSTALK_COMPENSATION_PLANE_OFFSET_KCPS,
//       (XtalkValue<<9)/1000 ); /* * << 9 (7.9 format) and /1000 to convert cps to kpcs */
//   return status;
// }

// ErrType VL53L1X_GetXtalk(busDevice_t * dev, uint16_t *xtalk )
// {
//   ErrType status = 0;

//   status = VL53L1_RdWord(dev,ALGO__CROSSTALK_COMPENSATION_PLANE_OFFSET_KCPS, xtalk);
//   *xtalk = (uint16_t)((*xtalk*1000)>>9); /* * 1000 to convert kcps to cps and >> 9 (7.9 format) */
//   return status;
// }

// ErrType VL53L1X_SetDistanceThreshold(busDevice_t * dev, uint16_t ThreshLow,
//           uint16_t ThreshHigh, uint8_t Window,
//           uint8_t IntOnNoTarget)
// {
//   ErrType status = 0;
//   uint8_t Temp = 0;

//   status = VL53L1_RdByte(dev, SYSTEM__INTERRUPT_CONFIG_GPIO, &Temp);
//   Temp = Temp & 0x47;
//   if ( IntOnNoTarget == 0 )
{
//     status = VL53L1_WrByte(dev, SYSTEM__INTERRUPT_CONFIG_GPIO,
//          (Temp | (Window & 0x07)));
//   } else {
//     status = VL53L1_WrByte(dev, SYSTEM__INTERRUPT_CONFIG_GPIO,
//          ((Temp | (Window & 0x07)) | 0x40));
//   }
//   status = VL53L1_WrWord(dev, SYSTEM__THRESH_HIGH, ThreshHigh);
//   status = VL53L1_WrWord(dev, SYSTEM__THRESH_LOW, ThreshLow);
//   return status;
// }

// ErrType VL53L1X_GetDistanceThresholdWindow(busDevice_t * dev, uint16_t *window)
// {
//   ErrType status = 0;
//   uint8_t tmp;
//   status = VL53L1_RdByte(dev,SYSTEM__INTERRUPT_CONFIG_GPIO, &tmp);
//   *window = (uint16_t)(tmp & 0x7);
//   return status;
// }

// ErrType VL53L1X_GetDistanceThresholdLow(busDevice_t * dev, uint16_t *low)
// {
//   ErrType status = 0;
//   uint16_t tmp;

//   status = VL53L1_RdWord(dev,SYSTEM__THRESH_LOW, &tmp);
//   *low = tmp;
//   return status;
// }

// ErrType VL53L1X_GetDistanceThresholdHigh(busDevice_t * dev, uint16_t *high)
// {
//   ErrType status = 0;
//   uint16_t tmp;

//   status = VL53L1_RdWord(dev,SYSTEM__THRESH_HIGH, &tmp);
//   *high = tmp;
//   return status;
// }

// ErrType VL53L1X_SetROICenter(busDevice_t * dev, uint8_t ROICenter)
// {
//   ErrType status = 0;
//   status = VL53L1_WrByte(dev, ROI_CONFIG__USER_ROI_CENTRE_SPAD, ROICenter);
//   return status;
// }

// ErrType VL53L1X_GetROICenter(busDevice_t * dev, uint8_t *ROICenter)
// {
//   ErrType status = 0;
//   uint8_t tmp;
//   status = VL53L1_RdByte(dev, ROI_CONFIG__USER_ROI_CENTRE_SPAD, &tmp);
//   *ROICenter = tmp;
//   return status;
// }

// ErrType VL53L1X_SetROI(busDevice_t * dev, uint16_t X, uint16_t Y)
// {
//   uint8_t OpticalCenter;
//   ErrType status = 0;

//   status =VL53L1_RdByte(dev, VL53L1_ROI_CONFIG__MODE_ROI_CENTRE_SPAD, &OpticalCenter);
//   if ( X > 16)
//     X = 16;
//   if ( Y > 16)
//     Y = 16;
//   if ( X > 10 || Y > 10){
//     OpticalCenter = 199;
//   }
//   status = VL53L1_WrByte(dev, ROI_CONFIG__USER_ROI_CENTRE_SPAD, OpticalCenter);
//   status = VL53L1_WrByte(dev, ROI_CONFIG__USER_ROI_REQUESTED_GLOBAL_XY_SIZE,
//        (Y - 1) << 4 | (X - 1));
//   return status;
// }

// ErrType VL53L1X_GetROI_XY(busDevice_t * dev, uint16_t *ROI_X, uint16_t *ROI_Y)
// {
//   ErrType status = 0;
//   uint8_t tmp;

//   status = VL53L1_RdByte(dev,ROI_CONFIG__USER_ROI_REQUESTED_GLOBAL_XY_SIZE, &tmp);
//   *ROI_X = ((uint16_t)tmp & 0x0F) + 1;
//   *ROI_Y = (((uint16_t)tmp & 0xF0) >> 4) + 1;
//   return status;
// }

// ErrType VL53L1X_SetSignalThreshold(busDevice_t * dev, uint16_t Signal)
// {
//   ErrType status = 0;

//   VL53L1_WrWord(dev,RANGE_CONFIG__MIN_COUNT_RATE_RTN_LIMIT_MCPS,Signal>>3);
//   return status;
// }

// ErrType VL53L1X_GetSignalThreshold(busDevice_t * dev, uint16_t *signal)
// {
//   ErrType status = 0;
//   uint16_t tmp;

//   status = VL53L1_RdWord(dev,
//         RANGE_CONFIG__MIN_COUNT_RATE_RTN_LIMIT_MCPS, &tmp);
//   *signal = tmp <<3;
//   return status;
// }

// ErrType VL53L1X_SetSigmaThreshold(busDevice_t * dev, uint16_t Sigma)
// {
//   ErrType status = 0;

//   if(Sigma>(0xFFFF>>2)){
//     return 1;
//   }
//   /* 16 bits register 14.2 format */
//   status = VL53L1_WrWord(dev,RANGE_CONFIG__SIGMA_THRESH,Sigma<<2);
//   return status;
// }

// ErrType VL53L1X_GetSigmaThreshold(busDevice_t * dev, uint16_t *sigma)
// {
//   ErrType status = 0;
//   uint16_t tmp;

//   status = VL53L1_RdWord(dev,RANGE_CONFIG__SIGMA_THRESH, &tmp);
//   *sigma = tmp >> 2;
//   return status;

// }

// ErrType VL53L1X_StartTemperatureUpdate(busDevice_t * dev)
// {
//   ErrType status = 0;
//   uint8_t tmp=0;

//   status = VL53L1_WrByte(dev,VL53L1_VHV_CONFIG__TIMEOUT_MACROP_LOOP_BOUND,0x81); /* full VHV */
//   status = VL53L1_WrByte(dev,0x0B,0x92);
//   status = VL53L1X_StartRanging(dev);
//   while(tmp==0){
//     status = VL53L1X_CheckForDataReady(dev, &tmp);
//   }
//   tmp  = 0;
//   status = VL53L1X_ClearInterrupt(dev);
//   status = VL53L1X_StopRanging(dev);
//   status = VL53L1_WrByte(dev, VL53L1_VHV_CONFIG__TIMEOUT_MACROP_LOOP_BOUND, 0x09); /* two bounds VHV */
//   status = VL53L1_WrByte(dev, 0x0B, 0 ); /* start VHV from the previous temperature */
//   return status;
// }


// int8_t VL53L1X_CalibrateOffset(busDevice_t * dev, uint16_t TargetDistInMm, int16_t *offset)
// {
//   uint8_t i, tmp;
//   int16_t AverageDistance = 0;
//   uint16_t distance;
//   ErrType status = 0;

//   status = VL53L1_WrWord(dev, ALGO__PART_TO_PART_RANGE_OFFSET_MM, 0x0 );
//   status = VL53L1_WrWord(dev, MM_CONFIG__INNER_OFFSET_MM, 0x0 );
//   status = VL53L1_WrWord(dev, MM_CONFIG__OUTER_OFFSET_MM, 0x0 );
//   status = VL53L1X_StartRanging(dev); /* Enable VL53L1X sensor */
//   for (i = 0; i < 50; i++ )
{
//     tmp = 0;
//     while (tmp == 0){
//       status = VL53L1X_CheckForDataReady(dev, &tmp);
//     }
//     status = VL53L1X_GetDistance(dev, &distance);
//     status = VL53L1X_ClearInterrupt(dev);
//     AverageDistance = AverageDistance + distance;
//   }
//   status = VL53L1X_StopRanging(dev);
//   AverageDistance = AverageDistance / 50;
//   *offset = TargetDistInMm - AverageDistance;
//   status = VL53L1_WrWord(dev, ALGO__PART_TO_PART_RANGE_OFFSET_MM, *offset*4);
//   return status;
// }

// int8_t VL53L1X_CalibrateXtalk(busDevice_t * dev, uint16_t TargetDistInMm, uint16_t *xtalk)
// {
//   uint8_t i, tmp;
//   float AverageSignalRate = 0;
//   float AverageDistance = 0;
//   float AverageSpadNb = 0;
//   uint16_t distance = 0, spadNum;
//   uint16_t sr;
//   ErrType status = 0;
//   uint32_t calXtalk;

//   status = VL53L1_WrWord(dev, 0x0016,0 );
//   status = VL53L1X_StartRanging(dev);
//   for (i = 0; i < 50; i++ )
{
//     tmp = 0;
//     while (tmp == 0){
//       status = VL53L1X_CheckForDataReady(dev, &tmp);
//     }
//     status= VL53L1X_GetSignalRate(dev, &sr);
//     status= VL53L1X_GetDistance(dev, &distance);
//     status = VL53L1X_ClearInterrupt(dev);
//     AverageDistance = AverageDistance + distance;
//     status = VL53L1X_GetSpadNb(dev, &spadNum);
//     AverageSpadNb = AverageSpadNb + spadNum;
//     AverageSignalRate =
//       AverageSignalRate + sr;
//   }
//   status = VL53L1X_StopRanging(dev);
//   AverageDistance = AverageDistance / 50;
//   AverageSpadNb = AverageSpadNb / 50;
//   AverageSignalRate = AverageSignalRate / 50;
//   /* Calculate Xtalk value */
//   calXtalk = (uint16_t)(512*(AverageSignalRate*(1-(AverageDistance/TargetDistInMm)))/AverageSpadNb);
//   *xtalk = (uint16_t)((calXtalk*1000)>>9);
//   status = VL53L1_WrWord(dev, 0x0016, (uint16_t)calXtalk);
//   return status;
// }

void vl53l1x_Init(rangefinderDev_t * rangefinder)
{
  ErrType status = VL53L1_ERROR_NONE;
  isInitialized = false;
  status = VL53L1X_SensorInit(rangefinder->busDev);
  if ( status == VL53L1_ERROR_NONE )
{
    VL53L1X_SetDistanceMode(rangefinder->busDev, 2); /* 1=short, 2=long */
    VL53L1X_SetTimingBudgetInMs(rangefinder->busDev, 33); /* in ms possible values [20, 50, 100, 200, 500] */
    VL53L1X_SetInterMeasurementInMs(rangefinder->busDev, RANGEFINDER_VL53L1X_TASK_PERIOD_MS); /* in ms, IM must be > = TB */
    status = VL53L1X_StartRanging(rangefinder->busDev);
  }
  isInitialized = (status == VL53L1_ERROR_NONE);
}

void vl53l1x_Update(rangefinderDev_t * rangefinder)
{
  uint16_t Distance;
  uint8_t dataReady;

  if ( !isInitialized )
{
    return;
  }

  VL53L1X_CheckForDataReady(rangefinder->busDev, &dataReady);
  if ( dataReady != 0 )
{
    VL53L1X_GetDistance(rangefinder->busDev, &Distance);
    lastMeasurementCm = Distance / 10;
    lastMeasurementIsNew = true;
  }
  VL53L1X_ClearInterrupt(rangefinder->busDev);
}

int32_t vl53l1x_GetDistance(rangefinderDev_t *dev)
{
  UNUSED(dev);

  if ( isResponding && isInitialized )
{
    if ( lastMeasurementIsNew )
{
      lastMeasurementIsNew = false;
      return (lastMeasurementCm < VL53L1X_MAX_RANGE_CM) ? lastMeasurementCm : RANGEFINDER_OUT_OF_RANGE;
    }
    else {
      return RANGEFINDER_NO_NEW_DATA;
    }
  }
  else {
    return RANGEFINDER_HARDWARE_FAILURE;
  }
}

bool deviceDetect()
{
  for (int retry = 0; retry < 5; retry++ )
{
    uint8_t model_id;

    delay( 150 );

    ErrType err = VL53L1_RdByte(busDev, 0x010F, &model_id);
    if ( err == 0 && model_id == 0xEA )
{
      return true;
    }
  };

  return false;
}

bool vl53l1xDetect(rangefinderDev_t * rangefinder)
{
  rangefinder->busDev = busDeviceInit(BUSTYPE_I2C, DEVHW_VL53L1X, 0, OWNER_RANGEFINDER);
  if ( rangefinder->busDev == NULL )
{
    return false;
  }

  if ( !deviceDetect(rangefinder->busDev) )
  {
    busDeviceDeInit(rangefinder->busDev);
    return false;
  }

  rangefinder->delayMs = RANGEFINDER_VL53L1X_TASK_PERIOD_MS;
  rangefinder->maxRangeCm = VL53L1X_MAX_RANGE_CM;
  rangefinder->detectionConeDeciDegrees = VL53L1X_DETECTION_CONE_DECIDEGREES;
  rangefinder->detectionConeExtendedDeciDegrees = VL53L1X_DETECTION_CONE_DECIDEGREES;

  rangefinder->init = &vl53l1x_Init;
  rangefinder->update = &vl53l1x_Update;
  rangefinder->read = &vl53l1x_GetDistance;

  return true;
}

