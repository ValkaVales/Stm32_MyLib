#pragma once


enum class VL53L0_VcselPeriodType
{
  PreRange,
  FinalRange
};

enum class VL53L0_MeasurementSteps
{
  START,
  WAIT,
  READ,
};

struct VL53L0_SequenceStepEnables
{
  bool tcc;
  bool msrc;
  bool dss;
  bool pre_range;
  bool final_range;
};

struct VL53L0_SequenceStepTimeouts
{
  u16 pre_range_vcsel_period_pclks;
  u16 final_range_vcsel_period_pclks;
  u16 msrc_dss_tcc_mclks;

  u32 pre_range_mclks;
  u32 final_range_mclks;
  u32 msrc_dss_tcc_us;

  u16 pre_range_us;
  u16 final_range_us;
};

