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
// --- NX5e STD (3ea) ---
#define NX5E_STD_AAF1 11
#define NX5E_STD_AAF2 12
#define NX5E_STD_AAF3 13

// --- NX5e NLINE (2ea) ---
#define NX5E_NLINE_AAF1 21
#define NX5E_NLINE_AAF2 22

// --- SX3K STD ICE KR (2ea) ---
#define SX3K_STD_ICE_KR_AAF1 31
#define SX3K_STD_ICE_KR_AAF2 32

// --- SX3K STD ICE NA (2ea) ---
#define SX3K_STD_ICE_NA_AAF1 41
#define SX3K_STD_ICE_NA_AAF2 42

// --- SX3K STD HEV KR (3ea) ---
#define SX3K_STD_HEV_KR_AAF1 51
#define SX3K_STD_HEV_KR_AAF2 52
#define SX3K_STD_HEV_KR_AAF3 53

// --- SX3K STD HEV NA (3ea) ---
#define SX3K_STD_HEV_NA_AAF1 61
#define SX3K_STD_HEV_NA_AAF2 62
#define SX3K_STD_HEV_NA_AAF3 63

// --- SX3K NLINE ICE KR (2ea) ---
#define SX3K_NLINE_ICE_KR_AAF1 71
#define SX3K_NLINE_ICE_KR_AAF2 72

// --- SX3K NLINE HEV KR (3ea) ---
#define SX3K_NLINE_HEV_KR_AAF1 81
#define SX3K_NLINE_HEV_KR_AAF2 82
#define SX3K_NLINE_HEV_KR_AAF3 83

// --- SX3K XRT ICE KR  (1ea) ---
#define SX3K_XRT_ICE_KR_AAF1 91

// --- SX3K XRT HEV KR (1ea) ---
#define SX3K_XRT_HEV_KR_AAF1 101

// --- SX3K XRT HEV NA (1ea) ---
#define SX3K_XRT_HEV_NA_AAF1 111

// --- NQ6E ICE KR (2ea) ---
#define NQ6E_ICE_KR_AAF1 121
#define NQ6E_ICE_KR_AAF2 122

// --- NQ6E HEV KR(2ea) ---
#define NQ6E_HEV_KR_AAF1 131
#define NQ6E_HEV_KR_AAF2 132

// --- SX3K EV 플랩 (1ea) ---
#define SX3K_EV_AAF1 141

/* ====================================================================
 * 차종 (코드명별 VEHICLE_TYPE 값)
 * ==================================================================== */
#define ICE                 (1U)            /* ICE 차종 (EMS)         */
#define EV                  (2U)            /* EV 차종 (VCU(VPC))     */

/* ====================================================================
 * 차량 / 엔진 / 모델 (SW 버전 진단 응답)
 * ==================================================================== */
// ===== VEHICLE =====
#define VEHICLE_ID_NX5E 0x01U
#define VEHICLE_ID_SX3K_KR 0x02U // SX3k 내수
#define VEHICLE_ID_SX3K_NA 0x03U // SX3k 북미
#define VEHICLE_ID_NQ6E 0x04U

// ===== ENGINE =====
#define ENGINE_ICE 0x10U
#define ENGINE_HEV 0x20U
#define ENGINE_ICE_HEV 0x30U
#define ENGINE_EV 0x40U

// ===== MODEL =====
#define MODEL_STD 0x01U
#define MODEL_NLINE 0x02U
#define MODEL_XRT 0x03U

// ===== 변환 =====

#define TO_BCD(v) ((uint8_t)((((v) / 10) << 4) | ((v) % 10)))
#define TO_YM_BYTE(y, m) ((uint8_t)(((y) << 4) | (m)))
#define TO_ENGINE_MODEL_BYTE(engine, model) ((uint8_t)((engine) | (model)))

/* ====================================================================
 * AAF 번호 (CONFIG_AAF_INDEX 값, signal : AAF_Index)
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
 * 1ms 타이머 매크로
 * ==================================================================== */
#define TIMER_1MS(NAME) \
    if (G_Timer1msFlag.NAME##Flag == 1U) { \
        G_Timer1ms.NAME++; \
    }

/* ====================================================================
 * General
 * ==================================================================== */
#define OFF 0U
#define ON 1U
#define FAIL 0U
#define PASS 1U
#ifndef TRUE
#define TRUE 1
#endif

#ifndef FALSE
#define FALSE 0
#endif
#define WAITING 2U
#define WAIT 0U
#define COMPLETE 1U
#define NO_ERROR 0U

/* ====================================================================
 * Position & Movement
 * ==================================================================== */
#define CLOSE 0U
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

#define DURING_INITIALIZATION 0U
#define NORMAL_FINISHED_INITIALIZATION 1U
#define ABNORMAL_FINISHED_INITIALIZATION 2U

#define INITIALIZATION 1U
#define ANTIWAIT 2U

/* ====================================================================
 * Voltage Status
 * ==================================================================== */
#define LOW_VOLTAGE 1U
#define NORMAL_VOLTAGE 3U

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

#define No_ErrorStatus 0U
#define Open_ErrorStatus 1U
#define Close_ErrorStatus 2U

#define Freeze_Hold_Off 0U
#define Freeze_Hold_On 1U

#define Shutdown_Check 0U
#define Normal_Shutdown 1U
#define Memory_Range_Init 0U
#define Memory_Range_Break 15U

#endif /* DEFINE_H */
