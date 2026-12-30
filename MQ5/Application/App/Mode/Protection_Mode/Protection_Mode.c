/***********************************************************************************************************************
 * File        : Protection_Mode.c
 * Layer       : App             <== HERE
 *               Service
 *               Driver
 *               Hal
 *               Common
 * Description : 보호 모드 진입 / 해제
 ***********************************************************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Protection_Mode.h"
#include "Config.h"
#include "Motor_Service.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
/*----------------------------------------------------------------------------*/
/* Static Functions Prototype                                                 */
/*----------------------------------------------------------------------------*/
static void Protection_Reset(void);
static void Protection_Delay(void);
static void Protection_StartMotor(void);
static void Protection_StallCheck(void);
static void Protection_UpdateFinal(void);
static void Protection_Cycle1(void);
static void Protection_Cycle2(void);

/***********************************************************************************************************************
 * Function Name: Protection_Reset
 * Description  : Protection Mode 진입 시 초기화 수행 (Case 0)
 * Called By    : Protection_Cycle1
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
static void Protection_Reset(void)
{
    Motor_Off();
    protection_Mode_step = 1U;
    G_Timer1msFlag.ProtectionModeFlag = 1U;
    aaf_action = FLAP_STOP;
}

/***********************************************************************************************************************
 * Function Name: Protection_Delay
 * Description  : 100ms 대기 후 다음 단계로 이동 (Case 1)
 * Called By    : Protection_Cycle1
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
static void Protection_Delay(void)
{
    if (G_Timer1ms.ProtectionMode >= 100U)
    {
        G_Timer1msFlag.ProtectionModeFlag = 0U;
        G_Timer1ms.ProtectionMode = 0U;
        protection_Mode_step = 2U;
    }
}

/***********************************************************************************************************************
 * Function Name: Protection_StartMotor
 * Description  : 조건 확인 후 모터 Open 구동 시작 (Case 2)
 * Called By    : Protection_Cycle2
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
static void Protection_StartMotor(void)
{
    if ((AAF_Tx_Position != OPEN))
	{
        Motor_Open();
       	Motor_On();
        G_Timer1msFlag.StallCheckFlag = ON;
        motor_stall_flag = MOTOR_NORMAL;
        G_Timer1ms.StallTime = 0U;
        protection_Mode_step = 3U;
        G_Timer1msFlag.InitCheckFlag = 1U;
    }
    else
    {
        G_Timer1msFlag.InitCheckFlag = 0U;
        protection_Mode_step = 4U;
    }
}

/***********************************************************************************************************************
 * Function Name: Protection_StallCheck
 * Description  : 목표 위치 도달 또는 스톨 발생 시 정지 (Case 3)
 * Called By    : Protection_Cycle2
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
static void Protection_StallCheck(void)
{
    if ((step_position <= (step_position_open + limit_step_position)) || (motor_stall_flag == MOTOR_STALL))
    {
        Motor_Off();
        G_Timer1msFlag.InitCheckFlag = 0U;
        G_Timer1ms.InitCheck = 0U;
        AAF_Tx_Position = UNKOWN_POSITION;
        AAFx_InitStatus = DURING_INITIALIZATION;
        AAFx_Position_Status = Unknown_Status;
        protection_Mode_step = 4U;
    }
}

/***********************************************************************************************************************
 * Function Name: Protection_UpdateFinal
 * Description  : Protection Mode 최종 상태 업데이트 (Case 4)
 * Called By    : Protection_Cycle2
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
static void Protection_UpdateFinal(void)
{
    AAF_Tx_Position = UNKOWN_POSITION;
    AAFx_InitStatus = DURING_INITIALIZATION;
    AAFx_Position_Status = Unknown_Status;
}

static void Protection_Cycle1(void)
{
    switch (protection_Mode_step)
    {
    case 0:
        Protection_Reset();
        break;
    case 1:
        Protection_Delay();
        break;
    default:
        break;
    }
}

static void Protection_Cycle2(void)
{
    switch (protection_Mode_step)
    {
    case 2:
        Protection_StartMotor();
        break;
    case 3:
        Protection_StallCheck();
        break;
    case 4:
        Protection_UpdateFinal();
        break;
    default:
        break;
    }
}

/***********************************************************************************************************************
 * Function Name: Protection_Mode
 * Description  : Protection Mode 동작 시퀀스 제어
 * Metric Info  : FUCYC = 3 (Pass), FUNDC = 2 (Pass)
 * Called By    : Main Loop
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
void Protection_Mode(void)
{
    if (stall_test_mode == 0U)
    {
        // Step 0 ~ 1: 준비 및 대기
        if (protection_Mode_step <= 1U)
        {
            Protection_Cycle1();
        }
        // Step 2 ~ 4: 동작 및 완료
        else
        {
            Protection_Cycle2();
        }
    }
}
