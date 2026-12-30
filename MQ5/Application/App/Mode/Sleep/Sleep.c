/***********************************************************************************************************************
 * File        : Sleep.c
 * Layer       : App             <== HERE
 *               Service
 *               Driver
 *               Hal
 *               Common
 * Description : 슬립 진입 (최종 구동 → 위치 저장 → MCU 전원 차단)
 ***********************************************************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Sleep.h"
#include "Config.h"
#include "AAF.h"
#include "Drv8889.h"
#include "Fault_Check.h"
#include "Mem_Service.h"
#include "Motor_Service.h"
#include "Re_Init.h"
#include "device_LX61101.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
/*----------------------------------------------------------------------------*/
/* Static Functions Prototype                                                 */
/*----------------------------------------------------------------------------*/
static void Sleep_StopMotorAndReset(void);
static uint8_t Sleep_IsMotorFault(void);
static uint8_t Sleep_IsErrorMode(void);
static void Sleep_MotorOn(unsigned int direction);
static void Sleep_SetPosition(unsigned int position, unsigned int status);
static uint8_t Sleep_IsRangeValid(void);
static void Sleep_RequestReInit(void);
static void Sleep_Reset(void);
static void Sleep_Delay(void);
static void Sleep_ParsingCommand(void);
static void Sleep_StartMotor(void);
static void Sleep_CheckCompletion(void);
static void Sleep_StallDelay(void);
static void Sleep_StallOpen(void);
static void Sleep_StallStop(void);
static void Sleep_Final(void);
static void Sleep_Cycle1(void);
static void Sleep_Cycle2(void);

static unsigned int Last_aaf_action = OPEN;     /* 슬립 전 최종 구동 방향 */
static uint8_t Sleep_Close_Stall = OFF;         /* 외장형 CLOSE stopper 도달 */
static uint8_t Sleep_Error_Mode = OFF;          /* 슬립 중 전압이 복귀해도 유지 */

/***********************************************************************************************************************
 * Function Name: Sleep_StopMotorAndReset
 * Description  : 모터 구동 정지 및 제어 변수 리셋
 * Called By    : Sleep_Reset, Sleep_CheckCompletion, Sleep_StallStop
 ***********************************************************************************************************************/
static void Sleep_StopMotorAndReset(void)
{
    Motor_Off();
    fail_safety_flag = OFF;
    fail_safety_step = 0U;
}

/***********************************************************************************************************************
 * Function Name: Sleep_IsMotorFault
 * Description  : 모터 고장 / 초기화 최종 실패(Abnormal) 면 1 반환 (드라이버가 꺼져 있어 구동 불가)
 *                시동 OFF 초기값 송신 중이면 보관해 둔 InitStatus 로 판단
 * Called By    : Sleep_Reset
 ***********************************************************************************************************************/
static uint8_t Sleep_IsMotorFault(void)
{
    unsigned int init_status = (IGN_Chk == 2U) ? AAFx_InitStatus_Temporary : AAFx_InitStatus;

    return ((Open_fault_check == ON) || (Short_fault_check == ON) || (Error_IsFaultConfirmed() == 1U) ||
            (init_status == ABNORMAL_FINISHED_INITIALIZATION)) ? 1U : 0U;
}

/***********************************************************************************************************************
 * Function Name: Sleep_IsErrorMode
 * Description  : 슬립 진입 후 보호 모드 / Fail Safety / Limp Home 이 한 번이라도 걸렸으면 1 반환
 * Called By    : Sleep_Reset, Sleep_StallStop
 ***********************************************************************************************************************/
static uint8_t Sleep_IsErrorMode(void)
{
    if ((protection_function == ON) || (Fail_Safety_Reset_Flag == ON) || (LIMP_function == ON))
    {
        Sleep_Error_Mode = ON;
    }

    return Sleep_Error_Mode;
}

/***********************************************************************************************************************
 * Function Name: Sleep_MotorOn
 * Description  : 지정 방향으로 구동 시작
 * Called By    : Sleep_StartMotor, Sleep_StallOpen
 ***********************************************************************************************************************/
static void Sleep_MotorOn(unsigned int direction)
{
    if (direction == OPEN)
    {
        Motor_Open();
    }
    else
    {
        Motor_Close();
    }

    Motor_On();
    motor_stall_flag = MOTOR_NORMAL;
    G_Timer1ms.StallTime = 0U;
    G_Timer1ms.Spi = 0U;
}

/***********************************************************************************************************************
 * Function Name: Sleep_SetPosition
 * Description  : 최종 위치 확정 (시동 OFF 면 LIN 은 초기값을 유지하고 저장용 위치만 갱신)
 * Called By    : Sleep_StallStop
 ***********************************************************************************************************************/
static void Sleep_SetPosition(unsigned int position, unsigned int status)
{
    if ((EngRunSta == 0x00U) && (HevRdy == 0x00U) && (AAF_LINOut == 0x00U))
    {
        AAF_Tx_Position_Temporary = position;
        AAFx_Position_Status_Temporary = status;
        AAFx_InitStatus_Temporary = NORMAL_FINISHED_INITIALIZATION;
        IGN_Chk = 2U;
    }
    else
    {
        AAF_Tx_Position = position;
        AAFx_Position_Status = status;
        AAFx_InitStatus = NORMAL_FINISHED_INITIALIZATION;
    }
}

/***********************************************************************************************************************
 * Function Name: Sleep_IsRangeValid
 * Description  : Open ~ Close 범위가 정상이면 1 반환
 * Called By    : Sleep_CheckCompletion, Sleep_StallStop
 ***********************************************************************************************************************/
static uint8_t Sleep_IsRangeValid(void)
{
    return ((step_position_close > step_position_open) &&
            ((step_position_close - step_position_open) > STEP_POSITION_MINIMUM_RANGE)) ? 1U : 0U;
}

/***********************************************************************************************************************
 * Function Name: Sleep_RequestReInit
 * Description  : 위치 미확정이면 LIN 복귀 시 재초기화 요청
 * Called By    : Sleep_CheckCompletion, Sleep_StallStop
 ***********************************************************************************************************************/
static void Sleep_RequestReInit(void)
{
    if ((evrdy_on_flag == OFF) || (Fail_Safety_Reset_Flag == ON))
    {
        Sleep_Stall = ON;
        Fail_Safety_Reset_Flag = OFF;
    }
}

/***********************************************************************************************************************
 * Function Name: Sleep_Reset
 * Description  : 슬립 진입 시 변수 초기화, 고장 / 에러 상태에 따라 분기 (Case 0)
 * Called By    : Sleep_Cycle1
 ***********************************************************************************************************************/
static void Sleep_Reset(void)
{
    Sleep_StopMotorAndReset();

    G_Timer1msFlag.InitFailCheckFlag = 0U;
    G_Timer1ms.InitFailCheck = 0U;
    LIN_Recover = 0U;
    Sleep_Close_Stall = OFF;
    Sleep_Error_Mode = OFF;

    if (Sleep_IsMotorFault() == 1U)
    {
        sleep_step = 8U;        /* 구동 없이 슬립 */
    }
    else if (Sleep_IsErrorMode() == 1U)
    {
        sleep_step = 6U;        /* OPEN 후 슬립 */
    }
    else
    {
        sleep_step = 1U;
    }
}

/***********************************************************************************************************************
 * Function Name: Sleep_Delay
 * Description  : 50ms 대기 (Case 1)
 * Called By    : Sleep_Cycle1
 ***********************************************************************************************************************/
static void Sleep_Delay(void)
{
    G_Timer1msFlag.LinSleepModeFlag = 1U;

    if (G_Timer1ms.LinSleepMode >= 50U)
    {
        G_Timer1msFlag.LinSleepModeFlag = 0U;
        G_Timer1ms.LinSleepMode = 0U;
        sleep_step = 2U;
    }
}

/***********************************************************************************************************************
 * Function Name: Sleep_ParsingCommand
 * Description  : 슬립 전 최종 구동 방향 결정 (Case 2)
 *                - AAF_LINOut == 0 : 정상 종료, 마지막 명령 수행
 *                - 그 외           : LIN 단선, OPEN
 * Called By    : Sleep_Cycle1
 ***********************************************************************************************************************/
static void Sleep_ParsingCommand(void)
{
    if (AAF_LINOut != 0x00U)
    {
        Last_aaf_action = OPEN;
    }
    else if (IGN_Chk == 0U)
    {
        sleep_step = 8U;        /* 시동 신호를 받은 적 없음 */
        return;
    }
    else if ((lin_aaf_command == OPEN) || (lin_aaf_command == CLOSE))
    {
        Last_aaf_action = lin_aaf_command;
    }
    else if (lin_aaf_command == UNKOWN_POSITION)
    {
        Last_aaf_action = (AAFx_Last_Command == CLOSE) ? CLOSE : OPEN;
    }
    else
    {
        sleep_step = 8U;        /* 진단 모드 */
        return;
    }

    Drv8889_Wakeup();
    aaf_action = Last_aaf_action;
    sleep_step = 3U;
}

/***********************************************************************************************************************
 * Function Name: Sleep_StartMotor
 * Description  : 최종 구동 시작 (Case 3)
 * Called By    : Sleep_Cycle2
 ***********************************************************************************************************************/
static void Sleep_StartMotor(void)
{
    Sleep_MotorOn(Last_aaf_action);
    sleep_step = 4U;
}

/***********************************************************************************************************************
 * Function Name: Sleep_CheckCompletion
 * Description  : 목표 도달 또는 스톨 확인 후 정지 (Case 4)
 * Called By    : Sleep_Cycle2
 ***********************************************************************************************************************/
static void Sleep_CheckCompletion(void)
{
    uint8_t range_valid = Sleep_IsRangeValid();
    uint8_t is_close_range = ((range_valid == 1U) &&
                              (step_position >= (step_position_close - limit_step_position_close))) ? 1U : 0U;

    // 조건 1: OPEN 위치 도착
    if ((Last_aaf_action == OPEN) && (range_valid == 1U) &&
        (step_position <= (step_position_open + limit_step_position)))
    {
        Sleep_StopMotorAndReset();
        motor_stall_flag = MOTOR_NORMAL;
        aaf_step = FINISHED_OPERATE;
        sleep_step = 7U;
    }
    // 조건 1-1: 범위 비정상이면 스톨까지 구동 후 위치 미확정
    else if ((range_valid == 0U) && (motor_stall_flag == MOTOR_STALL))
    {
        Sleep_StopMotorAndReset();
        Error_UnknownStatus();
        Sleep_RequestReInit();
        sleep_step = 8U;
    }
    // 조건 2: 외장형 CLOSE stopper 도착
    else if ((Last_aaf_action == CLOSE) && (AAFx_Type == EXTERNAL_TYPE) && (is_close_range == 1U) &&
             (motor_stall_flag == MOTOR_STALL))
    {
        Sleep_StopMotorAndReset();
        Motor_SetStepPosition(step_position_close);
        motor_stall_flag = MOTOR_NORMAL;
        Sleep_Close_Stall = ON;
        sleep_step = 5U;
    }
    // 조건 3: 내장형 CLOSE 위치 도착
    else if ((Last_aaf_action == CLOSE) && (AAFx_Type == INTERNAL_TYPE) && (is_close_range == 1U))
    {
        Sleep_StopMotorAndReset();
        motor_stall_flag = MOTOR_NORMAL;
        aaf_step = FINISHED_OPERATE;
        sleep_step = 7U;
    }
    // 조건 4: 도달 전 스톨 → 대기 후 OPEN
    else if (motor_stall_flag == MOTOR_STALL)
    {
        Sleep_StopMotorAndReset();
        Error_UnknownStatus();
        Sleep_Stall = ON;
        sleep_step = 5U;
    }
    // 구동 중 보호 / 고장 / 저전압
    else if ((protection_function == ON) || (Open_fault_check == 1U) || (Short_fault_check == 1U) ||
             (Error_IsFaultConfirmed() == 1U) ||
             ((AAFx_InitStatus == DURING_INITIALIZATION) && (adc_avr <= ADC_UNDER_VOLTAGE_7V)))
    {
        Error_UnknownStatus();
        sleep_step = 8U;
    }
    else
    {
        /* 구동 중 */
    }
}

/***********************************************************************************************************************
 * Function Name: Sleep_StallDelay
 * Description  : 스톨 후 OPEN 방향 구동 전 800ms 대기 (Case 5)
 * Called By    : Sleep_Cycle2
 ***********************************************************************************************************************/
static void Sleep_StallDelay(void)
{
    G_Timer1msFlag.LinSleepStallFlag = 1U;

    if (G_Timer1ms.LinSleepStall >= 800U)
    {
        G_Timer1msFlag.LinSleepStallFlag = 0U;
        G_Timer1ms.LinSleepStall = 0U;
        sleep_step = 6U;
    }
}

/***********************************************************************************************************************
 * Function Name: Sleep_StallOpen
 * Description  : OPEN 방향 구동 시작 (Case 6)
 * Called By    : Sleep_Cycle2
 ***********************************************************************************************************************/
static void Sleep_StallOpen(void)
{
    Sleep_MotorOn(OPEN);
    sleep_step = 7U;
}

/***********************************************************************************************************************
 * Function Name: Sleep_StallStop
 * Description  : 최종 위치에서 정지하고 저장할 위치 확정 (Case 7)
 * Called By    : Sleep_Cycle2
 ***********************************************************************************************************************/
static void Sleep_StallStop(void)
{
    uint8_t is_close_end;
    uint8_t range_valid = Sleep_IsRangeValid();

    /* 외장형 : stopper 에서 limit 만큼 복귀, 내장형 : CLOSE 위치 */
    if (AAFx_Type == EXTERNAL_TYPE)
    {
        is_close_end = ((Sleep_Close_Stall == ON) &&
                        (step_position <= (step_position_close - limit_step_position_close))) ? 1U : 0U;
    }
    else
    {
        is_close_end = (step_position >= (step_position_close - limit_step_position_close)) ? 1U : 0U;
    }

    // 에러 상태에서 OPEN stopper 도착
    if ((motor_stall_flag == MOTOR_STALL) && ((Sleep_Stall == ON) || (Sleep_IsErrorMode() == 1U) || (range_valid == 0U)))
    {
        Sleep_StopMotorAndReset();
        Error_UnknownStatus();
        Sleep_RequestReInit();
        sleep_step = 8U;
    }
    // OPEN 위치 도착
    else if ((Sleep_Stall == OFF) && (range_valid == 1U) &&
             (step_position <= (step_position_open + limit_step_position)))
    {
        Sleep_StopMotorAndReset();

        if ((Sleep_IsErrorMode() == 1U) || (evrdy_on_flag == OFF))
        {
            Error_UnknownStatus();      /* 다음 시동에서 재초기화 */
            Sleep_RequestReInit();
        }
        else
        {
            Sleep_SetPosition(OPEN, Open_Status);
        }
        G_Timer1ms.Spi = 0U;
        sleep_step = 8U;
    }
    // CLOSE 위치 도착
    else if ((Sleep_Stall == OFF) && (is_close_end == 1U))
    {
        Sleep_StopMotorAndReset();

        if (evrdy_on_flag == OFF)
        {
            Error_UnknownStatus();
            Sleep_RequestReInit();
        }
        else
        {
            Sleep_SetPosition(CLOSE, Close_Status);
        }
        G_Timer1ms.Spi = 0U;
        Sleep_Close_Stall = OFF;
        sleep_step = 8U;
    }
    // 도착 전에 저전압 / 고장으로 모터가 꺼짐
    else if (motor_start == OFF)
    {
        Error_UnknownStatus();
        Sleep_RequestReInit();
        sleep_step = 8U;
    }
    else
    {
        /* 구동 중 */
    }
}

/***********************************************************************************************************************
 * Function Name: Sleep_Final
 * Description  : LIN 무통신이 유지되면 슬립 진입 (Case 8)
 * Called By    : Sleep_Cycle2
 ***********************************************************************************************************************/
static void Sleep_Final(void)
{
    if (G_Timer1ms.LinBusInactive >= LIN_BUS_CHK_TIME_4_SEC)
    {
        Sleep();
    }
}

/***********************************************************************************************************************
 * Function Name: Sleep_Cycle1
 * Description  : 준비 단계 (초기화 -> 대기 -> 명령 해석)
 * Called By    : Sleep_Mode (Step 0 ~ 2)
 ***********************************************************************************************************************/
static void Sleep_Cycle1(void)
{
    switch (sleep_step)
    {
    case 0:
        Sleep_Reset();
        break;
    case 1:
        Sleep_Delay();
        break;
    case 2:
        Sleep_ParsingCommand();
        break;
    default:
        break;
    }
}

/***********************************************************************************************************************
 * Function Name: Sleep_Cycle2
 * Description  : 동작 단계 (최종 구동 -> 완료 확인 -> 슬립)
 * Called By    : Sleep_Mode (Step 3 ~ 8)
 ***********************************************************************************************************************/
static void Sleep_Cycle2(void)
{
    switch (sleep_step)
    {
    case 3:
        Sleep_StartMotor();
        break;
    case 4:
        Sleep_CheckCompletion();
        break;
    case 5:
        Sleep_StallDelay();
        break;
    case 6:
        Sleep_StallOpen();
        break;
    case 7:
        Sleep_StallStop();
        break;
    case 8:
        Sleep_Final();
        break;
    default:
        break;
    }
}

/***********************************************************************************************************************
 * Function Name: Sleep_Mode
 * Description  : LIN 무통신 시 슬립 진입 시퀀스 제어 (웨이크업은 Sleep_Wakeup)
 * Called By    : Mode_Check
 ***********************************************************************************************************************/
void Sleep_Mode(void)
{
    if (sleep_step <= 2U)
    {
        Sleep_Cycle1();
    }
    else
    {
        Sleep_Cycle2();
    }
}

/***********************************************************************************************************************
 * Function Name: Sleep
 * Description  : 위치 저장, 모터 드라이버 차단 후 MCU 전원 차단 (LIN 웨이크업 시 리셋되어 재부팅)
 * Called By    : Sleep_Final
 ***********************************************************************************************************************/
void Sleep(void)
{
    // 1. 종료 상태 플래그 설정
    power_chk = Normal_Shutdown;
    First_Powerchk = 1U;

    // 2. 위치 / 상태 저장
    if (step_check_flag == 2U)
    {
        Mem_Write();
    }

    // 3. 모터 드라이버 슬립
    Drv8889_Sleep();

    // 4. MCU 전원 차단
    ENTER_SLEEP_MODE();

    /* 전원이 꺼지지 않으면 WDT 리셋 */
    while (1)
    {
    }
}

/***********************************************************************************************************************
 * Function Name: Sleep_Wakeup
 * Description  : LIN 수신 시 슬립 진행 해제, 위치 미확정이면 재초기화
 * Called By    : Lin_HandleReceivedResponse
 ***********************************************************************************************************************/
void Sleep_Wakeup(void)
{
    if ((sleep_step > 2U) && (sleep_step < 8U))
    {
        return;     /* 슬립 구동 중에는 끝날 때까지 유지 */
    }

    if (lin_bus_inactive_flag == ON)
    {
        lin_bus_inactive_flag = OFF;
        sleep_step = 0U;
        G_Timer1msFlag.LinSleepModeFlag = 0U;
        G_Timer1ms.LinSleepMode = 0U;

        Motor_Off();
        G_Timer1msFlag.InitFailCheckFlag = 0U;
        G_Timer1ms.InitFailCheck = 0U;

        if (AAFx_Position_Status == FlapMoving_Status)
        {
            aaf_step = AAF_OPERATE;
        }
    }

    if (((LIN_Recover == 1U) || (Sleep_Stall == ON)) && ((EngRunSta == 0x01U) || (HevRdy == 0x01U)))
    {
        Re_Init();
        LIN_Recover = 0U;
        Sleep_Stall = OFF;
    }
}
