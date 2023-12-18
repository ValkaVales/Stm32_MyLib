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
    uint16_t pre_range_vcsel_period_pclks;
    uint16_t final_range_vcsel_period_pclks;
    uint16_t msrc_dss_tcc_mclks;
    uint32_t pre_range_mclks;
    uint32_t final_range_mclks;
    uint32_t msrc_dss_tcc_us;
    uint16_t pre_range_us;
    uint16_t final_range_us;
} sequenceStepTimeouts_t;

