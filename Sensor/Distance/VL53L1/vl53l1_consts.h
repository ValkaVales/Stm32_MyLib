#pragma once

#include <zygo/core/types.h>
#include "Sensor/Distance/Common/common_distance_consts.h"

using namespace zygo;


#define VL53L1_I2C_DEVICE_ADDRESS  0x29

#ifdef USE_VL53L1

#define VL53L1X_MAX_RANGE_CM                  (300)
#define VL53L1X_DETECTION_CONE_DECIDEGREES    (270)
#define VL53L1X_TIMING_BUDGET                 (33)

#define VL53L1X_IMPLEMENTATION_VER_MAJOR      3
#define VL53L1X_IMPLEMENTATION_VER_MINOR      4
#define VL53L1X_IMPLEMENTATION_VER_SUB        0
#define VL53L1X_IMPLEMENTATION_VER_REVISION   0000

typedef i8 VL53L1X_ERROR;

#define SOFT_RESET                                          0x0000
#define I2C_SLAVE__DEVICE_ADDRESS                           0x0001
#define VHV_CONFIG__TIMEOUT_MACROP_LOOP_BOUND               0x0008
#define ALGO__CROSSTALK_COMPENSATION_PLANE_OFFSET_KCPS      0x0016
#define ALGO__CROSSTALK_COMPENSATION_X_PLANE_GRADIENT_KCPS  0x0018
#define ALGO__CROSSTALK_COMPENSATION_Y_PLANE_GRADIENT_KCPS  0x001A
#define ALGO__PART_TO_PART_RANGE_OFFSET_MM                  0x001E
#define MM_CONFIG__INNER_OFFSET_MM                          0x0020
#define MM_CONFIG__OUTER_OFFSET_MM                          0x0022
#define GPIO_HV_MUX__CTRL                                   0x0030
#define GPIO__TIO_HV_STATUS                                 0x0031
#define SYSTEM__INTERRUPT_CONFIG_GPIO                       0x0046
#define PHASECAL_CONFIG__TIMEOUT_MACROP                     0x004B
#define RANGE_CONFIG__TIMEOUT_MACROP_A_HI                   0x005E
#define RANGE_CONFIG__VCSEL_PERIOD_A                        0x0060
#define RANGE_CONFIG__VCSEL_PERIOD_B                        0x0063
#define RANGE_CONFIG__TIMEOUT_MACROP_B_HI                   0x0061
#define RANGE_CONFIG__TIMEOUT_MACROP_B_LO                   0x0062
#define RANGE_CONFIG__SIGMA_THRESH                          0x0064
#define RANGE_CONFIG__MIN_COUNT_RATE_RTN_LIMIT_MCPS         0x0066
#define RANGE_CONFIG__VALID_PHASE_HIGH                      0x0069
#define SYSTEM__INTERMEASUREMENT_PERIOD                     0x006C
#define SYSTEM__THRESH_HIGH                                 0x0072
#define SYSTEM__THRESH_LOW                                  0x0074
#define SD_CONFIG__WOI_SD0                                  0x0078
#define SD_CONFIG__INITIAL_PHASE_SD0                        0x007A
#define ROI_CONFIG__USER_ROI_CENTRE_SPAD                    0x007F
#define ROI_CONFIG__USER_ROI_REQUESTED_GLOBAL_XY_SIZE       0x0080
#define SYSTEM__SEQUENCE_CONFIG                             0x0081
#define SYSTEM__GROUPED_PARAMETER_HOLD                      0x0082
#define SYSTEM__INTERRUPT_CLEAR                             0x0086
#define SYSTEM__MODE_START                                  0x0087
#define RESULT__RANGE_STATUS                                0x0089
#define RESULT__DSS_ACTUAL_EFFECTIVE_SPADS_SD0              0x008C
#define RESULT__AMBIENT_COUNT_RATE_MCPS_SD                  0x0090
#define RESULT__FINAL_CROSSTALK_CORRECTED_RANGE_MM_SD0      0x0096
#define RESULT__PEAK_SIGNAL_COUNT_RATE_CROSSTALK_CORRECTED_MCPS_SD0  0x0098
#define RESULT__OSC_CALIBRATE_VAL                           0x00DE
#define FIRMWARE__SYSTEM_STATUS                             0x00E5
#define IDENTIFICATION__MODEL_ID                            0x010F
#define ROI_CONFIG__MODE_ROI_CENTRE_SPAD                    0x013E

#define ALGO__PART_TO_PART_RANGE_OFFSET_MM  0x001E
#define MM_CONFIG__INNER_OFFSET_MM          0x0020
#define MM_CONFIG__OUTER_OFFSET_MM          0x0022



#define ERROR_NONE                        ((VL53L1X_ERROR)  0) // +
#define ERROR_CALIBRATION_WARNING         ((VL53L1X_ERROR) - 1)
  /*!< Warning invalid calibration data may be in used
    \a  InitData()
    \a GetOffsetCalibrationData
    \a SetOffsetCalibrationData */
#define ERROR_MIN_CLIPPED             ((VL53L1X_ERROR) - 2)
  /*!< Warning parameter passed was clipped to min before to be applied */

#define ERROR_UNDEFINED             ((VL53L1X_ERROR) - 3)
  /*!< Unqualified error */
#define ERROR_INVALID_PARAMS              ((VL53L1X_ERROR) - 4) // +
  /*!< Parameter passed is invalid or out of range */
#define ERROR_NOT_SUPPORTED           ((VL53L1X_ERROR) - 5)
  /*!< Function is not supported in current mode or configuration */
#define ERROR_RANGE_ERROR             ((VL53L1X_ERROR) - 6)
  /*!< Device report a ranging error interrupt status */
#define ERROR_TIME_OUT              ((VL53L1X_ERROR) - 7)
  /*!< Aborted due to time out */
#define ERROR_MODE_NOT_SUPPORTED        ((VL53L1X_ERROR) - 8)
  /*!< Asked mode is not supported by the device */
#define ERROR_BUFFER_TOO_SMALL          ((VL53L1X_ERROR) - 9)
  /*!< ... */
#define ERROR_COMMS_BUFFER_TOO_SMALL      ((VL53L1X_ERROR) - 10)
  /*!< Supplied buffer is larger than I2C supports */
#define ERROR_GPIO_NOT_EXISTING         ((VL53L1X_ERROR) - 11)
  /*!< User tried to setup a non-existing GPIO pin */
#define ERROR_GPIO_FUNCTIONALITY_NOT_SUPPORTED  ((VL53L1X_ERROR) - 12)
  /*!< unsupported GPIO functionality */
#define ERROR_CONTROL_INTERFACE         ((VL53L1X_ERROR) - 13) // +
  /*!< error reported from IO functions */
#define ERROR_INVALID_COMMAND           ((VL53L1X_ERROR) - 14)
  /*!< The command is not allowed in the current device state
   *  (power down) */
#define ERROR_DIVISION_BY_ZERO          ((VL53L1X_ERROR) - 15)
  /*!< In the function a division by zero occurs */
#define ERROR_REF_SPAD_INIT           ((VL53L1X_ERROR) - 16)
  /*!< Error during reference SPAD initialization */
#define ERROR_GPH_SYNC_CHECK_FAIL         ((VL53L1X_ERROR) - 17)
  /*!<  GPH sync interrupt check fail - API out of sync with device*/
#define ERROR_STREAM_COUNT_CHECK_FAIL       ((VL53L1X_ERROR) - 18)
  /*!<  Stream count check fail - API out of sync with device */
#define ERROR_GPH_ID_CHECK_FAIL         ((VL53L1X_ERROR) - 19)
  /*!<  GPH ID check fail - API out of sync with device */
#define ERROR_ZONE_STREAM_COUNT_CHECK_FAIL    ((VL53L1X_ERROR) - 20)
  /*!<  Zone dynamic config stream count check failed - API out of sync */
#define ERROR_ZONE_GPH_ID_CHECK_FAIL      ((VL53L1X_ERROR) - 21)
  /*!<  Zone dynamic config GPH ID check failed - API out of sync */

#define ERROR_XTALK_EXTRACTION_NO_SAMPLE_FAIL   ((VL53L1X_ERROR) - 22)
  /*!<  Thrown when run_xtalk_extraction fn has 0 succesful samples
   * when using the full array to sample the xtalk. In this case there is
   * not enough information to generate new Xtalk parm info. The function
   * will exit and leave the current xtalk parameters unaltered */
#define ERROR_XTALK_EXTRACTION_SIGMA_LIMIT_FAIL ((VL53L1X_ERROR) - 23)
  /*!<  Thrown when run_xtalk_extraction fn has found that the
   * avg sigma estimate of the full array xtalk sample is > than the
   * maximal limit allowed. In this case the xtalk sample is too noisy for
   * measurement. The function will exit and leave the current xtalk parameters
   * unaltered. */


#define ERROR_OFFSET_CAL_NO_SAMPLE_FAIL       ((VL53L1X_ERROR) - 24)
  /*!<  Thrown if there one of stages has no valid offset calibration
   *  samples. A fatal error calibration not valid */
#define ERROR_OFFSET_CAL_NO_SPADS_ENABLED_FAIL  ((VL53L1X_ERROR) - 25)
  /*!<  Thrown if there one of stages has zero effective SPADS
   *  Traps the case when MM1 SPADs is zero.
   *  A fatal error calibration not valid */
#define ERROR_ZONE_CAL_NO_SAMPLE_FAIL       ((VL53L1X_ERROR) - 26)
  /*!<  Thrown if then some of the zones have no valid samples
   *  A fatal error calibration not valid */

#define ERROR_TUNING_PARM_KEY_MISMATCH       ((VL53L1X_ERROR) - 27)
  /*!<  Thrown if the tuning file key table version does not match with
   * expected value. The driver expects the key table version to match
   * the compiled default version number in the define
   * #TUNINGPARM_KEY_TABLE_VERSION_DEFAULT
   * */

#define WARNING_REF_SPAD_CHAR_NOT_ENOUGH_SPADS   ((VL53L1X_ERROR) - 28)
  /*!<  Thrown if there are less than 5 good SPADs are available. */
#define WARNING_REF_SPAD_CHAR_RATE_TOO_HIGH    ((VL53L1X_ERROR) - 29)
  /*!<  Thrown if the final reference rate is greater than
      the upper reference rate limit - default is 40 Mcps.
      Implies a minimum Q3 (x10) SPAD (5) selected */
#define WARNING_REF_SPAD_CHAR_RATE_TOO_LOW     ((VL53L1X_ERROR) - 30)
  /*!<  Thrown if the final reference rate is less than
      the lower reference rate limit - default is 10 Mcps.
      Implies maximum Q1 (x1) SPADs selected */


#define WARNING_OFFSET_CAL_MISSING_SAMPLES     ((VL53L1X_ERROR) - 31)
  /*!<  Thrown if there is less than the requested number of
   *  valid samples. */
#define WARNING_OFFSET_CAL_SIGMA_TOO_HIGH    ((VL53L1X_ERROR) - 32)
  /*!<  Thrown if the offset calibration range sigma estimate is greater
   *  than 8.0 mm. This is the recommended min value to yield a stable
   *  offset measurement */
#define WARNING_OFFSET_CAL_RATE_TOO_HIGH     ((VL53L1X_ERROR) - 33)
  /*!< Thrown when run_offset_calibration()  peak rate is greater
     than that 50.0Mcps. This is the recommended  max rate to avoid
     pile-up influencing the offset measurement */
#define WARNING_OFFSET_CAL_SPAD_COUNT_TOO_LOW  ((VL53L1X_ERROR) - 34)
  /*!< Thrown when run_offset_calibration() when one of stages
     range has less that 5.0 effective SPADS. This is the recommended
     min value to yield a stable offset */


#define WARNING_ZONE_CAL_MISSING_SAMPLES     ((VL53L1X_ERROR) - 35)
  /*!<  Thrown if one of more of the zones have less than
      the requested number of valid samples */
#define WARNING_ZONE_CAL_SIGMA_TOO_HIGH    ((VL53L1X_ERROR) - 36)
  /*!<  Thrown if one or more zones have sigma estimate value greater
   *  than 8.0 mm. This is the recommended min value to yield a stable
   *  offset measurement */
#define WARNING_ZONE_CAL_RATE_TOO_HIGH     ((VL53L1X_ERROR) - 37)
  /*!< Thrown if one of more zones have  peak rate higher than
      that 50.0Mcps. This is the recommended  max rate to avoid
     pile-up influencing the offset measurement */


#define WARNING_XTALK_MISSING_SAMPLES       ((VL53L1X_ERROR) - 38)
  /*!< Thrown to notify that some of the xtalk samples did not yield
   * valid ranging pulse data while attempting to measure
   * the xtalk signal in vl53l1_run_xtalk_extract(). This can signify any of
   * the zones are missing samples, for further debug information the
   * xtalk_results struct should be referred to. This warning is for
   * notification only, the xtalk pulse and shape have still been generated
   */
#define WARNING_XTALK_NO_SAMPLES_FOR_GRADIENT   ((VL53L1X_ERROR) - 39)
  /*!< Thrown to notify that some of teh xtalk samples used for gradient
   * generation did not yield valid ranging pulse data while attempting to
   * measure the xtalk signal in vl53l1_run_xtalk_extract(). This can signify
   * that any one of the zones 0-3 yielded no successful samples. The
   * xtalk_results struct should be referred to for further debug info.
   * This warning is for notification only, the xtalk pulse and shape
   * have still been generated.
   */
#define WARNING_XTALK_SIGMA_LIMIT_FOR_GRADIENT  ((VL53L1X_ERROR) - 40)
/*!< Thrown to notify that some of the xtalk samples used for gradient
   * generation did not pass the sigma limit check  while attempting to
   * measure the xtalk signal in vl53l1_run_xtalk_extract(). This can signify
   * that any one of the zones 0-3 yielded an avg sigma_mm value > the limit.
   * The xtalk_results struct should be referred to for further debug info.
   * This warning is for notification only, the xtalk pulse and shape
   * have still been generated.
   */

#define ERROR_NOT_IMPLEMENTED           ((VL53L1X_ERROR) - 41)
  /*!< Tells requested functionality has not been implemented yet or
   * not compatible with the device */
#define ERROR_PLATFORM_SPECIFIC_START       ((VL53L1X_ERROR) - 60)
  /*!< Tells the starting code for platform */
/** @} define_Error_group */

#endif // USE_VL53L1

