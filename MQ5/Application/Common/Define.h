/***********************************************************************************************************************
 * File        : Define.h
 * Layer       : App
 *               Service
 *               Driver
 *               Hal
 *               Common          <== HERE
 * Description : 모든 계층에서 사용하는 공통 타입 / 고정 정의
 ***********************************************************************************************************************/
#ifndef DEFINE_H
#define DEFINE_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "common.h"

#ifndef USE_DEPRECATED_DEFINITION 
#error "Keil Target Options > C/C++ > Define : USE_DEPRECATED_DEFINITION is required" 
#endif

/* ====================================================================
 * 코드명 (Define_Tune.h VEHICLE_CODENAME 선택 값)
 * ==================================================================== */
#define MQ5_ICE_AAF1        (1U)
#define MQ5_ICE_AAF2        (2U)
#define MQ5_ICE_AAF3        (3U)
#define MQ5_EV_AAF1         (4U)
#define MQ5_EV_AAF2         (5U)
#define MQ5_EV_AAF3         (6U)
#define SX3K_EV_AAF1        (7U)

/* ====================================================================
 * 차종 (코드명별 VEHICLE_TYPE 값)
 * ==================================================================== */
#define ICE                 (1U)            /* ICE 차종 (EMS)         */
#define EV                  (2U)            /* EV 차종 (VCU(VPC))     */

/* ====================================================================
 * AAF 번호 (코드명별 AAF_INDEX 값, signal : AAF_Index)
 * ==================================================================== */
#define AAF_1               (1U)
#define AAF_2               (2U)
#define AAF_3               (3U)

/* ====================================================================
 * AAF 총 개수 (CONFIG_AAF_TOTAL 값, signal : TotalNumOfAAF)
 * ==================================================================== */
#define AAFx1               (1U)
#define AAFx2               (2U)
#define AAFx3               (3U)

/* ====================================================================
 * AAF 타입 (CONFIG_AAF_TYPE 값, signal : AAFx_Type)
 * ==================================================================== */
#define INTERNAL_TYPE       (0U)
#define EXTERNAL_TYPE       (1U)

/* ====================================================================
 * 장착 위치 (CONFIG_AAF_LOCATION 값)
 * ==================================================================== */
#define RH_TYPE             (0U)            /* OPEN = CCW, CLOSE = CW */
#define LH_TYPE             (1U)            /* OPEN = CW,  CLOSE = CCW */

/* ====================================================================
 * 센서 개수 (CONFIG_SENSOR_TOTAL 값)
 * ==================================================================== */
#define SENSOR_NO           (0U)
#define SENSOR_X1           (1U)
#define SENSOR_X2           (2U)
#define SENSOR_X3           (3U)
#define SENSOR_X4           (4U)

/* ====================================================================
 * 1ms / 1us 타이머 매크로
 * ==================================================================== */
#define TIMER_1MS(NAME) \
    if (G_Timer1msFlag.NAME##Flag == 1U) { \
        G_Timer1ms.NAME++; \
    }

#define TIMER_1US(NAME) \
    if (G_Timer1usFlag.NAME##Flag == 1U) { \
        G_Timer1us.NAME++; \
    }

/* ====================================================================
 * LIN Communication (EV)
 * ==================================================================== */
#define LIN_ID_AAFCTRL_RX     0x27U
#define LIN_ID_AAF1_RESP_TX   0x28U
#define LIN_ID_AAF2_RESP_TX   0x29U
#define LIN_ID_AAF3_RESP_TX   0x2AU
#define LIN_CONTROL_LEN       8U
#define LIN_RESPONSE_LEN      8U

/* ====================================================================
 * General
 * ==================================================================== */
#define OFF 0U
#define ON 1U
#define FAIL 0U
#define PASS 1U
#define WAITING 2U
#define UNKNOWN 0U
#define WAIT 0U
#define COMPLETE 1U
#define NO_ERROR 0U
#define Initial_Value 0U

/* ====================================================================
 * Position & Movement
 * ==================================================================== */
#define CLOSE 0U
#define OPEN_1ST 1U
#define OPEN_2ND 2U
#define OPEN 3U
#define DIAG_MODE_OPEN 4U
#define DIAG_MODE_CLOSE 5U
#define DIAG_MODE_AUTO 6U
#define UNKOWN_POSITION 7U

#define Unknown_Status 0U
#define Open_Status 1U
#define Close_Status 2U
#define FlapMoving_Status 3U

#define FLAP_START 0U
#define FLAP_MOVING 1U
#define FLAP_STOP 7U

#define START_INITIALIZATION 0U
#define CHECK_TRAVELRANGE 1U
#define TRAVEL_RANGE_ERROR 2U
#define NORMAL_INITIALIZATION 3U
#define WAIT_INITIALIZATION 4U
#define START_INITIALIZATION_CLOSE 3U
#define START_INITIALIZATION_OPEN 0U

#define DURING_INITIALIZATION 0U
#define NORMAL_FINISHED_INITIALIZATION 1U
#define ABNORMAL_FINISHED_INITIALIZATION 2U
#define INVALID_STATUS_OF_INITIALIZATION 3U

#define INITIALIZATION 1U
#define ANTIWAIT 2U

/* ====================================================================
 * Voltage Status
 * ==================================================================== */
#define LOW_VOLTAGE 1U
#define NORMAL_VOLTAGE 2U
#define HIGH_VOLTAGE 3U

/* ====================================================================
 * Motor Status
 * ==================================================================== */
#define MOTOR_NORMAL 0U
#define MOTOR_STALL 1U
#define MOTOR_FAULT 0x100U

/* ====================================================================
 * AAF Step
 * ==================================================================== */
#define AAF_WAITING 0U
#define AAF_OPERATE 1U
#define TRAVEL_RANGE_COMPLETE_CHECK 2U
#define CHECK_AAF_CONDITION 3U
#define AAF_INITIALIZATION 4U
#define FINISHED_OPERATE 5U

/* ====================================================================
 * Faults & Error Codes
 * ==================================================================== */
#define AAF_CIRCUIT_OPEN 1U
#define AAF_CIRCUIT_SHORT 1U
#define UNDER_VOLTAGE 1U
#define OVER_VOLTAGE 1U
#define OVER_CURRENT 0x800U
#define HIGH_TEMPERATURE 0x200U
#define NOT_OPEN_BY_EXTERNAL_FACTORS 1U
#define NOT_CLOSE_BY_EXTERNAL_FACTORS 2U
#define OPEN_CIRCUIT 1U
#define SHORT_CIRCUIT_BATTERY 1U
#define SHORT_CIRCUIT_GROUND 1U

#define No_ErrorStatus 0U
#define Open_ErrorStatus 1U
#define Close_ErrorStatus 2U

#define NORMAL_MODE 0U
#define Shutdown_Check 0U
#define Normal_Shutdown 1U
#define Memory_Range_Init 0U
#define Memory_Range_Break 15U

/* ====================================================================
 * Drive Mode (EV)
 * ==================================================================== */
#define NORMAL_DRIVE_MODE 0U
#define HIGH_SPEED_DRIVE_MODE 1U
#define ERROR_SPEED 0xFFU

#endif /* DEFINE_H */
