/***********************************************************************************************************************
 * File        : AntiPinch.c
 * Layer       : App             <== HERE
 *               Service
 *               Driver
 *               Hal
 *               Common
 * Description : 끼임 방지 동작
 ***********************************************************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "AntiPinch.h"
#include "Config.h"
#include "Motor_Service.h"

/*----------------------------------------------------------------------------*/
/* Static Functions Prototype                                                 */
/*----------------------------------------------------------------------------*/
static void Antipinch_StartMotor(unsigned int direction, unsigned int next_step);
static uint8_t Antipinch_CheckStall(void);
static void Antipinch_StopMotor(unsigned int next_step);
static void Antipinch_Delay(unsigned int next_step);
static void Antipinch_Complete(void);
static void Antipinch_Fail(void);
static void Antipinch_PrevOpen(void);
static void Antipinch_PrevClose(void);

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/

/***********************************************************************************************************************
 * Function Name: Antipinch_StartMotor
 * Description  : 지정 방향으로 구동 시작
 * Called By    : Antipinch_PrevOpen, Antipinch_PrevClose
 ***********************************************************************************************************************/
static void Antipinch_StartMotor(unsigned int direction, unsigned int next_step)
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
    G_Timer1msFlag.InitCheckFlag = 1U;

    aaf_action = direction;
    antipinch_step = next_step;
}

/***********************************************************************************************************************
 * Function Name: Antipinch_CheckStall
 * Description  : 스톨 또는 최대 구동 시간 초과면 1 반환
 * Called By    : Antipinch_PrevOpen, Antipinch_PrevClose
 ***********************************************************************************************************************/
static uint8_t Antipinch_CheckStall(void)
{
    return ((motor_stall_flag == MOTOR_STALL) || (G_Timer1ms.InitCheck >= STEP_POSITION_MAXIMUM_Time)) ? 1U : 0U;
}

/***********************************************************************************************************************
 * Function Name: Antipinch_StopMotor
 * Description  : 모터 정지, 구동 시간 리셋
 * Called By    : Antipinch_PrevOpen, Antipinch_PrevClose
 ***********************************************************************************************************************/
static void Antipinch_StopMotor(unsigned int next_step)
{
    Motor_Off();
    G_Timer1msFlag.InitCheckFlag = 0U;
    G_Timer1ms.InitCheck = 0U;

    aaf_action = FLAP_STOP;
    antipinch_step = next_step;
}

/***********************************************************************************************************************
 * Function Name: Antipinch_Delay
 * Description  : 3초 대기
 * Called By    : Antipinch_PrevOpen, Antipinch_PrevClose
 ***********************************************************************************************************************/
static void Antipinch_Delay(unsigned int next_step)
{
    G_Timer1msFlag.AntipinchCheckFlag = 1U;

    if (G_Timer1ms.AntipinchCheck >= 3000U)
    {
        G_Timer1msFlag.AntipinchCheckFlag = 0U;
        G_Timer1ms.AntipinchCheck = 0U;
        antipinch_step = next_step;
    }
}

/***********************************************************************************************************************
 * Function Name: Antipinch_Complete
 * Description  : 목표 위치 도달 : 정상 상태로 종료
 * Called By    : Antipinch_PrevOpen, Antipinch_PrevClose
 ***********************************************************************************************************************/
static void Antipinch_Complete(void)
{
    Motor_Off();

    if (Diag_Mode == 0U)
    {
        AAFx_Position_Status = (aaf_action == OPEN) ? Open_Status : Close_Status;
        AAFx_InitStatus = NORMAL_FINISHED_INITIALIZATION;
        AAF_Tx_Position = aaf_action;
    }
    else if ((lin_aaf_command == DIAG_MODE_AUTO) ||
             ((lin_aaf_command == DIAG_MODE_OPEN) && (aaf_action == OPEN)) ||
             ((lin_aaf_command == DIAG_MODE_CLOSE) && (aaf_action == CLOSE)))
    {
        aaf_action = lin_aaf_command;
        AAFx_InitStatus = NORMAL_FINISHED_INITIALIZATION;
        AAF_Tx_Position = aaf_action;
    }
    else
    {
        // invalid
    }

    fail_safety_flag = OFF;
    antipinch_action_on = OFF;
    antipinch_previous_action = ANTIWAIT;
    antipinch_step = 0U;
    aaf_step = FINISHED_OPERATE;
}

/***********************************************************************************************************************
 * Function Name: Antipinch_Fail
 * Description  : 재구동 실패 : 진단 모드는 Abnormal, 시동 OFF 는 버스 비활성 대기, 그 외 Fail Safety
 * Called By    : Antipinch_PrevOpen, Antipinch_PrevClose
 ***********************************************************************************************************************/
static void Antipinch_Fail(void)
{
    Motor_Off();
    G_Timer1msFlag.InitCheckFlag = 0U;
    G_Timer1ms.InitCheck = 0U;

    antipinch_previous_action = INITIALIZATION;
    antipinch_action_on = OFF;

    if ((EngRunSta == 0x00U) && (HevRdy == 0x00U))
    {
        Diag_Mode = 0U;
        antipinch_step = 0U;
        fail_safety_flag = OFF;
        fail_safety_step = 0U;
        LIN_Recover = 1U;
    }
    else if (Diag_Mode != 0U)
    {
        AAFx_InitStatus = ABNORMAL_FINISHED_INITIALIZATION;
        Diag_Mode = 0U;
        fail_safety_flag = OFF;
        fail_safety_step = 0U;
    }
    else
    {
        fail_safety_flag = ON;
        fail_safety_step = 2U;
    }
}

/***********************************************************************************************************************
 * Function Name: Antipinch_PrevOpen
 * Description  : OPEN 중 끼임 : CLOSE 끝까지 이동 → 3초 대기 → OPEN 재구동
 * Called By    : Antipinch_Move
 ***********************************************************************************************************************/
static void Antipinch_PrevOpen(void)
{
    switch (antipinch_step)
    {
    case 0:
        Antipinch_StartMotor(CLOSE, 1U);
        break;

    case 1:
        if (Antipinch_CheckStall() == 1U)
        {
            Antipinch_StopMotor(2U);

            if (step_position >= step_position_close)
            {
                Motor_SetStepPosition(step_position_close);
            }
        }
        break;

    case 2:
        Antipinch_Delay(3U);
        break;

    case 3:
        Antipinch_StartMotor(OPEN, 4U);
        break;

    case 4:
        if (step_position <= (step_position_open + limit_step_position))
        {
            Antipinch_Complete();
        }
        else if (Antipinch_CheckStall() == 1U)
        {
            Antipinch_Fail();
        }
        else
        {
            /* 이동 중 */
        }
        break;

    default:
        break;
    }
}

/***********************************************************************************************************************
 * Function Name: Antipinch_PrevClose
 * Description  : CLOSE 중 끼임 : OPEN 끝까지 이동 → 3초 대기 → CLOSE 재구동, 실패 시 OPEN 으로 이동 후 정지
 * Called By    : Antipinch_Move
 ***********************************************************************************************************************/
static void Antipinch_PrevClose(void)
{
    switch (antipinch_step)
    {
    case 0:
        Antipinch_StartMotor(OPEN, 1U);
        break;

    case 1:
        if (Antipinch_CheckStall() == 1U)
        {
            Antipinch_StopMotor(2U);

            if (step_position <= step_position_open)
            {
                Motor_SetStepPosition(step_position_open);
            }
        }
        break;

    case 2:
        Antipinch_Delay(3U);
        break;

    case 3:
        Antipinch_StartMotor(CLOSE, 4U);
        break;

    case 4:
        if (step_position >= (step_position_close - limit_step_position_close))
        {
            Antipinch_Complete();
        }
        else if (Antipinch_CheckStall() == 1U)
        {
            Antipinch_StopMotor(5U);
        }
        else
        {
            /* 이동 중 */
        }
        break;

    case 5:
        Antipinch_StartMotor(OPEN, 6U);
        break;

    case 6:
        if (Antipinch_CheckStall() == 1U)
        {
            Antipinch_Fail();
            aaf_action = FLAP_STOP;
            aaf_action_complete_chk = FLAP_STOP;
            G_Timer1ms.StallCheck = 0U;
            G_Timer1msFlag.StallCheckFlag = 0U;
        }
        break;

    default:
        break;
    }
}

/***********************************************************************************************************************
 * Function Name: Antipinch_Abort
 * Description  : 전압 보호 진입 시 끼임 방지 중단
 * Called By    : Error_StartVoltageProtection
 ***********************************************************************************************************************/
void Antipinch_Abort(void)
{
    antipinch_action_on = OFF;
    antipinch_step = 0U;
    antipinch_previous_action = ANTIWAIT;
    G_Timer1msFlag.AntipinchCheckFlag = 0U;
    G_Timer1ms.AntipinchCheck = 0U;
}

/***********************************************************************************************************************
 * Function Name: Antipinch_Move
 * Description  : 끼임 발생 시 직전 동작 방향에 맞는 복귀 동작 실행
 * Called By    : Safety_Check
 ***********************************************************************************************************************/
void Antipinch_Move(void)
{
    if (antipinch_action_on == ON)
    {
        AAFx_Position_Status = Unknown_Status;
        AAF_Tx_Position = UNKOWN_POSITION;
        AAFx_InitStatus = DURING_INITIALIZATION;

        if (antipinch_previous_action == OPEN)
        {
            Antipinch_PrevOpen();
        }
        else if (antipinch_previous_action == CLOSE)
        {
            Antipinch_PrevClose();
        }
        else
        {
            // invalid
        }
    }
}
