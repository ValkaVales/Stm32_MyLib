#pragma once


typedef enum {
  VcselPeriodPreRange,
  VcselPeriodFinalRange
} vcselPeriodType_e;

typedef enum {
  MEASUREMENT_START,
  MEASUREMENT_WAIT,
  MEASUREMENT_READ,
} measurementSteps_e;

typedef struct {
  bool tcc;
  bool msrc;
  bool dss;
  bool pre_range;
  bool final_range;
} sequenceStepEnables_t;

typedef struct {
  u16 pre_range_vcsel_period_pclks;
  u16 final_range_vcsel_period_pclks;
  u16 msrc_dss_tcc_mclks;

  u32 pre_range_mclks;
  u32 final_range_mclks;
  u32 msrc_dss_tcc_us;

  u16 pre_range_us;
  u16 final_range_us;
} sequenceStepTimeouts_t;

