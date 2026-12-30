/***********************************************************************************************************************
 * File        : Define_Tune.h
 * Layer       : App
 *               Service
 *               Driver
 *               Hal
 *               Common          <== HERE
 * Description : 코드명 선택 (빌드 시 변경) 및 코드명별 설정
 ***********************************************************************************************************************/
#ifndef DEFINE_TUNE_H
#define DEFINE_TUNE_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Define.h"

/* ====================================================================
 * 선택 항목 (빌드 전 이 한 줄만 변경)
 * ==================================================================== */
#define VEHICLE_CODENAME    SX3K_EV_AAF1    /* Define.h 코드명 중 선택 */

/* ====================================================================
 * SW 버전
 * ==================================================================== */
#define FW_VER_MAJOR 1 // 1.0
#define FW_VER_MINOR 8// 0.3
#define FW_YEAR 6      // 2026 -> 6
#define FW_MONTH 11    // 2026 . 10

/* ====================================================================
 * 코드명별 설정 (코드명 추가 시 블록 추가)
 * ==================================================================== */
#if (VEHICLE_CODENAME == NX5E_STD_AAF1)
#define CONFIG_AAF_ANGLE 90
#define CONFIG_AAF_TYPE EXTERNAL_TYPE
#define CONFIG_AAF_LOCATION LH_TYPE
#define CONFIG_AAF_INDEX AAF_1
#define CONFIG_AAF_TOTAL AAFx3
#define CONFIG_SENSOR_TOTAL SENSOR_NO
#define CONFIG_VEHICLE_ID VEHICLE_ID_NX5E
#define CONFIG_ENGINE_TYPE ENGINE_ICE_HEV
#define CONFIG_MODEL_TYPE MODEL_STD
#elif (VEHICLE_CODENAME == NX5E_STD_AAF2)
#define CONFIG_AAF_ANGLE 90
#define CONFIG_AAF_TYPE EXTERNAL_TYPE
#define CONFIG_AAF_LOCATION RH_TYPE
#define CONFIG_AAF_INDEX AAF_2
#define CONFIG_AAF_TOTAL AAFx3
#define CONFIG_SENSOR_TOTAL SENSOR_NO
#define CONFIG_VEHICLE_ID VEHICLE_ID_NX5E
#define CONFIG_ENGINE_TYPE ENGINE_ICE_HEV
#define CONFIG_MODEL_TYPE MODEL_STD
#elif (VEHICLE_CODENAME == NX5E_STD_AAF3)
#define CONFIG_AAF_ANGLE 90
#define CONFIG_AAF_TYPE INTERNAL_TYPE
#define CONFIG_AAF_LOCATION LH_TYPE
#define CONFIG_AAF_INDEX AAF_3
#define CONFIG_AAF_TOTAL AAFx3
#define CONFIG_SENSOR_TOTAL SENSOR_NO
#define CONFIG_VEHICLE_ID VEHICLE_ID_NX5E
#define CONFIG_ENGINE_TYPE ENGINE_ICE_HEV
#define CONFIG_MODEL_TYPE MODEL_STD
// --------------------------------------------------------------------
// NX5e NLINE
// --------------------------------------------------------------------
#elif (VEHICLE_CODENAME == NX5E_NLINE_AAF1)
#define CONFIG_AAF_ANGLE 90
#define CONFIG_AAF_TYPE INTERNAL_TYPE
#define CONFIG_AAF_LOCATION RH_TYPE
#define CONFIG_AAF_INDEX AAF_1
#define CONFIG_AAF_TOTAL AAFx2
#define CONFIG_SENSOR_TOTAL SENSOR_NO
#define CONFIG_VEHICLE_ID VEHICLE_ID_NX5E
#define CONFIG_ENGINE_TYPE ENGINE_ICE_HEV
#define CONFIG_MODEL_TYPE MODEL_NLINE
#elif (VEHICLE_CODENAME == NX5E_NLINE_AAF2)
#define CONFIG_AAF_ANGLE 90
#define CONFIG_AAF_TYPE INTERNAL_TYPE
#define CONFIG_AAF_LOCATION LH_TYPE
#define CONFIG_AAF_INDEX AAF_2
#define CONFIG_AAF_TOTAL AAFx2
#define CONFIG_SENSOR_TOTAL SENSOR_NO
#define CONFIG_VEHICLE_ID VEHICLE_ID_NX5E
#define CONFIG_ENGINE_TYPE ENGINE_ICE_HEV
#define CONFIG_MODEL_TYPE MODEL_NLINE
// --------------------------------------------------------------------
// SX3K STD ICE
// --------------------------------------------------------------------
#elif (VEHICLE_CODENAME == SX3K_STD_ICE_KR_AAF1)
#define CONFIG_AAF_ANGLE 68
#define CONFIG_AAF_TYPE EXTERNAL_TYPE
#define CONFIG_AAF_LOCATION LH_TYPE
#define CONFIG_AAF_INDEX AAF_1
#define CONFIG_AAF_TOTAL AAFx2
#define CONFIG_SENSOR_TOTAL SENSOR_NO
#define CONFIG_VEHICLE_ID VEHICLE_ID_SX3K_KR
#define CONFIG_ENGINE_TYPE ENGINE_ICE
#define CONFIG_MODEL_TYPE MODEL_STD
#elif (VEHICLE_CODENAME == SX3K_STD_ICE_KR_AAF2)
#define CONFIG_AAF_ANGLE 68
#define CONFIG_AAF_TYPE EXTERNAL_TYPE
#define CONFIG_AAF_LOCATION RH_TYPE // (CCW)
#define CONFIG_AAF_INDEX AAF_2
#define CONFIG_AAF_TOTAL AAFx2
#define CONFIG_SENSOR_TOTAL SENSOR_NO
#define CONFIG_VEHICLE_ID VEHICLE_ID_SX3K_KR
#define CONFIG_ENGINE_TYPE ENGINE_ICE
#define CONFIG_MODEL_TYPE MODEL_STD
// --------------------------------------------------------------------
// SX3K STD ICE
// --------------------------------------------------------------------
#elif (VEHICLE_CODENAME == SX3K_STD_ICE_NA_AAF1)
#define CONFIG_AAF_ANGLE 68
#define CONFIG_AAF_TYPE EXTERNAL_TYPE
#define CONFIG_AAF_LOCATION LH_TYPE
#define CONFIG_AAF_INDEX AAF_1
#define CONFIG_AAF_TOTAL AAFx2
#define CONFIG_SENSOR_TOTAL SENSOR_X2
#define CONFIG_VEHICLE_ID VEHICLE_ID_SX3K_NA
#define CONFIG_ENGINE_TYPE ENGINE_ICE
#define CONFIG_MODEL_TYPE MODEL_STD
#elif (VEHICLE_CODENAME == SX3K_STD_ICE_NA_AAF2)
#define CONFIG_AAF_ANGLE 68
#define CONFIG_AAF_TYPE EXTERNAL_TYPE
#define CONFIG_AAF_LOCATION RH_TYPE // (CCW)
#define CONFIG_AAF_INDEX AAF_2
#define CONFIG_AAF_TOTAL AAFx2
#define CONFIG_SENSOR_TOTAL SENSOR_X2
#define CONFIG_VEHICLE_ID VEHICLE_ID_SX3K_NA
#define CONFIG_ENGINE_TYPE ENGINE_ICE
#define CONFIG_MODEL_TYPE MODEL_STD
// --------------------------------------------------------------------
// SX3K STD HEV KR
// --------------------------------------------------------------------
#elif (VEHICLE_CODENAME == SX3K_STD_HEV_KR_AAF1)
#define CONFIG_AAF_ANGLE 68
#define CONFIG_AAF_TYPE EXTERNAL_TYPE
#define CONFIG_AAF_LOCATION LH_TYPE
#define CONFIG_AAF_INDEX AAF_1
#define CONFIG_AAF_TOTAL AAFx3
#define CONFIG_SENSOR_TOTAL SENSOR_NO
#define CONFIG_VEHICLE_ID VEHICLE_ID_SX3K_KR
#define CONFIG_ENGINE_TYPE ENGINE_HEV
#define CONFIG_MODEL_TYPE MODEL_STD
#elif (VEHICLE_CODENAME == SX3K_STD_HEV_KR_AAF2)
#define CONFIG_AAF_ANGLE 68
#define CONFIG_AAF_TYPE EXTERNAL_TYPE
#define CONFIG_AAF_LOCATION RH_TYPE
#define CONFIG_AAF_INDEX AAF_2
#define CONFIG_AAF_TOTAL AAFx3
#define CONFIG_SENSOR_TOTAL SENSOR_NO
#define CONFIG_VEHICLE_ID VEHICLE_ID_SX3K_KR
#define CONFIG_ENGINE_TYPE ENGINE_HEV
#define CONFIG_MODEL_TYPE MODEL_STD
#elif (VEHICLE_CODENAME == SX3K_STD_HEV_KR_AAF3)
#define CONFIG_AAF_ANGLE 90
#define CONFIG_AAF_TYPE EXTERNAL_TYPE
#define CONFIG_AAF_LOCATION RH_TYPE
#define CONFIG_AAF_INDEX AAF_3
#define CONFIG_AAF_TOTAL AAFx3
#define CONFIG_SENSOR_TOTAL SENSOR_NO
#define CONFIG_VEHICLE_ID VEHICLE_ID_SX3K_KR
#define CONFIG_ENGINE_TYPE ENGINE_HEV
#define CONFIG_MODEL_TYPE MODEL_STD
// --------------------------------------------------------------------
// SX3K STD HEV NA
// --------------------------------------------------------------------
#elif (VEHICLE_CODENAME == SX3K_STD_HEV_NA_AAF1)
#define CONFIG_AAF_ANGLE 68
#define CONFIG_AAF_TYPE EXTERNAL_TYPE
#define CONFIG_AAF_LOCATION LH_TYPE
#define CONFIG_AAF_INDEX AAF_1
#define CONFIG_AAF_TOTAL AAFx3
#define CONFIG_SENSOR_TOTAL SENSOR_X2
#define CONFIG_VEHICLE_ID VEHICLE_ID_SX3K_NA
#define CONFIG_ENGINE_TYPE ENGINE_HEV
#define CONFIG_MODEL_TYPE MODEL_STD
#elif (VEHICLE_CODENAME == SX3K_STD_HEV_NA_AAF2)
#define CONFIG_AAF_ANGLE 68
#define CONFIG_AAF_TYPE EXTERNAL_TYPE
#define CONFIG_AAF_LOCATION RH_TYPE
#define CONFIG_AAF_INDEX AAF_2
#define CONFIG_AAF_TOTAL AAFx3
#define CONFIG_SENSOR_TOTAL SENSOR_X2
#define CONFIG_VEHICLE_ID VEHICLE_ID_SX3K_NA
#define CONFIG_ENGINE_TYPE ENGINE_HEV
#define CONFIG_MODEL_TYPE MODEL_STD
#elif (VEHICLE_CODENAME == SX3K_STD_HEV_NA_AAF3)
#define CONFIG_AAF_ANGLE 90
#define CONFIG_AAF_TYPE EXTERNAL_TYPE
#define CONFIG_AAF_LOCATION RH_TYPE
#define CONFIG_AAF_INDEX AAF_3
#define CONFIG_AAF_TOTAL AAFx3
#define CONFIG_SENSOR_TOTAL SENSOR_X1
#define CONFIG_VEHICLE_ID VEHICLE_ID_SX3K_NA
#define CONFIG_ENGINE_TYPE ENGINE_HEV
#define CONFIG_MODEL_TYPE MODEL_STD
// --------------------------------------------------------------------
// SX3K NLINE ICE KR
// --------------------------------------------------------------------
#elif (VEHICLE_CODENAME == SX3K_NLINE_ICE_KR_AAF1)
#define CONFIG_AAF_ANGLE 72
#define CONFIG_AAF_TYPE EXTERNAL_TYPE
#define CONFIG_AAF_LOCATION LH_TYPE
#define CONFIG_AAF_INDEX AAF_1
#define CONFIG_AAF_TOTAL AAFx2
#define CONFIG_SENSOR_TOTAL SENSOR_NO
#define CONFIG_VEHICLE_ID VEHICLE_ID_SX3K_KR
#define CONFIG_ENGINE_TYPE ENGINE_ICE
#define CONFIG_MODEL_TYPE MODEL_NLINE
#elif (VEHICLE_CODENAME == SX3K_NLINE_ICE_KR_AAF2)
#define CONFIG_AAF_ANGLE 72
#define CONFIG_AAF_TYPE EXTERNAL_TYPE
#define CONFIG_AAF_LOCATION RH_TYPE
#define CONFIG_AAF_INDEX AAF_2
#define CONFIG_AAF_TOTAL AAFx2
#define CONFIG_SENSOR_TOTAL SENSOR_NO
#define CONFIG_VEHICLE_ID VEHICLE_ID_SX3K_KR
#define CONFIG_ENGINE_TYPE ENGINE_ICE
#define CONFIG_MODEL_TYPE MODEL_NLINE
// --------------------------------------------------------------------
// SX3K NLINE HEV KR
// --------------------------------------------------------------------
#elif (VEHICLE_CODENAME == SX3K_NLINE_HEV_KR_AAF1)
#define CONFIG_AAF_ANGLE 72
#define CONFIG_AAF_ERROR_ANGLE_CLOSE 3U
#define CONFIG_AAF_TYPE EXTERNAL_TYPE
#define CONFIG_AAF_LOCATION LH_TYPE
#define CONFIG_AAF_INDEX AAF_1
#define CONFIG_AAF_TOTAL AAFx3
#define CONFIG_SENSOR_TOTAL SENSOR_NO
#define CONFIG_VEHICLE_ID VEHICLE_ID_SX3K_KR
#define CONFIG_ENGINE_TYPE ENGINE_HEV
#define CONFIG_MODEL_TYPE MODEL_NLINE
#elif (VEHICLE_CODENAME == SX3K_NLINE_HEV_KR_AAF2)
#define CONFIG_AAF_ANGLE 72
#define CONFIG_AAF_ERROR_ANGLE_CLOSE 3U
#define CONFIG_AAF_TYPE EXTERNAL_TYPE
#define CONFIG_AAF_LOCATION RH_TYPE
#define CONFIG_AAF_INDEX AAF_2
#define CONFIG_AAF_TOTAL AAFx3
#define CONFIG_SENSOR_TOTAL SENSOR_NO
#define CONFIG_VEHICLE_ID VEHICLE_ID_SX3K_KR
#define CONFIG_ENGINE_TYPE ENGINE_HEV
#define CONFIG_MODEL_TYPE MODEL_NLINE
#elif (VEHICLE_CODENAME == SX3K_NLINE_HEV_KR_AAF3)
#define CONFIG_AAF_ANGLE 90
#define CONFIG_AAF_TYPE EXTERNAL_TYPE
#define CONFIG_AAF_LOCATION RH_TYPE
#define CONFIG_AAF_INDEX AAF_3
#define CONFIG_AAF_TOTAL AAFx3
#define CONFIG_SENSOR_TOTAL SENSOR_NO
#define CONFIG_VEHICLE_ID VEHICLE_ID_SX3K_KR
#define CONFIG_ENGINE_TYPE ENGINE_HEV
#define CONFIG_MODEL_TYPE MODEL_NLINE
// --------------------------------------------------------------------
// SX3K XRT ICE KR
// --------------------------------------------------------------------
#elif (VEHICLE_CODENAME == SX3K_XRT_ICE_KR_AAF1)
#define CONFIG_AAF_ANGLE 90
#define CONFIG_AAF_TYPE EXTERNAL_TYPE
#define CONFIG_AAF_LOCATION RH_TYPE
#define CONFIG_AAF_INDEX AAF_1
#define CONFIG_AAF_TOTAL AAFx1
#define CONFIG_SENSOR_TOTAL SENSOR_NO
#define CONFIG_VEHICLE_ID VEHICLE_ID_SX3K_KR
#define CONFIG_ENGINE_TYPE ENGINE_ICE_HEV
#define CONFIG_MODEL_TYPE MODEL_XRT
// --------------------------------------------------------------------
// SX3K XRT HEV KR
// --------------------------------------------------------------------
#elif (VEHICLE_CODENAME == SX3K_XRT_HEV_KR_AAF1)
#define CONFIG_AAF_ANGLE 90
#define CONFIG_AAF_TYPE EXTERNAL_TYPE
#define CONFIG_AAF_LOCATION RH_TYPE
#define CONFIG_AAF_INDEX AAF_1
#define CONFIG_AAF_TOTAL AAFx1
#define CONFIG_SENSOR_TOTAL SENSOR_NO
#define CONFIG_VEHICLE_ID VEHICLE_ID_SX3K_KR
#define CONFIG_ENGINE_TYPE ENGINE_ICE_HEV
#define CONFIG_MODEL_TYPE MODEL_XRT
// --------------------------------------------------------------------
// SX3K XRT HEV NA
// --------------------------------------------------------------------
#elif (VEHICLE_CODENAME == SX3K_XRT_HEV_NA_AAF1)
#define CONFIG_AAF_ANGLE 90
#define CONFIG_AAF_TYPE EXTERNAL_TYPE
#define CONFIG_AAF_LOCATION RH_TYPE
#define CONFIG_AAF_INDEX AAF_1
#define CONFIG_AAF_TOTAL AAFx1
#define CONFIG_SENSOR_TOTAL SENSOR_X3
#define CONFIG_VEHICLE_ID VEHICLE_ID_SX3K_NA
#define CONFIG_ENGINE_TYPE ENGINE_ICE_HEV
#define CONFIG_MODEL_TYPE MODEL_XRT
// --------------------------------------------------------------------
// NQ6E ICE KR
// --------------------------------------------------------------------
#elif (VEHICLE_CODENAME == NQ6E_ICE_KR_AAF1)
#define CONFIG_AAF_ANGLE 90
#define CONFIG_AAF_TYPE EXTERNAL_TYPE
#define CONFIG_AAF_LOCATION RH_TYPE
#define CONFIG_AAF_INDEX AAF_1
#define CONFIG_AAF_TOTAL AAFx2
#define CONFIG_SENSOR_TOTAL SENSOR_NO
#define CONFIG_VEHICLE_ID VEHICLE_ID_NQ6E
#define CONFIG_ENGINE_TYPE ENGINE_ICE_HEV
#define CONFIG_MODEL_TYPE MODEL_STD

#elif (VEHICLE_CODENAME == NQ6E_ICE_KR_AAF2)
#define CONFIG_AAF_ANGLE 90
#define CONFIG_AAF_TYPE EXTERNAL_TYPE
#define CONFIG_AAF_LOCATION LH_TYPE
#define CONFIG_AAF_INDEX AAF_2
#define CONFIG_AAF_TOTAL AAFx2
#define CONFIG_SENSOR_TOTAL SENSOR_NO
#define CONFIG_VEHICLE_ID VEHICLE_ID_NQ6E
#define CONFIG_ENGINE_TYPE ENGINE_ICE_HEV
#define CONFIG_MODEL_TYPE MODEL_STD
// --------------------------------------------------------------------
// NQ6E HEV KR
// --------------------------------------------------------------------
#elif (VEHICLE_CODENAME == NQ6E_HEV_KR_AAF1)
#define CONFIG_AAF_ANGLE 90
#define CONFIG_AAF_TYPE EXTERNAL_TYPE
#define CONFIG_AAF_LOCATION RH_TYPE
#define CONFIG_AAF_INDEX AAF_1
#define CONFIG_AAF_TOTAL AAFx2
#define CONFIG_SENSOR_TOTAL SENSOR_NO
#define CONFIG_VEHICLE_ID VEHICLE_ID_NQ6E
#define CONFIG_ENGINE_TYPE ENGINE_ICE_HEV
#define CONFIG_MODEL_TYPE MODEL_STD
#elif (VEHICLE_CODENAME == NQ6E_HEV_KR_AAF2)
#define CONFIG_AAF_ANGLE 90
#define CONFIG_AAF_TYPE EXTERNAL_TYPE
#define CONFIG_AAF_LOCATION LH_TYPE
#define CONFIG_AAF_INDEX AAF_2
#define CONFIG_AAF_TOTAL AAFx2
#define CONFIG_SENSOR_TOTAL SENSOR_NO
#define CONFIG_VEHICLE_ID VEHICLE_ID_NQ6E
#define CONFIG_ENGINE_TYPE ENGINE_ICE_HEV
#define CONFIG_MODEL_TYPE MODEL_STD
// --------------------------------------------------------------------
// SX3K EV 플랩
// --------------------------------------------------------------------
#elif (VEHICLE_CODENAME == SX3K_EV_AAF1)
#define CONFIG_AAF_ANGLE 110
#define CONFIG_AAF_ERROR_ANGLE 5U
#define CONFIG_AAF_ERROR_ANGLE_CLOSE 5U
#define CONFIG_AAF_TYPE EXTERNAL_TYPE
#define CONFIG_AAF_LOCATION RH_TYPE
#define CONFIG_AAF_INDEX AAF_1
#define CONFIG_AAF_TOTAL AAFx1
#define CONFIG_SENSOR_TOTAL SENSOR_NO
#define CONFIG_VEHICLE_ID VEHICLE_ID_SX3K_KR
#define CONFIG_ENGINE_TYPE ENGINE_EV
#define CONFIG_MODEL_TYPE MODEL_STD
#else
#error "VEHICLE_CODENAME : Define.h 코드명 중 선택"
#endif

#define VEHICLE_TYPE        ICE
#define AAF_INDEX           CONFIG_AAF_INDEX

/* 끝 위치에서 안쪽으로 들어오는 각도 (차종 블록에 없으면 7도) */
#ifndef CONFIG_AAF_ERROR_ANGLE
#define CONFIG_AAF_ERROR_ANGLE        7U
#endif
#ifndef CONFIG_AAF_ERROR_ANGLE_CLOSE
#define CONFIG_AAF_ERROR_ANGLE_CLOSE  7U
#endif
#define AAF_ERROR_ANGLE CONFIG_AAF_ERROR_ANGLE
#define AAF_ERROR_ANGLE_CLOSE CONFIG_AAF_ERROR_ANGLE_CLOSE

/* ====================================================================
 * 전체 각도별 스텝 범위 (CONFIG_AAF_ANGLE)
 * ==================================================================== */
#if (CONFIG_AAF_ANGLE == 68)
#define AAF_FULL_ANGLE 68U
#define STEP_POSITION_MINIMUM_RANGE 9700U
#define STEP_ReInit_MAXIMUM_RANGE 12000U
#define STEP_POSITION_MAXIMUM_RANGE 16500U//13100 EOL 설비 이전 16500은 임시
#define STEP_POSITION_MAXIMUM_Time 4500U
#elif (CONFIG_AAF_ANGLE == 72)
#define AAF_FULL_ANGLE 72U
#define STEP_POSITION_MINIMUM_RANGE 10000U
#define STEP_ReInit_MAXIMUM_RANGE 12500U
#define STEP_POSITION_MAXIMUM_RANGE 16500U//13500 16500은 임시
#define STEP_POSITION_MAXIMUM_Time 4500U
#elif (CONFIG_AAF_ANGLE == 90)
#define AAF_FULL_ANGLE 90U
#define STEP_POSITION_MINIMUM_RANGE 12000U
#define STEP_ReInit_MAXIMUM_RANGE 14500U
#define STEP_POSITION_MAXIMUM_RANGE 16500U//15500 16500은 임시
#define STEP_POSITION_MAXIMUM_Time 4500U
#elif (CONFIG_AAF_ANGLE == 110)
#define AAF_FULL_ANGLE 110U
#define STEP_POSITION_MINIMUM_RANGE 18000U
#define STEP_ReInit_MAXIMUM_RANGE 25000U
#define STEP_POSITION_MAXIMUM_RANGE 25000U
#define STEP_POSITION_MAXIMUM_Time 8000U
#endif

/* ====================================================================
 * Test / Option
 * ==================================================================== */
// For TC TEST DEFAULT 180 3minute
#define MINUTE_3 180U

// For Torque Test
// #define ENABLE_TORQUE_TEST
#define ALIVE_CHECK_ENABLE ON

/* ====================================================================
 * Step & Timing
 * ==================================================================== */

#define REFERENCE_POSITION 30000U // 30000

#define POSITION_MAXIMUM_RANGE 70000U
#define LIMITSTEP_MAXIMUM_RANGE 3000U

#define MOTOR_WAIT_TIME 30U // 30default

#define LIN_BUS_CHK_TIME_4_SEC 4000U

/* ====================================================================
 * ADC Voltage Thresholds (MQ5_AAF_V0.0 기준)
 * ==================================================================== */
#define ADC_POWER_ON_VOLTAGE 199U        /* 전원 인가 판단 (약 5.7V) */
#define ADC_DRIVER_RESET_VOLTAGE 218U    /* DRV8889 재설정 필요 (약 6.3V) */
#define ADC_UNDER_VOLTAGE_7V 244U
#define ADC_UNDER_VOLTAGE_8_5V 303U
#define ADC_UNDER_VOLTAGE_9V 323U
#define ADC_VOLTAGE_10V 363U
#define ADC_VOLTAGE_10_5V 383U
#define ADC_OVER_VOLTAGE_16V 601U
#define ADC_OVER_VOLTAGE_16_5V 621U
#define ADC_OVER_VOLTAGE_18V 680U
#define ADC_Detect_Time 3000U
#define ADC_Recovery_Time 1500U

/* ====================================================================
 * Stall
 * ==================================================================== */

#define MOTOR_CW_STALL_CHK_VALUE_LOW_VOLTAGE_1ST 50U  // 135  600 PPS 160
#define MOTOR_CCW_STALL_CHK_VALUE_LOW_VOLTAGE_1ST 50U // 145    600 PPS 160

#define MOTOR_CW_STALL_CHK_VALUE_NORMAL_VOLTAGE 50U  // 135  600 PPS 160
#define MOTOR_CCW_STALL_CHK_VALUE_NORMAL_VOLTAGE 50U // 145 600 PPS 160

#define STALL_CNT_DEFAULT 30000U
#define STALL_CNT_COMPARISON_VAL 5U // 15default
#define STALL_CHK_WAIT_TIME 250U    // 250

/* ====================================================================
 * 회로 단락 / 모터 에러
 * ==================================================================== */
#define FAULT_CLEAR_DELAY 200U       /* 검출 후 드라이버 Fault 해제까지 */
#define FAULT_RETRY_JUDGE_TIME 1000U /* 회로 단락 검출 후 재판정까지 */
#define OPEN_RETRY_JUDGE_TIME 800U   /* 모터 에러 검출 후 재판정까지 (Open Load 검출 최대 200ms) */
#define FAULT_WINDOW_TIME 10000U     /* 10초 동안 */
#define FAULT_CONFIRM_COUNT 10U      /* 10회 검출 시 확정 */

/* ====================================================================
 * LIN Alive / CheckSum Error (Limp Home 진입)
 * ==================================================================== */
// AliveError_Count LimpHome 진입, 최대값
#if (CONFIG_AAF_TOTAL == 1U)
#define ALIVE_ERROR_ENTRY_THRESHOLD (80U)
#define ALIVE_ERROR_MAX_COUNT (160U)
#elif (CONFIG_AAF_TOTAL == 2U)
#define ALIVE_ERROR_ENTRY_THRESHOLD (40U)
#define ALIVE_ERROR_MAX_COUNT (80U)
#elif (CONFIG_AAF_TOTAL == 3U)
#define ALIVE_ERROR_ENTRY_THRESHOLD (26U)
#define ALIVE_ERROR_MAX_COUNT (52U)
#else
#error "CONFIG_AAF_TOTAL must be 1, 2, or 3"
#endif

// CheckSumError_Count 진입, 최대값
#define CHKSUM_ERROR_ENTRY_THRESHOLD (80U)
#define CHKSUM_ERROR_MAX_COUNT (160U)

/* ====================================================================
 * 선택 값 검사
 * ==================================================================== */
#if (VEHICLE_TYPE != ICE) && (VEHICLE_TYPE != EV)
#error "VEHICLE_TYPE : ICE or EV"
#endif

#if (AAF_INDEX != AAF_1) && (AAF_INDEX != AAF_2) && (AAF_INDEX != AAF_3)
#error "AAF_INDEX : AAF_1 / AAF_2 / AAF_3"
#endif

#endif /* DEFINE_TUNE_H */
