#include "vl53l0.h"
#include "vl53l0_consts.h"


#define setTimeout(timeout)                 {timeoutValueMs = timeout;}
#define getTimeout()                        (timeoutValueMs)
#define startTimeout()                      (timeoutStartMs = millis())
#define checkTimeoutExpired()               (timeoutValueMs > 0 && ((u16)millis() - timeoutStartMs) > timeoutValueMs)
#define decodeVcselPeriod(reg_val)          (((reg_val) + 1) << 1)
#define encodeVcselPeriod(period_pclks)     (((period_pclks) >> 1) - 1)
#define calcMacroPeriod(vcsel_period_pclks) ((((u32)2304 * (vcsel_period_pclks) * 1655) + 500) / 1000)



Vl53l0_RangeFinder::Vl53l0_RangeFinder()
{
}

Vl53l0_RangeFinder::~Vl53l0_RangeFinder()
{
}



// Convert sequence step timeout from MCLKs to microseconds with given VCSEL period in PCLKs
u32 timeoutMclksToMicroseconds( u32 timeout_period_mclks, u8 vcsel_period_pclks )
{
  u32 macro_period_ns = calcMacroPeriod( vcsel_period_pclks );
  return ((timeout_period_mclks * macro_period_ns) + (macro_period_ns / 2)) / 1000;
}

// Convert sequence step timeout from microseconds to MCLKs with given VCSEL period in PCLKs
u32 timeoutMicrosecondsToMclks( u32 timeout_period_us, u8 vcsel_period_pclks )
{
  u32 macro_period_ns = calcMacroPeriod( vcsel_period_pclks );
  return (((timeout_period_us * 1000) + (macro_period_ns / 2)) / macro_period_ns);
}

// Decode sequence step timeout in MCLKs from register value
u32 decodeTimeout( u16 reg_val )
{
  // format: "(LSByte * 2^MSByte) + 1"
  u32 base = reg_val & 0x00FF;
  u16 k    = reg_val >> 8;

  return (base << k) + 1;
}

// Encode sequence step timeout register value from timeout in MCLKs
u16 encodeTimeout( u32 timeout_mclks )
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
bool setSignalRateLimit( float limit_Mcps)
{
  if ( limit_Mcps < 0 || limit_Mcps > 511.99f )
    return false;

  // Q9.7 fixed point format (9 integer bits, 7 fractional bits)
  u16 k = limit_Mcps * (1 << 7);
  writeReg16( VL53L0X_REG_FINAL_RANGE_CONFIG_MIN_COUNT_RATE_RTN_LIMIT, k );
  return true;
}

// Get the return signal rate limit check value in MCPS
float getSignalRateLimit()
{
  u16 k = readReg16( VL53L0X_REG_FINAL_RANGE_CONFIG_MIN_COUNT_RATE_RTN_LIMIT );
  return (float)k / (1 << 7);
}

// based on VL53L0X_perform_single_ref_calibration()
bool performSingleRefCalibration( u8 vhv_init_byte )
{
  writeReg( VL53L0X_REG_SYSRANGE_START, 0x01 | vhv_init_byte ); // VL53L0X_REG_SYSRANGE_MODE_START_STOP

  startTimeout();
  while ( true )
  {
    u8 k = readReg( VL53L0X_REG_RESULT_INTERRUPT_STATUS );
    if ( (k & 0x07) != 0 )
      break;

    if ( checkTimeoutExpired() )
      return false;
  }

  writeReg( VL53L0X_REG_SYSTEM_INTERRUPT_CLEAR, 0x01 );
  writeReg( VL53L0X_REG_SYSRANGE_START, 0x00 );

  return true;
}

// Get sequence step enables
// based on VL53L0X_GetSequenceStepEnables()
void getSequenceStepEnables( sequenceStepEnables_t * enables )
{
  u8 sequence_config = readReg( VL53L0X_REG_SYSTEM_SEQUENCE_CONFIG );

  enables->tcc          = (sequence_config >> 4) & 0x1;
  enables->dss          = (sequence_config >> 3) & 0x1;
  enables->msrc         = (sequence_config >> 2) & 0x1;
  enables->pre_range    = (sequence_config >> 6) & 0x1;
  enables->final_range  = (sequence_config >> 7) & 0x1;
}

// Get the VCSEL pulse period in PCLKs for the given period type.
// based on VL53L0X_get_vcsel_pulse_period()
u8 getVcselPulsePeriod( vcselPeriodType_e type )
{
  switch ( type )
  {
  case VcselPeriodPreRange  :    return decodeVcselPeriod( readReg( VL53L0X_REG_PRE_RANGE_CONFIG_VCSEL_PERIOD   ) );
  case VcselPeriodFinalRange:    return decodeVcselPeriod( readReg( VL53L0X_REG_FINAL_RANGE_CONFIG_VCSEL_PERIOD ) );

  default:
      return 255;
  }
}

// Get sequence step timeouts.
// based on get_sequence_step_timeout(),
// but gets all timeouts instead of just the requested one, and also stores intermediate values.
void getSequenceStepTimeouts( sequenceStepEnables_t const * enables, sequenceStepTimeouts_t * timeouts )
{
  timeouts->pre_range_vcsel_period_pclks = getVcselPulsePeriod(VcselPeriodPreRange);

  timeouts->msrc_dss_tcc_mclks = readReg( VL53L0X_REG_MSRC_CONFIG_TIMEOUT_MACROP ) + 1;
  timeouts->msrc_dss_tcc_us = timeoutMclksToMicroseconds( timeouts->msrc_dss_tcc_mclks, timeouts->pre_range_vcsel_period_pclks );

  timeouts->pre_range_mclks = decodeTimeout( readReg16( VL53L0X_REG_PRE_RANGE_CONFIG_TIMEOUT_MACROP_HI ) );
  timeouts->pre_range_us = timeoutMclksToMicroseconds( timeouts->pre_range_mclks, timeouts->pre_range_vcsel_period_pclks );

  timeouts->final_range_vcsel_period_pclks = getVcselPulsePeriod( VcselPeriodFinalRange );

  timeouts->final_range_mclks = decodeTimeout( readReg16( VL53L0X_REG_FINAL_RANGE_CONFIG_TIMEOUT_MACROP_HI ) );

  if ( enables->pre_range )
    timeouts->final_range_mclks -= timeouts->pre_range_mclks;

  timeouts->final_range_us = timeoutMclksToMicroseconds( timeouts->final_range_mclks, timeouts->final_range_vcsel_period_pclks );
}

// Set the measurement timing budget in microseconds, which is the time allowed for one measurement;
// the ST API and this library take care of splitting the timing budget among the sub-steps in the ranging sequence.
// A longer timing budget allows for more accurate measurements.
// Increasing the budget by a factor of N - decreases the range measurement standard deviation by a factor of sqrt(N).
// Defaults to about 33 milliseconds; the minimum is 20 ms.
// based on VL53L0X_set_measurement_timing_budget_micro_seconds()
bool setMeasurementTimingBudget( u32 budget_us )
{
  sequenceStepEnables_t enables;
  sequenceStepTimeouts_t timeouts;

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
  // (SequenceStepId == VL53L0X_SEQUENCESTEP_FINAL_RANGE)

  // "For the final range timeout, the pre-range timeout must be added.
  //  To do this both final and pre-range timeouts must be expressed in macro periods MClks
  //  because they have different vcsel periods."

  u32 final_range_timeout_mclks =
      timeoutMicrosecondsToMclks(final_range_timeout_us, timeouts.final_range_vcsel_period_pclks);

  if ( enables.pre_range )
    final_range_timeout_mclks += timeouts.pre_range_mclks;

  writeReg16( VL53L0X_REG_FINAL_RANGE_CONFIG_TIMEOUT_MACROP_HI, encodeTimeout( final_range_timeout_mclks ) );

  // set_sequence_step_timeout() end
  // -----------------------------------------------------------

  measurementTimingBudgetUs = budget_us; // store for internal reuse

  return true;
}

// Get the measurement timing budget in microseconds
// based on VL53L0X_get_measurement_timing_budget_micro_seconds()
u32 getMeasurementTimingBudget()
{
  sequenceStepEnables_t enables;
  sequenceStepTimeouts_t timeouts;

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

// Set the VCSEL (vertical cavity surface emitting laser) pulse period for the given period type (pre-range or final range) to the given value in PCLKs.
// Longer periods seem to increase the potential range of the sensor.
// Valid values are (even numbers only):
//  pre:  12 to 18 (initialized default: 14)
//  final: 8 to 14 (initialized default: 10)
// based on VL53L0X_set_vcsel_pulse_period()
bool setVcselPulsePeriod( vcselPeriodType_e type, u8 period_pclks )
{
  u8 vcsel_period_reg = encodeVcselPeriod(period_pclks);

  sequenceStepEnables_t enables;
  sequenceStepTimeouts_t timeouts;

  getSequenceStepEnables(&enables);
  getSequenceStepTimeouts(&enables, &timeouts);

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
  case VcselPeriodPreRange:
  {
    // "Set phase check limits"
    switch (period_pclks) {
        case 12:
            writeReg(VL53L0X_REG_PRE_RANGE_CONFIG_VALID_PHASE_HIGH, 0x18);
            break;

        case 14:
            writeReg(VL53L0X_REG_PRE_RANGE_CONFIG_VALID_PHASE_HIGH, 0x30);
            break;

        case 16:
            writeReg(VL53L0X_REG_PRE_RANGE_CONFIG_VALID_PHASE_HIGH, 0x40);
            break;

        case 18:
            writeReg(VL53L0X_REG_PRE_RANGE_CONFIG_VALID_PHASE_HIGH, 0x50);
            break;

        default:
            // invalid period
            return false;
    }

    writeReg(VL53L0X_REG_PRE_RANGE_CONFIG_VALID_PHASE_LOW, 0x08);

    // apply new VCSEL period
    writeReg(VL53L0X_REG_PRE_RANGE_CONFIG_VCSEL_PERIOD, vcsel_period_reg);

    // update timeouts

    // set_sequence_step_timeout() begin
    // (SequenceStepId == VL53L0X_SEQUENCESTEP_PRE_RANGE)

    u32 new_pre_range_timeout_mclks = timeoutMicrosecondsToMclks(timeouts.pre_range_us, period_pclks);

    writeReg16( VL53L0X_REG_PRE_RANGE_CONFIG_TIMEOUT_MACROP_HI, encodeTimeout( new_pre_range_timeout_mclks ) );

    // set_sequence_step_timeout() end

    // set_sequence_step_timeout() begin
    // (SequenceStepId == VL53L0X_SEQUENCESTEP_MSRC)

    u32 new_msrc_timeout_mclks = timeoutMicrosecondsToMclks(timeouts.msrc_dss_tcc_us, period_pclks);

    writeReg(VL53L0X_REG_MSRC_CONFIG_TIMEOUT_MACROP, (new_msrc_timeout_mclks > 256) ? 255 : (new_msrc_timeout_mclks - 1));

    // set_sequence_step_timeout() end
    break;
  }

  case VcselPeriodFinalRange:
  {
    switch (period_pclks) {
        case 8:
            writeReg(VL53L0X_REG_FINAL_RANGE_CONFIG_VALID_PHASE_HIGH, 0x10);
            writeReg(VL53L0X_REG_FINAL_RANGE_CONFIG_VALID_PHASE_LOW,  0x08);
            writeReg(VL53L0X_REG_GLOBAL_CONFIG_VCSEL_WIDTH, 0x02);
            writeReg(VL53L0X_REG_ALGO_PHASECAL_CONFIG_TIMEOUT, 0x0C);
            writeReg(0xFF, 0x01);
            writeReg(VL53L0X_REG_ALGO_PHASECAL_LIM, 0x30);
            writeReg(0xFF, 0x00);
            break;

        case 10:
            writeReg(VL53L0X_REG_FINAL_RANGE_CONFIG_VALID_PHASE_HIGH, 0x28);
            writeReg(VL53L0X_REG_FINAL_RANGE_CONFIG_VALID_PHASE_LOW,  0x08);
            writeReg(VL53L0X_REG_GLOBAL_CONFIG_VCSEL_WIDTH, 0x03);
            writeReg(VL53L0X_REG_ALGO_PHASECAL_CONFIG_TIMEOUT, 0x09);
            writeReg(0xFF, 0x01);
            writeReg(VL53L0X_REG_ALGO_PHASECAL_LIM, 0x20);
            writeReg(0xFF, 0x00);
            break;

        case 12:
            writeReg(VL53L0X_REG_FINAL_RANGE_CONFIG_VALID_PHASE_HIGH, 0x38);
            writeReg(VL53L0X_REG_FINAL_RANGE_CONFIG_VALID_PHASE_LOW,  0x08);
            writeReg(VL53L0X_REG_GLOBAL_CONFIG_VCSEL_WIDTH, 0x03);
            writeReg(VL53L0X_REG_ALGO_PHASECAL_CONFIG_TIMEOUT, 0x08);
            writeReg(0xFF, 0x01);
            writeReg(VL53L0X_REG_ALGO_PHASECAL_LIM, 0x20);
            writeReg(0xFF, 0x00);
            break;

        case 14:
            writeReg(VL53L0X_REG_FINAL_RANGE_CONFIG_VALID_PHASE_HIGH, 0x48);
            writeReg(VL53L0X_REG_FINAL_RANGE_CONFIG_VALID_PHASE_LOW,  0x08);
            writeReg(VL53L0X_REG_GLOBAL_CONFIG_VCSEL_WIDTH, 0x03);
            writeReg(VL53L0X_REG_ALGO_PHASECAL_CONFIG_TIMEOUT, 0x07);
            writeReg(0xFF, 0x01);
            writeReg(VL53L0X_REG_ALGO_PHASECAL_LIM, 0x20);
            writeReg(0xFF, 0x00);
            break;

        default:
            // invalid period
            return false;
    }

    // apply new VCSEL period
    writeReg(VL53L0X_REG_FINAL_RANGE_CONFIG_VCSEL_PERIOD, vcsel_period_reg);

    // update timeouts

    // set_sequence_step_timeout() begin
    // (SequenceStepId == VL53L0X_SEQUENCESTEP_FINAL_RANGE)

    // "For the final range timeout, the pre-range timeout
    //  must be added. To do this both final and pre-range
    //  timeouts must be expressed in macro periods MClks
    //  because they have different vcsel periods."

    u32 new_final_range_timeout_mclks = timeoutMicrosecondsToMclks(timeouts.final_range_us, period_pclks);

    if (enables.pre_range) {
        new_final_range_timeout_mclks += timeouts.pre_range_mclks;
    }

    writeReg16( VL53L0X_REG_FINAL_RANGE_CONFIG_TIMEOUT_MACROP_HI, encodeTimeout( new_final_range_timeout_mclks ) );
    // set_sequence_step_timeout end
    break;
  }

  default:
    // invalid type
    return false;
  }

  // "Finally, the timing budget must be re-applied"
  setMeasurementTimingBudget(measurementTimingBudgetUs);

  // "Perform the phase calibration. This is needed after changing on vcsel period."
  // VL53L0X_perform_phase_calibration() begin

  u8 sequence_config = readReg(VL53L0X_REG_SYSTEM_SEQUENCE_CONFIG);
  writeReg(VL53L0X_REG_SYSTEM_SEQUENCE_CONFIG, 0x02);
  performSingleRefCalibration(0x0);
  writeReg(VL53L0X_REG_SYSTEM_SEQUENCE_CONFIG, sequence_config);

  // VL53L0X_perform_phase_calibration() end

  return true;
}

// Get reference SPAD (single photon avalanche diode) count and type
// based on VL53L0X_get_info_from_device(),
// but only gets reference SPAD count and type
bool getSpadInfo( u8 * count, bool * type_is_aperture)
{
  u8 tmp;

  writeReg(0x80, 0x01);
  writeReg(0xFF, 0x01);
  writeReg(0x00, 0x00);

  writeReg(0xFF, 0x06);
  writeReg(0x83, readReg(0x83) | 0x04);
  writeReg(0xFF, 0x07);
  writeReg(0x81, 0x01);

  writeReg(0x80, 0x01);

  writeReg(0x94, 0x6b);
  writeReg(0x83, 0x00);

  startTimeout();
  while (readReg(0x83) == 0x00)
  {
    if ( checkTimeoutExpired() )
      return false;
  }

  writeReg(0x83, 0x01);
  tmp = readReg(0x92);

  *count = tmp & 0x7f;
  *type_is_aperture = (tmp >> 7) & 0x01;

  writeReg(0x81, 0x00);
  writeReg(0xFF, 0x06);
  writeReg(0x83, readReg(0x83)  & ~0x04);
  writeReg(0xFF, 0x01);
  writeReg(0x00, 0x01);

  writeReg(0xFF, 0x00);
  writeReg(0x80, 0x00);

  return true;
}

static void vl53l0x_Init(rangefinderDev_t * rangefinder)
{
  u8 byte;
  isInitialized = false;

  // During init set timeout to a higher value
  setTimeout(500);

  // VL53L0X_DataInit() begin
  // Switch sensor to 2.8V mode
  byte = readReg(rangefinder->VL53L0X_REG_VHV_CONFIG_PAD_SCL_SDA__EXTSUP_HV);
  writeReg(rangefinder->VL53L0X_REG_VHV_CONFIG_PAD_SCL_SDA__EXTSUP_HV, byte | 0x01);

  // Set I2C standard mode
  writeReg(rangefinder->0x88, 0x00);

  writeReg(rangefinder->0x80, 0x01);
  writeReg(rangefinder->0xFF, 0x01);
  writeReg(rangefinder->0x00, 0x00);
  stopVariable = readReg(rangefinder->0x91);
  writeReg(rangefinder->0x00, 0x01);
  writeReg(rangefinder->0xFF, 0x00);
  writeReg(rangefinder->0x80, 0x00);

  // disable SIGNAL_RATE_MSRC (bit 1) and SIGNAL_RATE_PRE_RANGE (bit 4) limit checks
  byte = readReg(rangefinder->VL53L0X_REG_MSRC_CONFIG_CONTROL);
  writeReg(rangefinder->VL53L0X_REG_MSRC_CONFIG_CONTROL, byte | 0x12);

  // set final range signal rate limit to 0.25 MCPS (million counts per second)
  setSignalRateLimit(rangefinder->0.25);

  writeReg(rangefinder->VL53L0X_REG_SYSTEM_SEQUENCE_CONFIG, 0xFF);

  // VL53L0X_StaticInit() begin

  u8 spad_count;
  bool spad_type_is_aperture;
  if (!getSpadInfo(rangefinder->&spad_count, &spad_type_is_aperture)) {
      // Init failed
      return;
  }

  // The SPAD map (RefGoodSpadMap) is read by VL53L0X_get_info_from_device() in the API,
  // but the same data seems to be more easily readable from GLOBAL_CONFIG_SPAD_ENABLES_REF_0 through _6, so read it from there
  u8 ref_spad_map[6];
  readMulti(rangefinder->VL53L0X_REG_GLOBAL_CONFIG_SPAD_ENABLES_REF_0, ref_spad_map, 6);

  // VL53L0X_set_reference_spads() begin (assume NVM values are valid)
  writeReg(rangefinder->0xFF, 0x01);
  writeReg(rangefinder->VL53L0X_REG_DYNAMIC_SPAD_REF_EN_START_OFFSET, 0x00);
  writeReg(rangefinder->VL53L0X_REG_DYNAMIC_SPAD_NUM_REQUESTED_REF_SPAD, 0x2C);
  writeReg(rangefinder->0xFF, 0x00);
  writeReg(rangefinder->VL53L0X_REG_GLOBAL_CONFIG_REF_EN_START_SELECT, 0xB4);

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

  writeMulti(rangefinder->VL53L0X_REG_GLOBAL_CONFIG_SPAD_ENABLES_REF_0, ref_spad_map, 6);

  // -- VL53L0X_load_tuning_settings() begin
  // DefaultTuningSettings from vl53l0x_tuning.h

  writeReg(rangefinder->0xFF, 0x01);
  writeReg(rangefinder->0x00, 0x00);

  writeReg(rangefinder->0xFF, 0x00);
  writeReg(rangefinder->0x09, 0x00);
  writeReg(rangefinder->0x10, 0x00);
  writeReg(rangefinder->0x11, 0x00);

  writeReg(rangefinder->0x24, 0x01);
  writeReg(rangefinder->0x25, 0xFF);
  writeReg(rangefinder->0x75, 0x00);

  writeReg(rangefinder->0xFF, 0x01);
  writeReg(rangefinder->0x4E, 0x2C);
  writeReg(rangefinder->0x48, 0x00);
  writeReg(rangefinder->0x30, 0x20);

  writeReg(rangefinder->0xFF, 0x00);
  writeReg(rangefinder->0x30, 0x09);
  writeReg(rangefinder->0x54, 0x00);
  writeReg(rangefinder->0x31, 0x04);
  writeReg(rangefinder->0x32, 0x03);
  writeReg(rangefinder->0x40, 0x83);
  writeReg(rangefinder->0x46, 0x25);
  writeReg(rangefinder->0x60, 0x00);
  writeReg(rangefinder->0x27, 0x00);
  writeReg(rangefinder->0x50, 0x06);
  writeReg(rangefinder->0x51, 0x00);
  writeReg(rangefinder->0x52, 0x96);
  writeReg(rangefinder->0x56, 0x08);
  writeReg(rangefinder->0x57, 0x30);
  writeReg(rangefinder->0x61, 0x00);
  writeReg(rangefinder->0x62, 0x00);
  writeReg(rangefinder->0x64, 0x00);
  writeReg(rangefinder->0x65, 0x00);
  writeReg(rangefinder->0x66, 0xA0);

  writeReg(rangefinder->0xFF, 0x01);
  writeReg(rangefinder->0x22, 0x32);
  writeReg(rangefinder->0x47, 0x14);
  writeReg(rangefinder->0x49, 0xFF);
  writeReg(rangefinder->0x4A, 0x00);

  writeReg(rangefinder->0xFF, 0x00);
  writeReg(rangefinder->0x7A, 0x0A);
  writeReg(rangefinder->0x7B, 0x00);
  writeReg(rangefinder->0x78, 0x21);

  writeReg(rangefinder->0xFF, 0x01);
  writeReg(rangefinder->0x23, 0x34);
  writeReg(rangefinder->0x42, 0x00);
  writeReg(rangefinder->0x44, 0xFF);
  writeReg(rangefinder->0x45, 0x26);
  writeReg(rangefinder->0x46, 0x05);
  writeReg(rangefinder->0x40, 0x40);
  writeReg(rangefinder->0x0E, 0x06);
  writeReg(rangefinder->0x20, 0x1A);
  writeReg(rangefinder->0x43, 0x40);

  writeReg(rangefinder->0xFF, 0x00);
  writeReg(rangefinder->0x34, 0x03);
  writeReg(rangefinder->0x35, 0x44);

  writeReg(rangefinder->0xFF, 0x01);
  writeReg(rangefinder->0x31, 0x04);
  writeReg(rangefinder->0x4B, 0x09);
  writeReg(rangefinder->0x4C, 0x05);
  writeReg(rangefinder->0x4D, 0x04);

  writeReg(rangefinder->0xFF, 0x00);
  writeReg(rangefinder->0x44, 0x00);
  writeReg(rangefinder->0x45, 0x20);
  writeReg(rangefinder->0x47, 0x08);
  writeReg(rangefinder->0x48, 0x28);
  writeReg(rangefinder->0x67, 0x00);
  writeReg(rangefinder->0x70, 0x04);
  writeReg(rangefinder->0x71, 0x01);
  writeReg(rangefinder->0x72, 0xFE);
  writeReg(rangefinder->0x76, 0x00);
  writeReg(rangefinder->0x77, 0x00);

  writeReg(rangefinder->0xFF, 0x01);
  writeReg(rangefinder->0x0D, 0x01);

  writeReg(rangefinder->0xFF, 0x00);
  writeReg(rangefinder->0x80, 0x01);
  writeReg(rangefinder->0x01, 0xF8);

  writeReg(rangefinder->0xFF, 0x01);
  writeReg(rangefinder->0x8E, 0x01);
  writeReg(rangefinder->0x00, 0x01);
  writeReg(rangefinder->0xFF, 0x00);
  writeReg(rangefinder->0x80, 0x00);

  // -- VL53L0X_SetGpioConfig() begin

  writeReg(rangefinder->VL53L0X_REG_SYSTEM_INTERRUPT_CONFIG_GPIO, 0x04);
  writeReg(rangefinder->VL53L0X_REG_GPIO_HV_MUX_ACTIVE_HIGH, readReg(rangefinder->VL53L0X_REG_GPIO_HV_MUX_ACTIVE_HIGH) & ~0x10); // active low
  writeReg(rangefinder->VL53L0X_REG_SYSTEM_INTERRUPT_CLEAR, 0x01);

  measurementTimingBudgetUs = getMeasurementTimingBudget(rangefinder->busDev);

  // "Disable MSRC and TCC by default"
  // MSRC = Minimum Signal Rate Check
  // TCC = Target CentreCheck
  // -- VL53L0X_SetSequenceStepEnable() begin

  writeReg(rangefinder->VL53L0X_REG_SYSTEM_SEQUENCE_CONFIG, 0xE8);

  // "Recalculate timing budget"
  setMeasurementTimingBudget(rangefinder->measurementTimingBudgetUs);

  // -- VL53L0X_perform_vhv_calibration() begin
  writeReg(rangefinder->VL53L0X_REG_SYSTEM_SEQUENCE_CONFIG, 0x01);
  if (!performSingleRefCalibration(rangefinder->0x40)) {
      return;
  }

  // -- VL53L0X_perform_phase_calibration() begin

  writeReg(rangefinder->VL53L0X_REG_SYSTEM_SEQUENCE_CONFIG, 0x02);
  if (!performSingleRefCalibration(rangefinder->0x00)) {
      return;
  }

  // "restore the previous Sequence Config"
  writeReg(rangefinder->VL53L0X_REG_SYSTEM_SEQUENCE_CONFIG, 0xE8);

  // Apply range parameters
#if 1   // LONG RANGE
  setSignalRateLimit(rangefinder->0.25f);
  setVcselPulsePeriod(rangefinder->VcselPeriodPreRange, 18);
  setVcselPulsePeriod(rangefinder->VcselPeriodFinalRange, 14);
#endif

  // Set timeout
  setTimeout(100);

  // We are initialized
  isInitialized = true;
}

void vl53l0x_Update(rangefinderDev_t * rangefinder)
{
  if (!isInitialized) {
      return;
  }

#if 1   // SINGLE MEASUREMENT MODE
  switch (measSteps) {
      case MEASUREMENT_START:
          // Initiate new measurement
          writeReg(rangefinder->0x80, 0x01);
          writeReg(rangefinder->0xFF, 0x01);
          writeReg(rangefinder->0x00, 0x00);
          writeReg(rangefinder->0x91, stopVariable);
          writeReg(rangefinder->0x00, 0x01);
          writeReg(rangefinder->0xFF, 0x00);
          writeReg(rangefinder->0x80, 0x00);
          writeReg(rangefinder->VL53L0X_REG_SYSRANGE_START, 0x01);

          startTimeout();
          measSteps = MEASUREMENT_WAIT;
          break;

      case MEASUREMENT_WAIT:
          // Wait for data and read the measurement
          if (readReg(rangefinder->VL53L0X_REG_SYSRANGE_START) & 0x01) {
              if (checkTimeoutExpired()) {
                  lastMeasurementCm = RANGEFINDER_OUT_OF_RANGE;
                  measSteps = MEASUREMENT_START;
              }
          }
          else {
              startTimeout();
              measSteps = MEASUREMENT_READ;
          }
          break;

      case MEASUREMENT_READ:
          if ((readReg(rangefinder->VL53L0X_REG_RESULT_INTERRUPT_STATUS) & 0x07) == 0) {
              if (checkTimeoutExpired()) {
                  lastMeasurementCm = RANGEFINDER_OUT_OF_RANGE;
                  measSteps = MEASUREMENT_START;
              }
          }
          else {
              // assumptions: Linearity Corrective Gain is 1000 (default);
              u16 raw = readReg16(rangefinder->VL53L0X_REG_RESULT_RANGE_STATUS + 10);
              writeReg(rangefinder->VL53L0X_REG_SYSTEM_INTERRUPT_CLEAR, 0x01);

              lastMeasurementCm = raw / 10;
              lastMeasurementIsNew = true;
              measSteps = MEASUREMENT_START;
          }
          break;
  }
#else   // CONTINUOUS MEASUREMENT MODE
  switch ( measSteps )
  {
  case MEASUREMENT_START:
    // Initiate new measurement
    writeReg(rangefinder->0x80, 0x01);
    writeReg(rangefinder->0xFF, 0x01);
    writeReg(rangefinder->0x00, 0x00);
    writeReg(rangefinder->0x91, stopVariable);
    writeReg(rangefinder->0x00, 0x01);
    writeReg(rangefinder->0xFF, 0x00);
    writeReg(rangefinder->0x80, 0x00);

    u16 osc_calibrate_val = readReg16(VL53L0X_REG_OSC_CALIBRATE_VAL);

    if (osc_calibrate_val != 0) {
        writeReg32(rangefinder->VL53L0X_REG_SYSTEM_INTERMEASUREMENT_PERIOD, 50 * osc_calibrate_val);
    }
    else {
        writeReg32(rangefinder->VL53L0X_REG_SYSTEM_INTERMEASUREMENT_PERIOD, 50);
    }

    writeReg(rangefinder->VL53L0X_REG_SYSRANGE_START, 0x02); // VL53L0X_REG_SYSRANGE_MODE_BACKTOBACK

    startTimeout();
    measSteps = MEASUREMENT_READ;
    break;

  case MEASUREMENT_READ:
  default:
    if ( (readReg(rangefinder->VL53L0X_REG_RESULT_INTERRUPT_STATUS) & 0x07) == 0 )
    {
      if (checkTimeoutExpired()) {
          lastMeasurementCm = RANGEFINDER_OUT_OF_RANGE;

          // Restart timeout
          startTimeout();
          measSteps = MEASUREMENT_READ;
      }
    }
    else {
      // assumptions: Linearity Corrective Gain is 1000 (default);
      u16 raw = readReg16(rangefinder->VL53L0X_REG_RESULT_RANGE_STATUS + 10);
      writeReg(rangefinder->VL53L0X_REG_SYSTEM_INTERRUPT_CLEAR, 0x01);

      lastMeasurementCm = raw / 10;

      // Restart timeout
      startTimeout();
      measSteps = MEASUREMENT_READ;
    }
    break;
  }
#endif
}

int32_t vl53l0x_GetDistance(rangefinderDev_t *dev)
{
    UNUSED(dev);

    if (isResponding && isInitialized) {
        if (lastMeasurementIsNew) {
            lastMeasurementIsNew = false;
            return lastMeasurementCm < VL53L0X_MAX_RANGE_CM ? lastMeasurementCm : RANGEFINDER_OUT_OF_RANGE;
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
  for ( int retry = 0; retry < 5; retry++ )
  {
    u8 model_id;

    delay( 150 );

    bool ack = busRead( VL53L0X_REG_IDENTIFICATION_MODEL_ID, &model_id );
    if ( ack && model_id == 0xEE )
      return true;
  };

  return false;
}


bool vl53l0xDetect( rangefinderDev_t * rangefinder )
{
  rangefinder->busDev = busDeviceInit(BUSTYPE_I2C, DEVHW_VL53L0X, 0, OWNER_RANGEFINDER);
  if (rangefinder->busDev == NULL) {
      return false;
  }

  if (!deviceDetect(rangefinder->busDev)) {
      busDeviceDeInit(rangefinder->busDev);
      return false;
  }

  rangefinder->delayMs = RANGEFINDER_VL53L0X_TASK_PERIOD_MS;
  rangefinder->maxRangeCm = VL53L0X_MAX_RANGE_CM;
  rangefinder->detectionConeDeciDegrees = VL53L0X_DETECTION_CONE_DECIDEGREES;
  rangefinder->detectionConeExtendedDeciDegrees = VL53L0X_DETECTION_CONE_DECIDEGREES;

  rangefinder->init = &vl53l0x_Init;
  rangefinder->update = &vl53l0x_Update;
  rangefinder->read = &vl53l0x_GetDistance;

  return true;
}

