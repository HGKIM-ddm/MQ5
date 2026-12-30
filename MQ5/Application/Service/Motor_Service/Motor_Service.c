/***********************************************************************************************************************
 * File        : Motor_Service.c
 * Layer       : App
 *               Service         <== HERE
 *               Driver
 *               Hal
 *               Common
 * Description : 열림 / 닫힘 → 모터 방향 (RH / LH)
 ***********************************************************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Motor_Service.h"
#include "Config.h"
#include "Drv8889.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
/*----------------------------------------------------------------------------*/
/* Static Functions Prototype                                                 */
/*----------------------------------------------------------------------------*/
static void Motor_Action(void);
static void Motor_ManageStartStatus(void);
static void Motor_SoftStart(void);
static void Motor_GenerateStepPulse(void);

/***********************************************************************************************************************
 * Function Name: Motor_Action
 * Description  : Main function for motor control (State, Acceleration, Step Generation).
 * Called By    : Main Loop : AAF_App()
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
static void Motor_Action(void)
{
    // 1. Manage start/stop flags
    Motor_ManageStartStatus();

    // 2. Handle wait time and acceleration
    if (G_Timer1ms.MotorDelay >= MOTOR_WAIT_TIME)
    {
        Motor_SoftStart();
    }
    else
    {
        motor_wait_chk = OFF;
    }

    // 3. Generate step pulses
    Motor_GenerateStepPulse();
}

/***********************************************************************************************************************
 * Function Name: Motor_ManageStartStatus
 * Description  : Manages flags and timers based on the motor start state (ON/OFF).
 * Called By    : Motor_Action
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
static void Motor_ManageStartStatus(void)
{
    if (motor_start == ON)
    {
        G_Timer1msFlag.MotorDelayFlag = 1U;
    }
    else if (motor_start == OFF)
    {
        G_Timer1msFlag.MotorDelayFlag = 0U;
        G_Timer1ms.MotorDelay = 0U;
    }
    else
    {
        // Invalid
    }
}

/***********************************************************************************************************************
 * Function Name: Motor_SoftStart
 * Description  : 대기 시간 후 구동 허용, 위치 상태를 이동 중으로 갱신
 * Called By    : Motor_Action
 ***********************************************************************************************************************/
static void Motor_SoftStart(void)
{
    if (AAF_Tx_Position == UNKOWN_POSITION)
    {
        AAFx_Position_Status = Unknown_Status;
    }
    else if (Diag_Mode == 0U)
    {
        AAFx_Position_Status = FlapMoving_Status;
    }
    else
    {
        /* 진단 모드 : 위치 상태 유지 */
    }

    motor_wait_chk = ON;
    G_Timer1msFlag.StallTimeFlag = ON;
    G_Timer1ms.MotorDelay = MOTOR_WAIT_TIME;
}

/* 이미 동작 중이거나 정지 상태면 Pwm 에서 무시 */
static void Motor_GenerateStepPulse(void)
{
    if ((motor_wait_chk == ON) && (voltage_status_change_complete == COMPLETE))
    {
        Drv8889_StepStart();
    }
    else
    {
        Drv8889_StepStop();
    }
}

/***********************************************************************************************************************
 * Function Name: App_MotorAction
 * Description  : Handles protection timer and executes motor movement (Action Logic).
 * Called By    : AAF_App
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
void App_MotorAction(void)
{
    // 1. Protection Timer Clamp (Max 550ms)
    if (G_Timer1ms.ProtectionCheck >= 550U)
    {
        G_Timer1msFlag.ProtectionCheckFlag = 0U;
        G_Timer1ms.ProtectionCheck = 550U;
    }

    // 2. Motor Execution (Start after 50ms)
    if (G_Timer1ms.ProtectionCheck >= 50U)
    {
        Motor_Action();
    }
}

void Motor_Open(void)
{
    if (AAF_location_type == RH_TYPE)
    {
        Drv8889_SetDirection(DRV8889_DIR_CCW); // CCW
        dir_state = OPEN;
    }
    else if (AAF_location_type == LH_TYPE)
    {
        Drv8889_SetDirection(DRV8889_DIR_CW); // CW
        dir_state = OPEN;
    }
    else
    {
        // invaild
    }
}


void Motor_Close(void)
{
    if (AAF_location_type == RH_TYPE)
    {
        Drv8889_SetDirection(DRV8889_DIR_CW); // MCU_DIR
        dir_state = CLOSE;
    }
    else if (AAF_location_type == LH_TYPE)
    {
        Drv8889_SetDirection(DRV8889_DIR_CCW); // MCU_DIR
        dir_state = CLOSE;
    }
    else
    {
        // invaild
    }
}


/* TAUJ1 스텝 카운트 (OPEN -1, CLOSE +1) ← 드라이버 카운트 (CW +1) */
void Motor_UpdateStepPosition(void)
{
    sint32 drv_pos = Drv8889_GetStepPosition();
    step_position = (unsigned long long)((AAF_location_type == LH_TYPE) ? -drv_pos : drv_pos);
}

void Motor_SetStepPosition(unsigned long long position)
{
    sint32 drv_pos = (sint32)position;
    Drv8889_SetStepPosition((AAF_location_type == LH_TYPE) ? -drv_pos : drv_pos);
    step_position = position;
}

/* 출력 ON, 구동 시작 */
void Motor_On(void)
{
    /* 회로 단락 / 모터 에러 확정 시 구동 금지 */
    if ((AAFx_Motor_Fault == 1U) || (AAFx_Circuit_Short == AAF_CIRCUIT_SHORT))
    {
        return;
    }

    Drv8889_Enable();
    motor_start = ON;
}

/* STEP 정지, 출력 OFF, 구동 정지, 스톨 시간 리셋 */
void Motor_Off(void)
{
    Drv8889_StepStop();
    Drv8889_Disable();
    motor_start = OFF;
    G_Timer1msFlag.StallTimeFlag = 0U;
    G_Timer1ms.StallTime = 0U;
}

/* Fault 클리어 후 CTRL7 상태 갱신 */
void Motor_FaultClear(void)
{
    Drv8889_FaultClear();
    rx_16bit_spi[9] = Drv8889_GetStatus();
}
