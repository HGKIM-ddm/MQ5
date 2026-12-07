/***********************************************************************************************************************
 * File        : Sleep.c
 * Layer       : App             <== HERE
 *               Service
 *               Driver
 *               Hal
 *               Common
 * Description : 슬립 진입 / 웨이크업
 ***********************************************************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Sleep.h"
#include "Config.h"
#include "AAF.h"
#include "Drv8889.h"
#include "Mem_Service.h"
#include "Motor_Service.h"
#include "Operating_Mode.h"
#include "device_LX61101.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
static uint8_t Sleep_Stall = OFF;

/***********************************************************************************************************************
 * Function Name: Sleep_StopMotorAndReset
 * Description  : 모터 구동 정지 및 제어 변수 리셋 (Case 0, 4 공통)
 * Called By    : Sleep_Reset, Sleep_CheckCompletion
 ***********************************************************************************************************************/
static void Sleep_StopMotorAndReset(void)
{
    Motor_Off();
    motor_start = OFF;
    G_Timer1msFlag.StallTimeFlag = 0U;
    G_Timer1ms.StallTime = 0U;
    softstart_complete = OFF;

}

static uint8_t Sleep_AbortOnFault(void)
{
    /* 초기화 최종 실패(Abnormal) : Sleep 최종 구동 없이 위치 미확정 저장 -> 다음 시동 재초기화
       시동 OFF 초기값 송신 중(IGN_Chk 2)이면 InitStatus 가 덮여 있으므로 보관값으로 판단 */
    uint8_t abnormal = ((AAFx_InitStatus == ABNORMAL_FINISHED_INITIALIZATION) ||
                        ((IGN_Chk == 2U) &&
                         (AAFx_InitStatus_Temporary == ABNORMAL_FINISHED_INITIALIZATION))) ? 1U : 0U;

    if ((AAFx_Motor_Fault   == 0U)       &&
        (abnormal           == 0U)       &&
        (AAFx_Circuit_Short == NO_ERROR) &&
        (AAFx_Circuit_Open  == NO_ERROR))
    {
        return 0U;
    }

    Sleep_StopMotorAndReset();

    aaf_step      = AAF_INITIALIZATION;
    aaf_init_step = WAIT_INITIALIZATION;

    AAF_Tx_Position      = UNKOWN_POSITION;
    AAFx_Position_Status = Unknown_Status;
    AAFx_InitStatus      = DURING_INITIALIZATION;

    motor_stall_flag = MOTOR_NORMAL;

    sleep_step = 8U;
    return 1U;
}

/***********************************************************************************************************************
 * Function Name: Sleep_Reset
 * Description  : Lin Sleep 모드 초기 진입 시 변수 초기화 수행 (Case 0)
 * Called By    : Sleep_Cycle1
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
static void Sleep_Reset(void)
{
    Sleep_StopMotorAndReset();

    G_Timer1msFlag.InitFailCheckFlag = 0U;
    G_Timer1ms.InitFailCheck = 0U;

    Sleep_Stall = OFF;

    sleep_step = 1U;
}

/***********************************************************************************************************************
 * Function Name: Sleep_Delay
 * Description  : 50ms 동안 대기 후 다음 단계로 이동 (Case 1)
 * Called By    : Sleep_Cycle1
 * Arguments    : void
 * Return Value : void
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
 * Description  : LIN Sleep 진입 전 마지막 수신 명령을 해석하여 Sleep 전 최종 구동 방향을 결정함
 *                - AAF_LINOut == 0 : 정상 종료 조건, 마지막 마스터 명령을 수행한 후 Sleep 진입
 *                - AAF_LINOut == 1 : 비정상 종료/LIN 단선 조건, OPEN 방향으로 이동 후 Sleep 진입 (case 2)
 * Called By    : Sleep_Cycle1
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
static void Sleep_ParsingCommand(void)
{
    if (AAF_LINOut == 0x00U)
    {
        if (IGN_Chk == 0U)
        {
            sleep_step = 8U;
        }
        else if ((lin_aaf_command == OPEN) ||
                 (lin_aaf_command == OPEN_1ST) ||
                 (lin_aaf_command == OPEN_2ND) ||
                 (lin_aaf_command == CLOSE))
        {
            Drv8889_Wakeup();

            if (fail_safety_flag == ON)
            {
                aaf_action = OPEN;
            }
            else
            {
                aaf_action = lin_aaf_command;
            }

            sleep_step = 3U;
        }
        else
        {
            sleep_step = 8U;
        }
    }
    else if (AAF_LINOut == 0x01U)
    {
        Drv8889_Wakeup();

        aaf_action = OPEN;
        sleep_step = 3U;
    }
    else
    {
        sleep_step = 8U;
    }
}


/***********************************************************************************************************************
 * Function Name: Sleep_StartMotor
 * Description  : 결정된 Action(OPEN/CLOSE)에 따라 모터 구동을 시작함 (Case 3)
 * Called By    : Sleep_Cycle2
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
static void Sleep_StartMotor(void)
{
    if (Sleep_AbortOnFault() == 1U) { return; }

    if ((aaf_action == OPEN) || (aaf_action == OPEN_1ST) || (aaf_action == OPEN_2ND))
    {
        Motor_Open2();
        Motor_On(); 
        motor_start = ON;
        motor_stall_flag = MOTOR_NORMAL;
        G_Timer1ms.StallTime = 0U;
        TRQ_COUNT = MOTOR_STALL_CHK_NORMAL_VALUE;
        G_Timer1ms.Spi = 0U;
        
        sleep_step = 4U;
    }
    else if (aaf_action == CLOSE)
    {
        Motor_Close2();
        Motor_On(); 
        motor_start = ON;
        motor_stall_flag = MOTOR_NORMAL;
        G_Timer1ms.StallTime = 0U;
        TRQ_COUNT = MOTOR_STALL_CHK_NORMAL_VALUE;
        G_Timer1ms.Spi = 0U;
        
        sleep_step = 4U;
    }
    else
    {
        sleep_step = 8U;
    }
}

/***********************************************************************************************************************
 * Function Name: Sleep_CheckCompletion
 * Description  : 모터 구동 중 목표 위치 도달 또는 스톨 발생 여부를 확인하고 정지함 (Case 4)
 * Called By    : Sleep_Cycle2
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
static void Sleep_CheckCompletion(void)
{
    unsigned int target_pos;

    // 기본 OPEN 목표 위치는 FULL OPEN 기준 위치
    target_pos = Operate_GetTargetPosition(aaf_action);

    if (Sleep_AbortOnFault() == 1U) { return; }

    if (((aaf_action == OPEN) ||
         (aaf_action == OPEN_1ST) ||
         (aaf_action == OPEN_2ND)) &&
        (step_position <= (target_pos + limit_step_position)))
    {
        Sleep_StopMotorAndReset();

        // 마스터에게 현재 위치 상태를 보고하기 위한 값 설정
        AAF_Tx_Position = aaf_action;
        AAFx_Position_Status = Open_Status;
        AAFx_InitStatus = NORMAL_FINISHED_INITIALIZATION;

        // LIN Response 위치값 선택/갱신
        Operate_SelectTxPostion();

        aaf_step = FINISHED_OPERATE;

        // 최종 Sleep 단계로 이동
        sleep_step = 8U;
    }

    else if ((aaf_action == CLOSE) &&
             (motor_stall_flag == MOTOR_STALL) &&
             (step_position >= (step_position_close - limit_step_position)) &&
             (AAFx_Type == EXTERNAL_TYPE))
    {
        Sleep_StopMotorAndReset();

        // close stopper에 도달했다고 판단했으므로 현재 위치를 close 기준 위치로 보정
        Motor_SetStepPosition(step_position_close);

        // stall 상태 초기화
        TRQ_COUNT = MOTOR_STALL_CHK_NORMAL_VALUE;
        motor_stall_flag = MOTOR_NORMAL;

        Sleep_Stall    = OFF;

        sleep_step = 5U;
    }

    // 조건 3: INTERNAL TYPE CLOSE 목표 위치 도달
    // Internal Type은 stopper stall을 기다리지 않고 close 위치 근처 도달로 완료 처리함.
    else if ((aaf_action == CLOSE) &&
             (step_position >= (step_position_close - limit_step_position)) &&
             (AAFx_Type == INTERNAL_TYPE))
    {
        Sleep_StopMotorAndReset();

        AAF_Tx_Position = CLOSE;
        AAFx_Position_Status = Close_Status;
        AAFx_InitStatus = NORMAL_FINISHED_INITIALIZATION;

        Operate_SelectTxPostion();

        aaf_step = FINISHED_OPERATE;

        // 최종 Sleep 단계로 이동
        sleep_step = 8U;
    }

    // 조건 4: 목표 위치 도달 전 스톨 발생
    else if (motor_stall_flag == MOTOR_STALL)
    {
        Sleep_StopMotorAndReset();

        motor_stall_flag = MOTOR_NORMAL;

        aaf_step = AAF_INITIALIZATION;
        aaf_init_step = WAIT_INITIALIZATION;

        AAF_Tx_Position = UNKOWN_POSITION;
        AAFx_Position_Status = Unknown_Status;
        AAFx_InitStatus = DURING_INITIALIZATION;

        Sleep_Stall    = ON;
        // 최종 Sleep 단계로 이동
        sleep_step = 5U;
    }
    else
    {
        if ((protection_function == ON) || ((Open_fault_check == 1U) || (Short_fault_check == 1U)) || ((AAFx_InitStatus == DURING_INITIALIZATION) && (adc_avr <= ADC_UNDER_VOLTAGE_7V)))
        {
            Error_UnknownStatus();
            sleep_step = 8U;
        }
    }
}

/***********************************************************************************************************************
 * Function Name: Sleep_StallDelay
 * Description  : External Type에서 CLOSE stopper 도달 후 OPEN 방향 복귀 전 800ms 대기
 *                기존 EV 코드에 별도 LinSleepStall 타이머가 없으므로 LinSleepMode 타이머를 재사용함.
 * Called By    : Sleep_Cycle2
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
static void Sleep_StallDelay(void)
{
    /* CLOSE stopper 도달 후 800ms 대기 타이머 시작 */
    G_Timer1msFlag.LinSleepModeFlag = 1U;

    /* 800ms 대기 완료 */
    if (G_Timer1ms.LinSleepMode >= 800U)
    {
        /* 대기 타이머 정지 및 초기화 */
        G_Timer1msFlag.LinSleepModeFlag = 0U;
        G_Timer1ms.LinSleepMode = 0U;

        if ((Sleep_Stall == ON) && (aaf_action == OPEN))
        {
            Sleep_Stall    = OFF;
            sleep_step = 8U;
        }
        else
        {
            sleep_step = 6U;
        }
    }
}

/***********************************************************************************************************************
 * Function Name: Sleep_StallOpen
 * Description  : CLOSE stopper 도달 후 OPEN 방향으로 약 5도 복귀하기 위해 모터 구동 시작
 *                - External Type에서 stopper 압착 상태를 풀기 위한 back-off 동작
 * Called By    : Sleep_Cycle2
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
static void Sleep_StallOpen(void)
{
    /* OPEN 방향 설정 */
    Motor_Open2();

    /* 모터 드라이버 ON */
    Motor_On();

    /* 모터 구동 시작 */
    motor_start = ON;

    /* 스톨 상태 및 타이머 초기화 */
    motor_stall_flag = MOTOR_NORMAL;
    G_Timer1ms.StallTime = 0U;
    TRQ_COUNT = MOTOR_STALL_CHK_NORMAL_VALUE;
    G_Timer1ms.Spi = 0U;

    /* OPEN 방향 복귀 완료 여부 확인 단계로 이동 */
    sleep_step = 7U;
}

/***********************************************************************************************************************
 * Function Name: Sleep_StallStop
 * Description  : CLOSE stopper 후 OPEN 방향으로 약 5도 복귀 완료 여부를 확인하고 정지
 *                - limit_step_position이 약 5도에 해당하는 step 값으로 사용됨
 *                - 복귀 완료 후 실제 기구는 stopper에서 살짝 빠지지만, 상태는 CLOSE로 보고함
 * Called By    : Sleep_Cycle2
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
static void Sleep_StallStop(void)
{
    unsigned int sleep_backoff_step;

    /* 이상 stall 후 OPEN 파킹 경로 */
    if (Sleep_Stall == ON)
    {
        /* OPEN stopper 감지 시 정지.
         * 위치 조건은 스텝 펄스는 계속 흐르는데 stall 이 오지 않는 경우의 하한이다. */
        if ((motor_stall_flag == MOTOR_STALL) ||
            (step_position <= (step_position_open + limit_step_position)))
        {
            Sleep_StopMotorAndReset();

            motor_stall_flag = MOTOR_NORMAL;

            Sleep_Stall    = OFF;
            sleep_step = 8U;
        }
        else
        {
            /* OPEN 방향 계속 구동 */
        }
    }
    /* 정상 close stopper 후 백오프 완료 판정 */
    else
    {
        sleep_backoff_step = step_position_close - (limit_step_position / SLEEP_BACKOFF_DIVIDER);

        if (step_position <= sleep_backoff_step)
        {
            Sleep_StopMotorAndReset();

            AAF_Tx_Position      = CLOSE;
            AAFx_Position_Status = Close_Status;
            AAFx_InitStatus      = NORMAL_FINISHED_INITIALIZATION;

            Operate_SelectTxPostion();

            aaf_step       = FINISHED_OPERATE;
            sleep_step = 8U;
        }
        else if (motor_stall_flag == MOTOR_STALL)
        {
            Sleep_StopMotorAndReset();

            aaf_step      = AAF_INITIALIZATION;
            aaf_init_step = WAIT_INITIALIZATION;

            AAF_Tx_Position      = UNKOWN_POSITION;
            AAFx_Position_Status = Unknown_Status;
            AAFx_InitStatus      = DURING_INITIALIZATION;

            motor_stall_flag = MOTOR_NORMAL;

            sleep_step = 8U;
        }
        else
        {
            /* 아직 백오프 완료 전 */
        }
    }
}

/***********************************************************************************************************************
 * Function Name: Sleep_Final
 * Description  : 최종 Sleep 진입 전 상태를 정리하고 MCU Sleep을 호출함 (Case 5)
 * Called By    : Sleep_Cycle2
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
static void Sleep_Final(void)
{
    if (G_Timer1ms.LinBusInactive >= LIN_BUS_CHK_TIME_4_SEC)
    {
        if ((AAF_Tx_Position == UNKOWN_POSITION) ||
            (AAFx_Position_Status == Unknown_Status) ||
            (AAFx_InitStatus == DURING_INITIALIZATION))
        {
            aaf_init_step = WAIT_INITIALIZATION;
            AAF_Tx_Position = UNKOWN_POSITION;
            AAFx_Position_Status = Unknown_Status;
            AAFx_InitStatus = DURING_INITIALIZATION;
        }

        if ((AAF_LINOut == 0x00U) &&
            ((IGN_Chk == 1U) || (IGN_Chk == 2U)) &&
            (motor_start == OFF) &&
            (AAF_Tx_Position != UNKOWN_POSITION) &&
            (AAFx_Position_Status != Unknown_Status) &&
            (AAFx_Position_Status != FlapMoving_Status) &&
            (AAFx_InitStatus == NORMAL_FINISHED_INITIALIZATION))
        {
            Mem_PositionWrite();
            IGN_Chk = 2U;
        }

        Sleep();
    }
    else
    {
        /* MCU 전원 차단 전 LIN 재개 : 리셋 없이 복귀하므로 위치 미확정이면 초기화 재시작 */
        lin_bus_inactive_flag = OFF;
        sleep_step = 0U;

        G_Timer1msFlag.LinSleepModeFlag = 0U;
        G_Timer1ms.LinSleepMode = 0U;

        G_Timer1msFlag.SleepGuardFlag = 0U;
        G_Timer1ms.SleepGuard = 0U;

        aaf_action = FLAP_STOP;
        aaf_action_complete_chk = FLAP_STOP;

        if (AAFx_InitStatus != NORMAL_FINISHED_INITIALIZATION)
        {
            aaf_step      = AAF_INITIALIZATION;
            aaf_init_step = START_INITIALIZATION;
        }
        else if (aaf_step != AAF_INITIALIZATION)
        {
            aaf_step = AAF_WAITING;
        }
        else
        {
            /* invalid */
        }
    }
}

/***********************************************************************************************************************
 * Function Name: Sleep_ExternalOff
 * Description  : 슬립 진입 전 외부 하드웨어(모터 드라이버)를 끔
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
static void Sleep_ExternalOff(void)
{
    Drv8889_Sleep();        // 모터 드라이버 슬립 전환
}

static void Sleep_ForceOff(void)
{
    if (G_Timer1ms.SleepGuard >= (SLEEP_GUARD_TIME + 2000U))
    {
        /* 슬립 시퀀스 30초 + 2초 초과 : 워치독 갱신 중단 → WDT 리셋 */

        while (1)
        {
            /* WDT 갱신 안 함 */
        }
    }
}

/***********************************************************************************************************************
 * Function Name: Sleep_Cycle1
 * Description  : LIN Sleep 전반부(준비) 단계 처리 (초기화 -> 대기 -> 명령 해석)
 * Called By    : Sleep_Mode (Step 0 ~ 2)
 * Arguments    : void
 * Return Value : void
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
 * Description  : LIN Sleep 후반부(동작) 단계 처리 (구동 시작 -> 완료 확인 -> Sleep)
 * Called By    : Sleep_Mode (Step 3 ~ 8)
 * Arguments    : void
 * Return Value : void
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
 * Description  : LIN Sleep 모드 진입 및 Wakeup 동작 시퀀스 전체 제어
 * Called By    : Main Loop
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
void Sleep_Mode(void)
{
    /* 방어 : Sleep 시퀀스 최대 시간 초과 */
    G_Timer1msFlag.SleepGuardFlag = 1U;

    if (G_Timer1ms.SleepGuard >= SLEEP_GUARD_TIME)
    {
        Sleep_ForceOff();
        return;
    }

    if (sleep_step <= 2U)
    {
        Sleep_Cycle1();
    }
    else
    {
        Sleep_Cycle2();
    }
}

/* =========================================================================================
 * MCU Sleep Mode Management Functions
 * ========================================================================================= */

/***********************************************************************************************************************
 * Function Name: Sleep
 * Description  : 종료 절차 수행 (종료 상태 저장, 외부 하드웨어 차단) 후 슬립 진입
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
void Sleep(void)
{
    if (power_chk == Normal_Shutdown)
    {
        return;
    }

    // 1. 종료 상태 플래그 설정
    power_chk = Normal_Shutdown;
    First_Powerchk = 1U;

    // 2. 필요 시 플래시 메모리에 데이터 저장
    if ((step_check_flag == 2U) || (step_check_flag == 1U))
    {
        Mem_Write();
    }

    // 3. 외부 하드웨어 전원 차단
    Sleep_ExternalOff();

    // 4. 슬립 진입 (MCU 전원 차단, LIN / HVIN 웨이크업 시 리셋)
    ENTER_SLEEP_MODE();
}



/***********************************************************************************************************************
 * Function Name: Sleep_Wakeup
 * Description  : LIN Sleep 상태에서 LIN 프레임이 다시 수신되었을 때 Sleep 상태를 해제함
 *                - LIN Bus Inactive flag 해제
 *                - Sleep 상태머신 초기화
 *                - Sleep 관련 타이머 초기화
 *                - Sleep 중 모터가 구동 중이었다면 모터 정지
 * Called By    : Safety_Check (LIN 수신 재개 시)
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
void Sleep_Wakeup(void)
{
    if (lin_bus_inactive_flag == ON)
    {
        /* LIN 프레임이 다시 들어왔으므로 Sleep 상태 해제 */
        lin_bus_inactive_flag = OFF;

        /* LIN Sleep 상태머신 초기화 */
        sleep_step = 0U;

        power_chk = Shutdown_Check;
        
        /* LIN Sleep 대기 타이머 초기화 */
        G_Timer1msFlag.LinSleepModeFlag = 0U;
        G_Timer1ms.LinSleepMode = 0U;

        G_Timer1msFlag.SleepGuardFlag = 0U;
        G_Timer1ms.SleepGuard = 0U;

        /* Sleep 중 모터 구동 중일 수 있으므로 안전하게 정지 */
        Motor_Off();
        motor_start = OFF;

        /* Stall 관련 타이머 초기화 */
        G_Timer1msFlag.StallTimeFlag = 0U;
        G_Timer1ms.StallTime = 0U;

        /* Init fail check 타이머 초기화 */
        G_Timer1msFlag.InitFailCheckFlag = 0U;
        G_Timer1ms.InitFailCheck = 0U;

        /* Soft start 및 모터 속도 초기화 */
        softstart_complete = OFF;

        /* 수정된 부분: 초기화가 완전히 끝나지 않았다면 무조건 초기화 루프로 진입 */
        if (AAFx_InitStatus != NORMAL_FINISHED_INITIALIZATION)
        {
            aaf_step = AAF_INITIALIZATION;
            aaf_init_step = START_INITIALIZATION; // 0U
        }
        /* Sleep sequence 중 이동 중이었다면 일반 동작 대기로 복귀 */
        else if (AAFx_Position_Status == FlapMoving_Status)
        {
            aaf_step = AAF_OPERATE;
        }
        else
        {
            if (aaf_step != AAF_INITIALIZATION) 
            {
                aaf_step = AAF_WAITING; 
            }
        }
    }
}
