#include "vl53l0.h"
#include "vl53l0_consts.h"
#include "Timer/cur_time.h"

// Based on https://github.com/stm32duino/VL53L0X/blob/main/src/vl53l0x_class.cpp

#ifdef USE_VL53L0

#define SINGLE_MEASUREMENT_MODE
#define LONG_RANGE

#define writeReg16(a,b) (b)
#define writeReg32(a,b) (b)
#define readReg16(a) 0
#define writeReg(a,b)
#define readReg(a) 0
#define readMulti(a,b,c)
#define writeMulti(a,b,c)



#define setTimeout(timeout)                 {timeoutValueMs = timeout;}
#define getTimeout()                        (timeoutValueMs)
#define startTimeout()                      (timeoutStartMs = curTick())
#define checkTimeoutExpired()               (timeoutValueMs > 0 && ((u16)curTick() - timeoutStartMs) > timeoutValueMs)
#define decodeVcselPeriod(reg_val)          (((reg_val) + 1) << 1)
#define encodeVcselPeriod(period_pclks)     (((period_pclks) >> 1) - 1)
#define calcMacroPeriod(vcsel_period_pclks) ((((u32)2304 * (vcsel_period_pclks) * 1655) + 500) / 1000)



Vl53l0::Vl53l0()
  : lastMeasurementCm     ( OUT_OF_RANGE )
  , lastMeasurementIsNew  ( false )
  , isInitialized         ( false )
  , isResponding          ( true )

  , stopVariable ( 0 )

  , measurementTimingBudgetUs ( 0 )
  , timeoutStartMs            ( 0 )
  , timeoutValueMs            ( 0 )

  , measSteps ( VL53L0_MeasurementSteps::START )
{
}

Vl53l0::~Vl53l0()
{
}



// Convert sequence step timeout from MCLKs to microseconds with given VCSEL period in PCLKs
u32 Vl53l0::timeoutMclksToMicroseconds( u32 timeout_period_mclks, u8 vcsel_period_pclks )
{
  u32 macro_period_ns = calcMacroPeriod( vcsel_period_pclks );
  return ((timeout_period_mclks * macro_period_ns) + (macro_period_ns / 2)) / 1000;
}

// Convert sequence step timeout from microseconds to MCLKs with given VCSEL period in PCLKs
u32 Vl53l0::timeoutMicrosecondsToMclks( u32 timeout_period_us, u8 vcsel_period_pclks )
{
  u32 macro_period_ns = calcMacroPeriod( vcsel_period_pclks );
  return (((timeout_period_us * 1000) + (macro_period_ns / 2)) / macro_period_ns);
}

// Decode sequence step timeout in MCLKs from register value
u32 Vl53l0::decodeTimeout( u16 reg_val )
{
  // format: "(LSByte * 2^MSByte) + 1"
  u32 base = reg_val & 0x00FF;
  u16 k    = reg_val >> 8;

  return (base << k) + 1;
}

// Encode sequence step timeout register value from timeout in MCLKs
u16 Vl53l0::encodeTimeout( u32 timeout_mclks )
{
  // format: "(LSByte * 2^MSByte) + 1"

  if ( timeout_mclks == 0 )
    return 0;

  u32 ls_byte = timeout_mclks - 1;
  u16 ms_byte = 0;

  while ( (ls_byte & 0xFFFFFF00) > 0 )
  {
    ls_byte >>= 1;
    ms_byte++;
  }

  return (ms_byte << 8) | (ls_byte & 0xFF);
}

// Set the return signal rate limit check value in units of MCPS (mega counts per second).
//
// "This represents the amplitude of the signal reflected from the target and detected by the device";
// setting this limit presumably determines the minimum measurement necessary for the sensor to report a valid reading.
//
// Setting a lower limit increases the potential range of the sensor but also seems to increase the likelihood of getting an inaccurate reading
// because of unwanted reflections from objects other than the intended target.
//
// Defaults to 0.25 MCPS as initialized by the ST API and this library.
bool Vl53l0::setSignalRateLimit( float limit_Mcps )
{
  if ( limit_Mcps < 0 || limit_Mcps > 511.99f )
    return false;

  // Q9.7 fixed point format (9 integer bits, 7 fractional bits)
  u16 k = limit_Mcps * (1 << 7);
  writeReg16( REG_FINAL_RANGE_CONFIG_MIN_COUNT_RATE_RTN_LIMIT, k );
  return true;
}

// Get the return signal rate limit check value in MCPS
float Vl53l0::getSignalRateLimit()
{
  u16 k = readReg16( REG_FINAL_RANGE_CONFIG_MIN_COUNT_RATE_RTN_LIMIT );
  return (float)k / (1 << 7);
}

// based on perform_single_ref_calibration()
bool Vl53l0::performSingleRefCalibration( u8 vhv_init_byte )
{
  writeReg( REG_SYSRANGE_START, 0x01 | vhv_init_byte ); // REG_SYSRANGE_MODE_START_STOP

  startTimeout();
  while ( true )
  {
    u8 k = readReg( REG_RESULT_INTERRUPT_STATUS );
    if ( (k & 0x07) != 0 )
      break;

    if ( checkTimeoutExpired() )
      return false;
  }

  writeReg( REG_SYSTEM_INTERRUPT_CLEAR, 0x01 );
  writeReg( REG_SYSRANGE_START, 0x00 );

  return true;
}

// Get sequence step enables
// based on GetSequenceStepEnables()
void Vl53l0::getSequenceStepEnables( VL53L0_SequenceStepEnables * enables )
{
  u8 sequence_config = readReg( REG_SYSTEM_SEQUENCE_CONFIG );

  enables->tcc          = (sequence_config >> 4) & 0x1;
  enables->dss          = (sequence_config >> 3) & 0x1;
  enables->msrc         = (sequence_config >> 2) & 0x1;
  enables->pre_range    = (sequence_config >> 6) & 0x1;
  enables->final_range  = (sequence_config >> 7) & 0x1;
}

// Get sequence step timeouts.
// based on get_sequence_step_timeout(),
// but gets all timeouts instead of just the requested one, and also stores intermediate values.
void Vl53l0::getSequenceStepTimeouts( VL53L0_SequenceStepEnables const * enables, VL53L0_SequenceStepTimeouts * timeouts )
{
  timeouts->pre_range_vcsel_period_pclks = getVcselPulsePeriod( VL53L0_VcselPeriodType::PreRange );

  timeouts->msrc_dss_tcc_mclks = readReg( REG_MSRC_CONFIG_TIMEOUT_MACROP ) + 1;
  timeouts->msrc_dss_tcc_us = timeoutMclksToMicroseconds( timeouts->msrc_dss_tcc_mclks, timeouts->pre_range_vcsel_period_pclks );

  timeouts->pre_range_mclks = decodeTimeout( readReg16( REG_PRE_RANGE_CONFIG_TIMEOUT_MACROP_HI ) );
  timeouts->pre_range_us = timeoutMclksToMicroseconds( timeouts->pre_range_mclks, timeouts->pre_range_vcsel_period_pclks );

  timeouts->final_range_vcsel_period_pclks = getVcselPulsePeriod( VL53L0_VcselPeriodType::FinalRange );

  timeouts->final_range_mclks = decodeTimeout( readReg16( REG_FINAL_RANGE_CONFIG_TIMEOUT_MACROP_HI ) );

  if ( enables->pre_range )
    timeouts->final_range_mclks -= timeouts->pre_range_mclks;

  timeouts->final_range_us = timeoutMclksToMicroseconds( timeouts->final_range_mclks, timeouts->final_range_vcsel_period_pclks );
}

// Set the measurement timing budget in microseconds, which is the time allowed for one measurement;
// the ST API and this library take care of splitting the timing budget among the sub-steps in the ranging sequence.
// A longer timing budget allows for more accurate measurements.
// Increasing the budget by a factor of N - decreases the range measurement standard deviation by a factor of sqrt(N).
// Defaults to about 33 milliseconds; the minimum is 20 ms.
// based on set_measurement_timing_budget_micro_seconds()
bool Vl53l0::setMeasurementTimingBudget( u32 budget_us )
{
  VL53L0_SequenceStepEnables enables;
  VL53L0_SequenceStepTimeouts timeouts;

  const u16 StartOverhead      = 1320; // note that this is different than the value in get_
  const u16 EndOverhead        = 960;
  const u16 MsrcOverhead       = 660;
  const u16 TccOverhead        = 590;
  const u16 DssOverhead        = 690;
  const u16 PreRangeOverhead   = 660;
  const u16 FinalRangeOverhead = 550;

  u32 const MinTimingBudget = 20000;

  if ( budget_us < MinTimingBudget)
    return false;

  u32 used_budget_us = StartOverhead + EndOverhead;

  getSequenceStepEnables(&enables);
  getSequenceStepTimeouts(&enables, &timeouts);

  if ( enables.tcc )
    used_budget_us += (timeouts.msrc_dss_tcc_us + TccOverhead);

  if ( enables.dss )
    used_budget_us += 2 * (timeouts.msrc_dss_tcc_us + DssOverhead);
  else
  if ( enables.msrc )
    used_budget_us += (timeouts.msrc_dss_tcc_us + MsrcOverhead);

  if ( enables.pre_range )
    used_budget_us += (timeouts.pre_range_us + PreRangeOverhead);

  if ( !enables.final_range )
    return true;

  used_budget_us += FinalRangeOverhead;

  // "Note that the final range timeout is determined by the timing budget and the sum of all other timeouts within the sequence.
  // If there is no room for the final range timeout, then an error will be set.
  // Otherwise the remaining time will be applied to the final range."

  if ( used_budget_us > budget_us ) // Requested timeout too big
    return false;

  u32 final_range_timeout_us = budget_us - used_budget_us;

  // -----------------------------------------------------------
  // set_sequence_step_timeout() begin
  // (SequenceStepId == SEQUENCESTEP_FINAL_RANGE)

  // "For the final range timeout, the pre-range timeout must be added.
  //  To do this both final and pre-range timeouts must be expressed in macro periods MClks
  //  because they have different vcsel periods."

  u32 final_range_timeout_mclks =
      timeoutMicrosecondsToMclks(final_range_timeout_us, timeouts.final_range_vcsel_period_pclks);

  if ( enables.pre_range )
    final_range_timeout_mclks += timeouts.pre_range_mclks;

  writeReg16( REG_FINAL_RANGE_CONFIG_TIMEOUT_MACROP_HI, encodeTimeout( final_range_timeout_mclks ) );

  // set_sequence_step_timeout() end
  // -----------------------------------------------------------

  measurementTimingBudgetUs = budget_us; // store for internal reuse

  return true;
}

// Get the measurement timing budget in microseconds
// based on get_measurement_timing_budget_micro_seconds()
u32 Vl53l0::getMeasurementTimingBudget()
{
  VL53L0_SequenceStepEnables enables;
  VL53L0_SequenceStepTimeouts timeouts;

  const u16 StartOverhead     = 1910; // note that this is different than the value in set_
  const u16 EndOverhead        = 960;
  const u16 MsrcOverhead       = 660;
  const u16 TccOverhead        = 590;
  const u16 DssOverhead        = 690;
  const u16 PreRangeOverhead   = 660;
  const u16 FinalRangeOverhead = 550;

  // "Start and end overhead times always present"
  u32 budget_us = StartOverhead + EndOverhead;

  getSequenceStepEnables(&enables);
  getSequenceStepTimeouts(&enables, &timeouts);

  // Copy-paste from the prev func. TODO
  if ( enables.tcc )
    budget_us += (timeouts.msrc_dss_tcc_us + TccOverhead);

  if (enables.dss)
    budget_us += 2 * (timeouts.msrc_dss_tcc_us + DssOverhead);
  else
  if ( enables.msrc )
    budget_us += (timeouts.msrc_dss_tcc_us + MsrcOverhead);

  if ( enables.pre_range )
    budget_us += (timeouts.pre_range_us + PreRangeOverhead);

  if ( enables.final_range )
    budget_us += (timeouts.final_range_us + FinalRangeOverhead);

  measurementTimingBudgetUs = budget_us; // store for internal reuse
  return budget_us;
}

// Get the VCSEL pulse period in PCLKs for the given period type.
// based on get_vcsel_pulse_period()
u8 Vl53l0::getVcselPulsePeriod( VL53L0_VcselPeriodType type )
{
  switch ( type )
  {
  case VL53L0_VcselPeriodType::PreRange  :    return decodeVcselPeriod( readReg( REG_PRE_RANGE_CONFIG_VCSEL_PERIOD   ) );
  case VL53L0_VcselPeriodType::FinalRange:    return decodeVcselPeriod( readReg( REG_FINAL_RANGE_CONFIG_VCSEL_PERIOD ) );

  default:
      return 255;
  }
}

// Set the VCSEL (vertical cavity surface emitting laser) pulse period for the given period type (pre-range or final range) to the given value in PCLKs.
// Longer periods seem to increase the potential range of the sensor.
// Valid values are (even numbers only):
//  pre:  12 to 18 (initialized default: 14)
//  final: 8 to 14 (initialized default: 10)
// based on set_vcsel_pulse_period()
bool Vl53l0::setVcselPulsePeriod( VL53L0_VcselPeriodType type, u8 period_pclks )
{
  u8 vcsel_period_reg = encodeVcselPeriod( period_pclks );

  VL53L0_SequenceStepEnables enables;
  VL53L0_SequenceStepTimeouts timeouts;

  getSequenceStepEnables( &enables );
  getSequenceStepTimeouts( &enables, &timeouts );

  // "Apply specific settings for the requested clock period"
  // "Re-calculate and apply timeouts, in macro periods"

  // "When the VCSEL period for the pre or final range is changed,
  // the corresponding timeout must be read from the device using the current VCSEL period,
  // then the new VCSEL period can be applied.
  // The timeout then must be written back to the device using the new VCSEL period.
  //
  // For the MSRC timeout, the same applies - this timeout being dependent on the pre-range vcsel period."

  switch ( type )
  {
  case VL53L0_VcselPeriodType::PreRange:
  {
    // "Set phase check limits"
    switch ( period_pclks )
    {
    case 12:  writeReg( REG_PRE_RANGE_CONFIG_VALID_PHASE_HIGH, 0x18 );  break;
    case 14:  writeReg( REG_PRE_RANGE_CONFIG_VALID_PHASE_HIGH, 0x30 );  break;
    case 16:  writeReg( REG_PRE_RANGE_CONFIG_VALID_PHASE_HIGH, 0x40 );  break;
    case 18:  writeReg( REG_PRE_RANGE_CONFIG_VALID_PHASE_HIGH, 0x50 );  break;

    default:
      // invalid period
      return false;
    }

    writeReg( REG_PRE_RANGE_CONFIG_VALID_PHASE_LOW, 0x08 );

    // apply new VCSEL period
    writeReg( REG_PRE_RANGE_CONFIG_VCSEL_PERIOD, vcsel_period_reg );

    // update timeouts

    // set_sequence_step_timeout() begin
    // (SequenceStepId == SEQUENCESTEP_PRE_RANGE)

    u32 new_pre_range_timeout_mclks = timeoutMicrosecondsToMclks( timeouts.pre_range_us, period_pclks );

    writeReg16( REG_PRE_RANGE_CONFIG_TIMEOUT_MACROP_HI, encodeTimeout( new_pre_range_timeout_mclks ) );

    // set_sequence_step_timeout() end

    // set_sequence_step_timeout() begin
    // (SequenceStepId == SEQUENCESTEP_MSRC)

    u32 new_msrc_timeout_mclks = timeoutMicrosecondsToMclks( timeouts.msrc_dss_tcc_us, period_pclks );

    u32 k = (new_msrc_timeout_mclks > 256)
        ? 255
        : (new_msrc_timeout_mclks - 1);

    writeReg( REG_MSRC_CONFIG_TIMEOUT_MACROP, k );

    // set_sequence_step_timeout() end
    break;
  }

  case VL53L0_VcselPeriodType::FinalRange:
  {
    switch (period_pclks)
    {
    case 8:
      writeReg( REG_FINAL_RANGE_CONFIG_VALID_PHASE_HIGH, 0x10 );
      writeReg( REG_FINAL_RANGE_CONFIG_VALID_PHASE_LOW,  0x08 );
      writeReg( REG_GLOBAL_CONFIG_VCSEL_WIDTH, 0x02 );
      writeReg( REG_ALGO_PHASECAL_CONFIG_TIMEOUT, 0x0C );
      writeReg( 0xFF, 0x01 );
      writeReg( REG_ALGO_PHASECAL_LIM, 0x30 );
      writeReg( 0xFF, 0x00 );
      break;

    case 10:
      writeReg( REG_FINAL_RANGE_CONFIG_VALID_PHASE_HIGH, 0x28 );
      writeReg( REG_FINAL_RANGE_CONFIG_VALID_PHASE_LOW,  0x08 );
      writeReg( REG_GLOBAL_CONFIG_VCSEL_WIDTH, 0x03 );
      writeReg( REG_ALGO_PHASECAL_CONFIG_TIMEOUT, 0x09 );
      writeReg( 0xFF, 0x01 );
      writeReg( REG_ALGO_PHASECAL_LIM, 0x20 );
      writeReg( 0xFF, 0x00 );
      break;

    case 12:
      writeReg( REG_FINAL_RANGE_CONFIG_VALID_PHASE_HIGH, 0x38 );
      writeReg( REG_FINAL_RANGE_CONFIG_VALID_PHASE_LOW,  0x08 );
      writeReg( REG_GLOBAL_CONFIG_VCSEL_WIDTH, 0x03 );
      writeReg( REG_ALGO_PHASECAL_CONFIG_TIMEOUT, 0x08 );
      writeReg( 0xFF, 0x01 );
      writeReg( REG_ALGO_PHASECAL_LIM, 0x20 );
      writeReg( 0xFF, 0x00 );
      break;

    case 14:
      writeReg( REG_FINAL_RANGE_CONFIG_VALID_PHASE_HIGH, 0x48 );
      writeReg( REG_FINAL_RANGE_CONFIG_VALID_PHASE_LOW,  0x08 );
      writeReg( REG_GLOBAL_CONFIG_VCSEL_WIDTH, 0x03 );
      writeReg( REG_ALGO_PHASECAL_CONFIG_TIMEOUT, 0x07 );
      writeReg( 0xFF, 0x01 );
      writeReg( REG_ALGO_PHASECAL_LIM, 0x20 );
      writeReg( 0xFF, 0x00 );
      break;

    default:
      // invalid period
      return false;
    }

    // apply new VCSEL period
    writeReg( REG_FINAL_RANGE_CONFIG_VCSEL_PERIOD, vcsel_period_reg );

    // update timeouts

    // set_sequence_step_timeout() begin
    // (SequenceStepId == SEQUENCESTEP_FINAL_RANGE)

    // "For the final range timeout, the pre-range timeout
    //  must be added. To do this both final and pre-range
    //  timeouts must be expressed in macro periods MClks
    //  because they have different vcsel periods."

    u32 new_final_range_timeout_mclks = timeoutMicrosecondsToMclks( timeouts.final_range_us, period_pclks );

    if (enables.pre_range)
      new_final_range_timeout_mclks += timeouts.pre_range_mclks;

    writeReg16( REG_FINAL_RANGE_CONFIG_TIMEOUT_MACROP_HI, encodeTimeout( new_final_range_timeout_mclks ) );
    // set_sequence_step_timeout end
    break;
  }

  default:
    // invalid type
    return false;
  }

  // "Finally, the timing budget must be re-applied"
  setMeasurementTimingBudget( measurementTimingBudgetUs );

  // "Perform the phase calibration. This is needed after changing on vcsel period."
  // perform_phase_calibration() begin

  u8 sequence_config = readReg( REG_SYSTEM_SEQUENCE_CONFIG );
  writeReg( REG_SYSTEM_SEQUENCE_CONFIG, 0x02 );

  performSingleRefCalibration( 0x0 );
  writeReg( REG_SYSTEM_SEQUENCE_CONFIG, sequence_config );

  // perform_phase_calibration() end

  return true;
}

// Get reference SPAD (single photon avalanche diode) count and type
// based on get_info_from_device(),
// but only gets reference SPAD count and type
bool Vl53l0::getSpadInfo( u8 * count, bool * type_is_aperture )
{
  u8 tmp;

  writeReg( 0x80, 0x01 );
  writeReg( 0xFF, 0x01 );
  writeReg( 0x00, 0x00 );

  writeReg( 0xFF, 0x06 );
  writeReg( 0x83, readReg( 0x83 ) | 0x04 );
  writeReg( 0xFF, 0x07 );
  writeReg( 0x81, 0x01 );

  writeReg( 0x80, 0x01 );

  writeReg( 0x94, 0x6b );
  writeReg( 0x83, 0x00 );

  startTimeout();
  while ( readReg( 0x83 ) == 0x00 )
  {
    if ( checkTimeoutExpired() )
      return false;
  }

  writeReg( 0x83, 0x01 );
  tmp = readReg( 0x92 );

  *count = tmp & 0x7f;
  *type_is_aperture = (tmp >> 7) & 0x01;

  writeReg( 0x81, 0x00 );
  writeReg( 0xFF, 0x06 );
  writeReg( 0x83, readReg( 0x83 )  & ~0x04 );
  writeReg( 0xFF, 0x01 );
  writeReg( 0x00, 0x01 );

  writeReg( 0xFF, 0x00 );
  writeReg( 0x80, 0x00 );

  return true;
}

void Vl53l0::init()
{
  u8 byte;
  isInitialized = false;

  // During init set timeout to a higher value
  setTimeout( 500 );

  // DataInit() begin
  // Switch sensor to 2.8V mode
  byte = readReg( REG_VHV_CONFIG_PAD_SCL_SDA__EXTSUP_HV );
  writeReg( REG_VHV_CONFIG_PAD_SCL_SDA__EXTSUP_HV, byte | 0x01 );

  // Set I2C standard mode
  writeReg( 0x88, 0x00 );

  writeReg( 0x80, 0x01 );
  writeReg( 0xFF, 0x01 );
  writeReg( 0x00, 0x00 );
  stopVariable = readReg( 0x91 );
  writeReg( 0x00, 0x01 );
  writeReg( 0xFF, 0x00 );
  writeReg( 0x80, 0x00 );

  // disable SIGNAL_RATE_MSRC (bit 1) and SIGNAL_RATE_PRE_RANGE (bit 4) limit checks
  byte = readReg( REG_MSRC_CONFIG_CONTROL );
  writeReg( REG_MSRC_CONFIG_CONTROL, byte | 0x12 );

  // set final range signal rate limit to 0.25 MCPS (million counts per second)
  setSignalRateLimit( 0.25 );

  writeReg( REG_SYSTEM_SEQUENCE_CONFIG, 0xFF );

  // StaticInit() begin

  u8 spad_count;
  bool spad_type_is_aperture;
  if ( !getSpadInfo( &spad_count, &spad_type_is_aperture ) )// Init failed
    return;

  // The SPAD map (RefGoodSpadMap) is read by get_info_from_device() in the API,
  // but the same data seems to be more easily readable from GLOBAL_CONFIG_SPAD_ENABLES_REF_0 through _6, so read it from there
  u8 ref_spad_map[6];
  readMulti( REG_GLOBAL_CONFIG_SPAD_ENABLES_REF_0, ref_spad_map, 6 );

  // set_reference_spads() begin (assume NVM values are valid)
  writeReg( 0xFF, 0x01 );
  writeReg( REG_DYNAMIC_SPAD_REF_EN_START_OFFSET, 0x00 );
  writeReg( REG_DYNAMIC_SPAD_NUM_REQUESTED_REF_SPAD, 0x2C );
  writeReg( 0xFF, 0x00 );
  writeReg( REG_GLOBAL_CONFIG_REF_EN_START_SELECT, 0xB4 );

  u8 first_spad_to_enable = spad_type_is_aperture ? 12 : 0; // 12 is the first aperture spad
  u8 spads_enabled = 0;

  for (u8 i = 0; i < 48; i++)
  {
    if ( i < first_spad_to_enable || spads_enabled == spad_count )
    {
      // This bit is lower than the first one that should be enabled, or
      // (reference_spad_count) bits have already been enabled, so zero this bit
      ref_spad_map[i / 8] &= ~(1 << (i % 8));
    } else
    if ( (ref_spad_map[i / 8] >> (i % 8)) & 0x1 )
      spads_enabled++;
  }

  writeMulti( REG_GLOBAL_CONFIG_SPAD_ENABLES_REF_0, ref_spad_map, 6 );

  // -- load_tuning_settings() begin
  // DefaultTuningSettings from Vl53l0::tuning.h

  writeReg( 0xFF, 0x01 );
  writeReg( 0x00, 0x00 );

  writeReg( 0xFF, 0x00 );
  writeReg( 0x09, 0x00 );
  writeReg( 0x10, 0x00 );
  writeReg( 0x11, 0x00 );

  writeReg( 0x24, 0x01 );
  writeReg( 0x25, 0xFF );
  writeReg( 0x75, 0x00 );

  writeReg( 0xFF, 0x01 );
  writeReg( 0x4E, 0x2C );
  writeReg( 0x48, 0x00 );
  writeReg( 0x30, 0x20 );

  writeReg( 0xFF, 0x00 );
  writeReg( 0x30, 0x09 );
  writeReg( 0x54, 0x00 );
  writeReg( 0x31, 0x04 );
  writeReg( 0x32, 0x03 );
  writeReg( 0x40, 0x83 );
  writeReg( 0x46, 0x25 );
  writeReg( 0x60, 0x00 );
  writeReg( 0x27, 0x00 );
  writeReg( 0x50, 0x06 );
  writeReg( 0x51, 0x00 );
  writeReg( 0x52, 0x96 );
  writeReg( 0x56, 0x08 );
  writeReg( 0x57, 0x30 );
  writeReg( 0x61, 0x00 );
  writeReg( 0x62, 0x00 );
  writeReg( 0x64, 0x00 );
  writeReg( 0x65, 0x00 );
  writeReg( 0x66, 0xA0 );

  writeReg( 0xFF, 0x01 );
  writeReg( 0x22, 0x32 );
  writeReg( 0x47, 0x14 );
  writeReg( 0x49, 0xFF );
  writeReg( 0x4A, 0x00 );

  writeReg( 0xFF, 0x00 );
  writeReg( 0x7A, 0x0A );
  writeReg( 0x7B, 0x00 );
  writeReg( 0x78, 0x21 );

  writeReg( 0xFF, 0x01 );
  writeReg( 0x23, 0x34 );
  writeReg( 0x42, 0x00 );
  writeReg( 0x44, 0xFF );
  writeReg( 0x45, 0x26 );
  writeReg( 0x46, 0x05 );
  writeReg( 0x40, 0x40 );
  writeReg( 0x0E, 0x06 );
  writeReg( 0x20, 0x1A );
  writeReg( 0x43, 0x40 );

  writeReg( 0xFF, 0x00 );
  writeReg( 0x34, 0x03 );
  writeReg( 0x35, 0x44 );

  writeReg( 0xFF, 0x01 );
  writeReg( 0x31, 0x04 );
  writeReg( 0x4B, 0x09 );
  writeReg( 0x4C, 0x05 );
  writeReg( 0x4D, 0x04 );

  writeReg( 0xFF, 0x00 );
  writeReg( 0x44, 0x00 );
  writeReg( 0x45, 0x20 );
  writeReg( 0x47, 0x08 );
  writeReg( 0x48, 0x28 );
  writeReg( 0x67, 0x00 );
  writeReg( 0x70, 0x04 );
  writeReg( 0x71, 0x01 );
  writeReg( 0x72, 0xFE );
  writeReg( 0x76, 0x00 );
  writeReg( 0x77, 0x00 );

  writeReg( 0xFF, 0x01 );
  writeReg( 0x0D, 0x01 );

  writeReg( 0xFF, 0x00 );
  writeReg( 0x80, 0x01 );
  writeReg( 0x01, 0xF8 );

  writeReg( 0xFF, 0x01 );
  writeReg( 0x8E, 0x01 );
  writeReg( 0x00, 0x01 );
  writeReg( 0xFF, 0x00 );
  writeReg( 0x80, 0x00 );

  // -- SetGpioConfig() begin

  writeReg( REG_SYSTEM_INTERRUPT_CONFIG_GPIO, 0x04 );
  writeReg( REG_GPIO_HV_MUX_ACTIVE_HIGH, readReg( REG_GPIO_HV_MUX_ACTIVE_HIGH ) & ~0x10 );// active low
  writeReg( REG_SYSTEM_INTERRUPT_CLEAR, 0x01 );

  measurementTimingBudgetUs = getMeasurementTimingBudget(  );

  // "Disable MSRC and TCC by default"
  // MSRC = Minimum Signal Rate Check
  // TCC = Target CentreCheck
  // -- SetSequenceStepEnable() begin

  writeReg( REG_SYSTEM_SEQUENCE_CONFIG, 0xE8 );

  // "Recalculate timing budget"
  setMeasurementTimingBudget( measurementTimingBudgetUs );

  // -- perform_vhv_calibration() begin
  writeReg( REG_SYSTEM_SEQUENCE_CONFIG, 0x01 );
  if ( !performSingleRefCalibration( 0x40 ) )
    return;

  // -- perform_phase_calibration() begin

  writeReg( REG_SYSTEM_SEQUENCE_CONFIG, 0x02 );
  if ( !performSingleRefCalibration( 0x00 ) )
    return;

  // "restore the previous Sequence Config"
  writeReg( REG_SYSTEM_SEQUENCE_CONFIG, 0xE8 );

  // Apply range parameters
#ifdef LONG_RANGE
  setSignalRateLimit( 0.25f );
  setVcselPulsePeriod( VL53L0_VcselPeriodType::PreRange, 18 );
  setVcselPulsePeriod( VL53L0_VcselPeriodType::FinalRange, 14 );
#endif

  // Set timeout
  setTimeout( 100 );

  // We are initialized
  isInitialized = true;
}

void Vl53l0::update()
{
  if ( !isInitialized )
    return;

#ifdef SINGLE_MEASUREMENT_MODE
  update_inSingleMeasurementMode();
#else
  update_inContinuosMeasurementMode();
#endif
}

void Vl53l0::update_inSingleMeasurementMode()
{
  switch ( measSteps )
  {
  case VL53L0_MeasurementSteps::START:
    // Initiate new measurement
    writeReg( 0x80, 0x01 );
    writeReg( 0xFF, 0x01 );
    writeReg( 0x00, 0x00 );
    writeReg( 0x91, stopVariable );
    writeReg( 0x00, 0x01 );
    writeReg( 0xFF, 0x00 );
    writeReg( 0x80, 0x00 );
    writeReg( REG_SYSRANGE_START, 0x01 );

    startTimeout();
    measSteps = VL53L0_MeasurementSteps::WAIT;
    break;

  case VL53L0_MeasurementSteps::WAIT:
    // Wait for data and read the measurement
    if ( readReg( REG_SYSRANGE_START ) & 0x01 )
    {
      if ( checkTimeoutExpired() )
      {
        lastMeasurementCm = OUT_OF_RANGE;
        measSteps = VL53L0_MeasurementSteps::START;
      }
    } else
    {
      startTimeout();
      measSteps = VL53L0_MeasurementSteps::READ;
    }
    break;

  case VL53L0_MeasurementSteps::READ:
    if ( (readReg( REG_RESULT_INTERRUPT_STATUS ) & 0x07) == 0 )
    {
      if ( checkTimeoutExpired() )
      {
        lastMeasurementCm = OUT_OF_RANGE;
        measSteps = VL53L0_MeasurementSteps::START;
      }
    } else
    {
      // assumptions: Linearity Corrective Gain is 1000 (default);
      u16 raw = readReg16( REG_RESULT_RANGE_STATUS + 10 );
      writeReg( REG_SYSTEM_INTERRUPT_CLEAR, 0x01 );

      lastMeasurementCm = raw / 10;
      lastMeasurementIsNew = true;
      measSteps = VL53L0_MeasurementSteps::START;
    }
    break;
  }
}

void Vl53l0::update_inContinuosMeasurementMode()
{
  switch ( measSteps )
  {
  case VL53L0_MeasurementSteps::START:
  {
    // Initiate new measurement
    writeReg( 0x80, 0x01 );
    writeReg( 0xFF, 0x01 );
    writeReg( 0x00, 0x00 );
    writeReg( 0x91, stopVariable );
    writeReg( 0x00, 0x01 );
    writeReg( 0xFF, 0x00 );
    writeReg( 0x80, 0x00 );

    u16 osc_calibrate_val = readReg16( REG_OSC_CALIBRATE_VAL );

    if ( osc_calibrate_val != 0 )
      writeReg32( REG_SYSTEM_INTERMEASUREMENT_PERIOD, 50 * osc_calibrate_val );
    else
      writeReg32( REG_SYSTEM_INTERMEASUREMENT_PERIOD, 50 );

    writeReg( REG_SYSRANGE_START, 0x02 );// REG_SYSRANGE_MODE_BACKTOBACK

    startTimeout();
    measSteps = VL53L0_MeasurementSteps::READ;
    break;
  }

  case VL53L0_MeasurementSteps::READ:
  default:
    if ( (readReg( REG_RESULT_INTERRUPT_STATUS ) & 0x07) == 0 )
    {
      if ( checkTimeoutExpired() )
      {
        lastMeasurementCm = OUT_OF_RANGE;

        // Restart timeout
        startTimeout();
        measSteps = VL53L0_MeasurementSteps::READ;
      }
    } else
    {
      // assumptions: Linearity Corrective Gain is 1000 (default);
      u16 raw = readReg16( REG_RESULT_RANGE_STATUS + 10 );
      writeReg( REG_SYSTEM_INTERRUPT_CLEAR, 0x01 );

      lastMeasurementCm = raw / 10;

      // Restart timeout
      startTimeout();
      measSteps = VL53L0_MeasurementSteps::READ;
    }
    break;
  }
}

i32 Vl53l0::getDistance()
{
  if ( !isResponding )
    return HARDWARE_FAILURE;

  if ( !isInitialized )
    return HARDWARE_FAILURE;

  if ( !lastMeasurementIsNew )
    return NO_NEW_DATA;

  lastMeasurementIsNew = false;

  return lastMeasurementCm < MAX_RANGE_CM
      ? lastMeasurementCm
      : OUT_OF_RANGE;
}

bool Vl53l0::deviceDetect()
{
  const u8 TRY_COUNT = 5;

  for ( u8 retry = 0; retry < TRY_COUNT; retry++ )
  {
    u8 model_id;

    HAL_Delay( 150 );

    bool ack = busRead( REG_IDENTIFICATION_MODEL_ID, &model_id );
    if ( ack && model_id == 0xEE )
      return true;
  }

  return false;
}

/*
bool vl53l0xDetect()
{
   = iceInit( BUSTYPE_I2C, DEVHW_VL53L0X, 0, OWNER_RANGEFINDER );
  if (  == NULL )
    return false;

  if ( !deviceDetect(  ) )
  {
    iceDeInit(  );
    return false;
  }

  delayMs = TASK_PERIOD_MS;
  maxRangeCm = MAX_RANGE_CM;
  detectionConeDeciDegrees = DETECTION_CONE_DECIDEGREES;
  detectionConeExtendedDeciDegrees = DETECTION_CONE_DECIDEGREES;

  init = &Vl53l0::Init;
  update = &Vl53l0::Update;
  read = &Vl53l0::GetDistance;

  return true;
}
*/
#endif // USE_VL53L0
