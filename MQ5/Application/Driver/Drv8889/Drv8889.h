/***********************************************************************************************************************
 * File        : Drv8889.h
 * Layer       : App
 *               Service
 *               Driver          <== HERE
 *               Hal
 *               Common
 * Description : DRV8889A-Q1 스텝모터 드라이버 레지스터 정의 및 인터페이스 (SPI / 핀 / STEP 펄스)
 ***********************************************************************************************************************/
#ifndef DRV8889_H
#define DRV8889_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Define.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
/* ====================================================================
 * 레지스터 주소
 * ==================================================================== */
#define DRV_FAULT       0x00U   /* (R)  Fault Status  */
#define DRV_DIAG1       0x01U   /* (R)  Diag Status 1 */
#define DRV_DIAG2       0x02U   /* (R)  Diag Status 2 */
#define DRV_CTRL1       0x03U   /* (RW) */
#define DRV_CTRL2       0x04U   /* (RW) */
#define DRV_CTRL3       0x05U   /* (RW) */
#define DRV_CTRL4       0x06U   /* (RW) */
#define DRV_CTRL5       0x07U   /* (RW) */
#define DRV_CTRL6       0x08U   /* (RW) */
#define DRV_CTRL7       0x09U   /* (R)  TRQ_COUNT */
#define DRV_CTRL8       0x0AU   /* (R)  REV_ID    */

/* ====================================================================
 * SDO 상태 비트 (응답 프레임 상위 바이트, B15~B14 = 11b 고정)
 * ==================================================================== */
#define DRV_STS_UVLO        0x2000U     /* B13 저전압            */
#define DRV_STS_CPUV        0x1000U     /* B12 차지펌프 저전압   */
#define DRV_STS_OCP         0x0800U     /* B11 과전류            */
#define DRV_STS_STL         0x0400U     /* B10 스톨 (HW)         */
#define DRV_STS_TF          0x0200U     /* B9  과열              */
#define DRV_STS_OL          0x0100U     /* B8  Open Load         */

/* ====================================================================
 * CTRL1 (0x03) : TRQ_DAC[7:4] | RSVD[3:2] | SLEW_RATE[1:0]
 * ==================================================================== */
/* TRQ_DAC[3:0] → bit7-4 (<<4). 토크(전류) 스케일 */
typedef enum {
    TRQ_DAC_100     = (0x0U << 4),   /* 100% (기본값) */
    TRQ_DAC_93_75   = (0x1U << 4),   /* 93.75% */
    TRQ_DAC_87_5    = (0x2U << 4),   /* 87.5%  */
    TRQ_DAC_81_25   = (0x3U << 4),   /* 81.25% */
    TRQ_DAC_75      = (0x4U << 4),   /* 75%    */
    TRQ_DAC_68_75   = (0x5U << 4),   /* 68.75% */
    TRQ_DAC_62_5    = (0x6U << 4),   /* 62.5%  */
    TRQ_DAC_56_25   = (0x7U << 4),   /* 56.25% */
    TRQ_DAC_50      = (0x8U << 4),   /* 50%    */
    TRQ_DAC_43_75   = (0x9U << 4),   /* 43.75% */
    TRQ_DAC_37_5    = (0xAU << 4),   /* 37.5%  */
    TRQ_DAC_31_25   = (0xBU << 4),   /* 31.25% */
    TRQ_DAC_25      = (0xCU << 4),   /* 25%    */
    TRQ_DAC_18_75   = (0xDU << 4),   /* 18.75% */
    TRQ_DAC_12_5    = (0xEU << 4),   /* 12.5%  */
    TRQ_DAC_6_25    = (0xFU << 4)    /* 6.25%  */
} Drv_TrqDac_t;

/* SLEW_RATE[1:0] → bit1-0 (<<0) */
typedef enum {
    SLEW_RATE_10V   = (0x0U << 0),   /* 10 V/us (기본값) */
    SLEW_RATE_35V   = (0x1U << 0),   /* 35 V/us */
    SLEW_RATE_50V   = (0x2U << 0),   /* 50 V/us */
    SLEW_RATE_105V  = (0x3U << 0)    /* 105 V/us */
} Drv_SlewRate_t;

/* ====================================================================
 * CTRL2 (0x04) : DIS_OUT[7] | RSVD[6:5] | TOFF[4:3] | DECAY[2:0]
 * ==================================================================== */
/* DIS_OUT → bit7 */
typedef enum {
    DIS_OUT_ENABLE  = (0x0U << 7),   /* 출력 enable */
    DIS_OUT_HIZ     = (0x1U << 7)    /* 출력 Hi-Z (DRV8889A-Q1 기본값) */
} Drv_DisOut_t;

/* TOFF[1:0] → bit4-3 (<<3) */
typedef enum {
    TOFF_7US        = (0x0U << 3),   /* 7 us  */
    TOFF_16US       = (0x1U << 3),   /* 16 us (기본값) */
    TOFF_24US       = (0x2U << 3),   /* 24 us */
    TOFF_32US       = (0x3U << 3)    /* 32 us */
} Drv_Toff_t;

/* DECAY[2:0] → bit2-0 (<<0) */
typedef enum {
    DECAY_SLOW_SLOW         = (0x0U << 0),  /* inc SLOW, dec SLOW */
    DECAY_SLOW_MIXED30      = (0x1U << 0),  /* inc SLOW, dec MIXED 30% */
    DECAY_SLOW_MIXED60      = (0x2U << 0),  /* inc SLOW, dec MIXED 60% */
    DECAY_SLOW_FAST         = (0x3U << 0),  /* inc SLOW, dec FAST */
    DECAY_MIXED30_MIXED30   = (0x4U << 0),  /* inc MIXED30, dec MIXED30 */
    DECAY_MIXED60_MIXED60   = (0x5U << 0),  /* inc MIXED60, dec MIXED60 */
    DECAY_SMART_DYNAMIC     = (0x6U << 0),  /* Smart tune Dynamic Decay */
    DECAY_SMART_RIPPLE      = (0x7U << 0)   /* Smart tune Ripple Control (기본값) */
} Drv_Decay_t;

/* ====================================================================
 * CTRL3 (0x05) : DIR[7] | STEP[6] | SPI_DIR[5] | SPI_STEP[4] | MICROSTEP[3:0]
 * ==================================================================== */
/* DIR → bit7 (SPI_DIR=1일 때만 유효) */
typedef enum {
    DIR_PIN_LOW     = (0x0U << 7),   /* (기본값) */
    DIR_PIN_HIGH    = (0x1U << 7)
} Drv_Dir_t;

/* STEP → bit6 (SPI_STEP=1일 때만 유효, self-clearing) */
typedef enum {
    STEP_NONE       = (0x0U << 6),   /* (기본값) */
    STEP_ADVANCE    = (0x1U << 6)    /* indexer 1스텝 진행 */
} Drv_Step_t;

/* SPI_DIR → bit5 (방향 소스 선택) */
typedef enum {
    SPI_DIR_PIN     = (0x0U << 5),   /* DIR 핀 따름 (기본값) */
    SPI_DIR_REG     = (0x1U << 5)    /* SPI DIR 비트 따름 */
} Drv_SpiDir_t;

/* SPI_STEP → bit4 (스텝 소스 선택) */
typedef enum {
    SPI_STEP_PIN    = (0x0U << 4),   /* STEP 핀 따름 (기본값) */
    SPI_STEP_REG    = (0x1U << 4)    /* SPI STEP 비트 따름 */
} Drv_SpiStep_t;

/* MICROSTEP_MODE[3:0] → bit3-0 (<<0) */
typedef enum {
    MICROSTEP_FULL_100  = (0x0U << 0),  /* Full step (2상), 100% 전류 (기본값) */
    MICROSTEP_FULL_71   = (0x1U << 0),  /* Full step (2상), 71% 전류 */
    MICROSTEP_NONCIRC   = (0x2U << 0),  /* Non-circular 1/2 step */
    MICROSTEP_1_2       = (0x3U << 0),  /* 1/2 step */
    MICROSTEP_1_4       = (0x4U << 0),  /* 1/4 step */
    MICROSTEP_1_8       = (0x5U << 0),  /* 1/8 step */
    MICROSTEP_1_16      = (0x6U << 0),  /* 1/16 step */
    MICROSTEP_1_32      = (0x7U << 0),  /* 1/32 step */
    MICROSTEP_1_64      = (0x8U << 0),  /* 1/64 step */
    MICROSTEP_1_128     = (0x9U << 0),  /* 1/128 step */
    MICROSTEP_1_256     = (0xAU << 0)   /* 1/256 step */
} Drv_Microstep_t;

/* ====================================================================
 * CTRL4 (0x06) : CLR_FLT[7] | LOCK[6:4] | EN_OL[3] | OCP_MODE[2] | OTSD_MODE[1] | TW_REP[0]
 * ==================================================================== */
/* CLR_FLT → bit7 (자동 self-clear) */
typedef enum {
    CLR_FLT_NONE    = (0x0U << 7),   /* (기본값) */
    CLR_FLT_CLEAR   = (0x1U << 7)    /* latched fault clear */
} Drv_ClrFlt_t;

/* LOCK[2:0] → bit6-4 (<<4) */
typedef enum {
    LOCK_UNLOCK     = (0x3U << 4),   /* 011b = unlock (기본값) */
    LOCK_LOCK       = (0x6U << 4)    /* 110b = lock */
} Drv_Lock_t;

/* EN_OL → bit3 (open load 검출) */
typedef enum {
    EN_OL_OFF       = (0x0U << 3),   /* (기본값) */
    EN_OL_ON        = (0x1U << 3)    /* open load 검출 enable */
} Drv_EnOl_t;

/* OCP_MODE → bit2 (과전류 대응) */
typedef enum {
    OCP_LATCH       = (0x0U << 2),   /* latched fault (기본값) */
    OCP_RETRY       = (0x1U << 2)    /* 자동 재시도 */
} Drv_OcpMode_t;

/* OTSD_MODE → bit1 (과온 대응) */
typedef enum {
    OTSD_LATCH      = (0x0U << 1),   /* latched fault (기본값) */
    OTSD_RECOVER    = (0x1U << 1)    /* 자동 복구 */
} Drv_OtsdMode_t;

/* TW_REP → bit0 (과온/저온 경고 보고) */
typedef enum {
    TW_NO_REP       = (0x0U << 0),   /* nFAULT 미보고 (기본값) */
    TW_REP          = (0x1U << 0)    /* nFAULT 보고 */
} Drv_TwRep_t;

/* ====================================================================
 * CTRL5 (0x07) : RSVD[7:6] | STL_LRN[5] | EN_STL[4] | STL_REP[3] | OL_TIME[2:1] | EN_SR_BLANK[0]
 * ==================================================================== */
/* STL_LRN → bit5 (stall 학습, self-clear) */
typedef enum {
    STL_LRN_NONE    = (0x0U << 5),   /* (기본값) */
    STL_LRN_START   = (0x1U << 5)    /* stall count 학습 시작 */
} Drv_StlLrn_t;

/* EN_STL → bit4 (stall 검출) */
typedef enum {
    EN_STL_OFF      = (0x0U << 4),   /* stall 검출 disable (기본값) */
    EN_STL_ON       = (0x1U << 4)    /* stall 검출 enable */
} Drv_EnStl_t;

/* STL_REP → bit3 (stall nFAULT 보고) */
typedef enum {
    STL_REP_OFF     = (0x0U << 3),   /* nFAULT 미보고 (SPI STL 비트로 확인) */
    STL_REP_ON      = (0x1U << 3)    /* nFAULT 보고 (기본값) */
} Drv_StlRep_t;

/* CTRL5 EN_SR_BLANK → bit0 (DRV8889A-Q1 전용) */
typedef enum {
    EN_SR_BLANK_OFF = (0x0U << 0),   /* 500 ns 블랭킹 (기본값) */
    EN_SR_BLANK_ON  = (0x1U << 0)
} Drv_EnSrBlank_t;

/* ====================================================================
 * CTRL6 (0x08) : STALL_TH[7:0]  (0 = 0 count, 0xFF = 255 counts)
 * ==================================================================== */

/* ====================================================================
 * 방향 (DIR 핀)
 * ==================================================================== */
typedef enum {
    DRV8889_DIR_CCW = 0,                /* DIR Low  */
    DRV8889_DIR_CW  = 1                 /* DIR High */
} Drv8889_DirType;

void    Drv8889_Init(void);                                 /* CTRL1~6 설정 쓰기 (Wakeup 후 호출) */
void    Drv8889_Wakeup(void);                               /* nSLEEP High, 출력 OFF 유지 */
void    Drv8889_Sleep(void);                                /* 출력 OFF, nSLEEP Low, DIR Low */
void    Drv8889_Enable(void);                               /* 출력 ON  (DRVOFF Low)  */
void    Drv8889_Disable(void);                              /* 출력 OFF (DRVOFF High) */
void    Drv8889_SetDirection(Drv8889_DirType Dir);          /* DIR 핀 설정 */
void    Drv8889_StepStart(void);                            /* STEP 펄스 출력 시작 */
void    Drv8889_StepStop(void);                             /* STEP 펄스 정지 (Low) */
sint32  Drv8889_GetStepPosition(void);                      /* 스텝 위치 (CW +1, CCW -1) */
void    Drv8889_SetStepPosition(sint32 Position);           /* 스텝 위치 설정 */
uint16  Drv8889_ReadReg(uint8 Addr);                        /* 레지스터 읽기, SDO 16bit 반환 (상위 = 상태, 하위 = 데이터) */
uint16  Drv8889_WriteReg(uint8 Addr, uint8 Data);           /* 레지스터 쓰기, SDO 16bit 반환 */
void    Drv8889_WriteCtrl1(Drv_TrqDac_t Trq, Drv_SlewRate_t Slew);  /* 토크 / 슬루율 변경 */
void    Drv8889_WriteCtrl6(uint8 StallTh);                  /* 스톨 임계값 변경 */
void    Drv8889_FaultClear(void);                           /* Latched Fault 클리어 후 상태 갱신 */
uint16  Drv8889_GetStatus(void);                            /* 마지막 SDO 응답 (DRV_STS_xxx 로 확인) */
boolean Drv8889_IsStallBitSet(void);                        /* 마지막 SDO 응답의 스톨 비트 */

#endif /* DRV8889_H */
