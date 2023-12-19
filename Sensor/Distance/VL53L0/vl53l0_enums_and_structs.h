#pragma once


enum class vcselPeriodType
{
  PreRange,
  FinalRange
};

enum class measurementSteps
{
  START,
  WAIT,
  READ,
};

struct sequenceStepEnables
{
  bool tcc;
  bool msrc;
  bool dss;
  bool pre_range;
  bool final_range;
};

struct sequenceStepTimeouts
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

