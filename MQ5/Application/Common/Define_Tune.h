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
 * 코드명별 설정 (코드명 추가 시 블록 추가)
 * ==================================================================== */
#if   (VEHICLE_CODENAME == MQ5_ICE_AAF1)
    #define VEHICLE_TYPE    ICE
    #define AAF_INDEX       AAF_1

#elif (VEHICLE_CODENAME == MQ5_ICE_AAF2)
    #define VEHICLE_TYPE    ICE
    #define AAF_INDEX       AAF_2

#elif (VEHICLE_CODENAME == MQ5_ICE_AAF3)
    #define VEHICLE_TYPE    ICE
    #define AAF_INDEX       AAF_3

#elif (VEHICLE_CODENAME == MQ5_EV_AAF1)
    #define VEHICLE_TYPE    EV
    #define AAF_INDEX       AAF_1

#elif (VEHICLE_CODENAME == MQ5_EV_AAF2)
    #define VEHICLE_TYPE    EV
    #define AAF_INDEX       AAF_2

#elif (VEHICLE_CODENAME == MQ5_EV_AAF3)
    #define VEHICLE_TYPE    EV
    #define AAF_INDEX       AAF_3

#elif (VEHICLE_CODENAME == SX3K_EV_AAF1)
    #define VEHICLE_TYPE            EV
    #define AAF_INDEX               AAF_1
    #define CONFIG_AAF_ANGLE        110
    #define CONFIG_AAF_TYPE         EXTERNAL_TYPE
    #define CONFIG_AAF_LOCATION     RH_TYPE
    #define CONFIG_AAF_INDEX        AAF_INDEX
    #define CONFIG_AAF_TOTAL        AAFx1
    #define CONFIG_SENSOR_TOTAL     SENSOR_NO
    #define LDC_OFF_IGNORE_TIME     300U

#else
    #error "VEHICLE_CODENAME : Define.h 코드명 중 선택"
#endif

/* ====================================================================
 * 전체 각도별 스텝 범위 (CONFIG_AAF_ANGLE)
 * ==================================================================== */
#if   (CONFIG_AAF_ANGLE == 68)
    #define AAF_FULL_ANGLE              68U
    #define STEP_POSITION_MINIMUM_RANGE 9000U
    #define STEP_POSITION_MAXIMUM_RANGE 13000U
#elif (CONFIG_AAF_ANGLE == 72)
    #define AAF_FULL_ANGLE              72U
    #define STEP_POSITION_MINIMUM_RANGE 9000U
    #define STEP_POSITION_MAXIMUM_RANGE 13000U
#elif (CONFIG_AAF_ANGLE == 90)
    #define AAF_FULL_ANGLE              90U
    #define STEP_POSITION_MINIMUM_RANGE 12000U
    #define STEP_POSITION_MAXIMUM_RANGE 15500U
#elif (CONFIG_AAF_ANGLE == 110)
    #define AAF_FULL_ANGLE              110U
    #define STEP_POSITION_MINIMUM_RANGE 18000U
    #define STEP_POSITION_MAXIMUM_RANGE 23000U
#endif

/* ====================================================================
 * Test / Option
 * ==================================================================== */
#define MINUTE_3 180U

//#define ENABLE_TORQUE_TEST
//#define ENABLE_TORQUE_LIN_COMMUNICATION
//#define AAF_HIGH_SPEED_MODE_ENABLE

/* ====================================================================
 * Angle
 * ==================================================================== */
#define AAF_1ST_OPEN_ANGLE 60U
#define AAF_2ST_OPEN_ANGLE 30U
#define AAF_ERROR_ANGLE 5U

/* ====================================================================
 * Step & Timing
 * ==================================================================== */
#define REFERENCE_POSITION 30000U
#define LIMIT_POSITION 1800U
#define TOLERANCE 100U
#define ERROR_RANGE 5U
#define INIT_ACTION_POSITION 1450U
#define POSITION_MAXIMUM_RANGE 70000U
#define LIMITSTEP_MAXIMUM_RANGE 3000U
#define MOTOR_WAIT_TIME 50U
#define LIN_BUS_CHK_TIME_4_SEC 4000U
#define SLEEP_BACKOFF_DIVIDER 2U
#define SLEEP_GUARD_TIME 30000U
#define ADC_Detect_Time 3000U

/* ====================================================================
 * ADC Voltage Thresholds (MQ5_AAF_V0.0 기준)
 * ==================================================================== */
#define ADC_UNDER_VOLTAGE_7V 244U
#define ADC_UNDER_VOLTAGE_8_5V 303U
#define ADC_UNDER_VOLTAGE_9V 323U
#define ADC_VOLTAGE_10V 363U
#define ADC_VOLTAGE_10_5V 383U
#define ADC_VOLTAGE_14V 521U
#define ADC_VOLTAGE_15V 561U
#define ADC_OVER_VOLTAGE_16V 601U
#define ADC_OVER_VOLTAGE_16_5V 621U
#define ADC_OVER_VOLTAGE_18V 680U

/* ====================================================================
 * Stall
 * ==================================================================== */
#define MOTOR_STALL_CHK_NORMAL_VALUE 160U
#define MOTOR_CW_STALL_CHK_HIGH_VALUE 255U
#define MOTOR_CCW_STALL_CHK_HIGH_VALUE 255U
#define INIT_STALL_TH 30U
#define STALL_TH_LOW_VOLTAGE 15U
#define STALL_TH_NORMAL_VOLTAGE 15U
#define STALL_TH_HIGH_VOLTAGE 15U
#define STALL_CNT_DEFAULT 30000U
#define STALL_CHK_WAIT_TIME 250U

/* ====================================================================
 * High Speed Mode (EV)
 * ==================================================================== */
#define ENTER_HIGH_SPEED 145U
#define EXIT_HIGH_SPEED 135U
#define EXIT_HIGH_SPEED_TIME 10000U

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
