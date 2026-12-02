/***********************************************************************************************************************
 * File        : Drv8889.c
 * Layer       : App
 *               Service
 *               Driver          <== HERE
 *               Hal
 *               Common
 * Description : DRV8889A-Q1 제어 (핀 / SPI 레지스터)
 ***********************************************************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Drv8889.h"
#include "Drv8889_Tune.h"
#include "Dio.h"
#include "Spi.h"
#include "Tms.h"
#include "Pwm.h"
#include "interrupt_LX61101.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
/*
 * SDI 프레임
 *  B15 = 0, B14 = W0 (1 읽기 / 0 쓰기), B13~B9 = 주소 A4~A0, B8 = Don't care, B7~B0 = 데이터
 */
#define DRV8889_READ_BIT                (0x4000U)       /* B14 W0 = 1 : 읽기 */
#define DRV8889_ADDR_POS                (9U)            /* 주소 A0 위치 (B9) */
#define DRV8889_ADDR_MSK                (0x1FU)         /* 주소 5bit */
#define DRV8889_FRAME_ADDR(Addr)        ((uint16)(((uint16)(Addr) & DRV8889_ADDR_MSK) << DRV8889_ADDR_POS))
#define DRV8889_FRAME_READ(Addr)        ((uint16)(DRV8889_READ_BIT | DRV8889_FRAME_ADDR(Addr)))
#define DRV8889_FRAME_WRITE(Addr, Data) ((uint16)(DRV8889_FRAME_ADDR(Addr) | (uint16)(Data)))

/*
 * 칩 타이밍
 *  - t(HI_nSCS) 프레임 사이 nSCS High 최소 2us → 1us 틱 오차를 고려해 3us
 *  - t(READY) 전원 인가 후 SPI 준비 최대 1ms, tWAKE(DRV8889A-Q1) nSLEEP High 후 SPI 준비 최대 200us → 1ms
 */
#define DRV8889_SPI_GAP_US          (3U)                    /* t(HI_nSCS) 2us + 틱 오차        */
#define DRV8889_WAKEUP_US           (1000U)                 /* t(READY) 1ms                    */

static uint16 Drv8889_Status = 0U;                          /* 마지막 SDO 응답 */
static volatile Drv8889_DirType Drv8889_Dir = DRV8889_DIR_CCW; /* 현재 DIR 핀 상태 */
static volatile sint32 Drv8889_StepPos = 0;                 /* 스텝 위치 (CW +1, CCW -1) */

/* us 대기 (인터럽트 차단 없음) */
static void Drv8889_WaitUs(uint32 Us)
{
    uint32 Start = Tms_GetTickUs();

    while ((Tms_GetTickUs() - Start) < Us) { }
}

/* 1프레임 송수신 : nSCS Low → 16bit 송수신 → nSCS High → 프레임 간격 대기 */
static uint16 Drv8889_Transfer(uint16 TxFrame, uint32 GapUs)
{
    uint16 RxFrame;

    Dio_WriteChannel(DIO_CH_NSCS, STD_LOW);
    RxFrame = Spi_Transfer(TxFrame);
    Dio_WriteChannel(DIO_CH_NSCS, STD_HIGH);

    Drv8889_WaitUs(GapUs);

    Drv8889_Status = RxFrame;

    return RxFrame;
}

/* SPI 준비 대기 후 CTRL1~6 쓰기 (CTRL2 로 DIS_OUT 해제) */
void Drv8889_Init(void)
{
    Drv8889_WaitUs(DRV8889_WAKEUP_US);

    (void)Drv8889_WriteReg(DRV_CTRL1, DRV8889_CTRL1);
    (void)Drv8889_WriteReg(DRV_CTRL2, DRV8889_CTRL2);
    (void)Drv8889_WriteReg(DRV_CTRL3, DRV8889_CTRL3);
    (void)Drv8889_WriteReg(DRV_CTRL4, DRV8889_CTRL4);
    (void)Drv8889_WriteReg(DRV_CTRL5, DRV8889_CTRL5);
    (void)Drv8889_WriteReg(DRV_CTRL6, DRV8889_CTRL6);
}

void Drv8889_Wakeup(void)
{
    Dio_WriteChannel(DIO_CH_DRVOFF,    STD_HIGH);
    Dio_WriteChannel(DIO_CH_DRV_SLEEP, STD_HIGH);
}

void Drv8889_Sleep(void)
{
    Dio_WriteChannel(DIO_CH_DRVOFF,    STD_HIGH);
    Pwm_StopStep();
    Dio_WriteChannel(DIO_CH_DRV_SLEEP, STD_LOW);
    Dio_WriteChannel(DIO_CH_DIR,       STD_LOW);
    Drv8889_Dir = DRV8889_DIR_CCW;
}

void Drv8889_Enable(void)
{
    Dio_WriteChannel(DIO_CH_DRVOFF, STD_LOW);
}

void Drv8889_Disable(void)
{
    Dio_WriteChannel(DIO_CH_DRVOFF, STD_HIGH);
}

void Drv8889_SetDirection(Drv8889_DirType Dir)
{
    Dio_WriteChannel(DIO_CH_DIR, (Dir == DRV8889_DIR_CW) ? STD_HIGH : STD_LOW);
    Drv8889_Dir = Dir;
}

void Drv8889_StepStart(void)
{
    Pwm_StartStep();
}

void Drv8889_StepStop(void)
{
    Pwm_StopStep();
}

sint32 Drv8889_GetStepPosition(void)
{
    return Drv8889_StepPos;
}

void Drv8889_SetStepPosition(sint32 Position)
{
    Drv8889_StepPos = Position;
}

/* STEP 펄스 1개 출력마다 호출 (MFTR1 Overflow 콜백) : DRV8889 스텝 생성 함수 */
void USER_MFTR1V_Handler(void)
{
    if (Drv8889_Dir == DRV8889_DIR_CW) { Drv8889_StepPos++; }
    else                               { Drv8889_StepPos--; }
}

uint16 Drv8889_ReadReg(uint8 Addr)
{
    return Drv8889_Transfer(DRV8889_FRAME_READ(Addr), DRV8889_SPI_GAP_US);
}

uint16 Drv8889_WriteReg(uint8 Addr, uint8 Data)
{
    return Drv8889_Transfer(DRV8889_FRAME_WRITE(Addr, Data), DRV8889_SPI_GAP_US);
}

void Drv8889_WriteCtrl1(Drv_TrqDac_t Trq, Drv_SlewRate_t Slew)
{
    (void)Drv8889_WriteReg(DRV_CTRL1, (uint8)((uint8)Trq | (uint8)Slew));
}

void Drv8889_WriteCtrl6(uint8 StallTh)
{
    (void)Drv8889_WriteReg(DRV_CTRL6, StallTh);
}

/* CTRL4 CLR_FLT 쓰기 후 CTRL7 읽어 상태 갱신 */
void Drv8889_FaultClear(void)
{
    (void)Drv8889_Transfer(DRV8889_FRAME_WRITE(DRV_CTRL4, (uint8)(DRV8889_CTRL4 | CLR_FLT_CLEAR)), DRV8889_SPI_GAP_US);
    (void)Drv8889_Transfer(DRV8889_FRAME_READ(DRV_CTRL7), DRV8889_SPI_GAP_US);
}

uint16 Drv8889_GetStatus(void)
{
    return Drv8889_Status;
}

boolean Drv8889_IsStallBitSet(void)
{
    return ((Drv8889_Status & DRV_STS_STL) != 0U) ? TRUE : FALSE;
}
