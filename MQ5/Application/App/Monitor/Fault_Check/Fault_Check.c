/***********************************************************************************************************************
 * File        : Fault_Check.c
 * Layer       : App             <== HERE
 *               Service
 *               Driver
 *               Hal
 *               Common
 * Description : 드라이버 / 회로 고장 감시 (쇼트 / 오픈 / 과전류 / DRV 상태)
 ***********************************************************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Fault_Check.h"
#include "Config.h"
#include "Motor_Service.h"
#include "Re_Init.h"
#include "Drv8889.h"

/*----------------------------------------------------------------------------*/
/* Static Functions Prototype                                                 */
/*----------------------------------------------------------------------------*/
static void Error_StopOnFault(void);

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/

/***********************************************************************************************************************
 * Function Name: Error_StopOnFault
 * Description  : 고장 감지 시 모터 정지, 위치 미확정 처리
 * Called By    : Error_CheckShort, Error_CheckOpen
 ***********************************************************************************************************************/
static void Error_StopOnFault(void)
{
    Motor_Off();
    AAFx_InitStatus = DURING_INITIALIZATION;
    AAF_Tx_Position = UNKOWN_POSITION;
    AAFx_Position_Status = Unknown_Status;
}

/***********************************************************************************************************************
 * Function Name: Error_IsFaultConfirmed
 * Description  : 회로 단락 / 모터 에러 확정이면 1 반환 (다음 시동까지 유지)
 * Called By    : Error_Check, Sleep_IsMotorFault, Sleep_CheckCompletion
 ***********************************************************************************************************************/
uint8_t Error_IsFaultConfirmed(void)
{
    return ((AAFx_Motor_Fault == 1U) || (AAFx_Circuit_Short == AAF_CIRCUIT_SHORT)) ? 1U : 0U;
}

/***********************************************************************************************************************
 * Function Name: Error_CheckShort
 * Description  : 모터 쇼트(과전류) 감지 시 재시도를 수행
 ***********************************************************************************************************************/
void Error_CheckShort(void)
{
    /* 첫 검출부터 10초 안에 10회가 안 되면 횟수 초기화 */
    if (motor_Short_chk_count == 0U)
    {
        G_Timer1msFlag.ShortWindowFlag = 0U;
        G_Timer1ms.ShortWindow = 0U;
    }
    else
    {
        G_Timer1msFlag.ShortWindowFlag = 1U;
        if ((G_Timer1ms.ShortWindow >= FAULT_WINDOW_TIME) && (motor_Short_chk_count < FAULT_CONFIRM_COUNT))
        {
            motor_Short_chk_count = 0U;
        }
    }

    if ((AAF_OverCurrent == OVER_CURRENT) && (Short_Detected == 0U))
    {
        G_Timer1ms.MotorShortCheck = 0U;
        G_Timer1msFlag.MotorShortCheckFlag = 1U;
        Short_Detected = 1U;
        Short_fault_check = 0U;
        motor_Short_chk_count++;
        Error_StopOnFault();
    }
    else if (Short_Detected == 1U)
    {
        if ((G_Timer1ms.MotorShortCheck >= FAULT_CLEAR_DELAY) && (Short_fault_check == 0U))
        {
            Motor_FaultClear();
            Short_fault_check = 1U;
        }
        AAF_OverCurrent = (unsigned int)(rx_16bit_spi[9] & 0x800U);
        if (G_Timer1ms.MotorShortCheck >= FAULT_RETRY_JUDGE_TIME)
        {
            if ((AAF_OverCurrent == NO_ERROR) && (Short_fault_check == 1U))
            {
                Re_Init();
                G_Timer1ms.MotorShortCheck = 0U;
                G_Timer1msFlag.MotorShortCheckFlag = 0U;
                Short_Detected = 0U;
            }
            else if ((AAF_OverCurrent == OVER_CURRENT) && (motor_Short_chk_count < FAULT_CONFIRM_COUNT))
            {
                Short_Detected = 0U;
            }
            else
            {
                // invalid
            }
        }
        if (motor_Short_chk_count >= FAULT_CONFIRM_COUNT)
        {
            Motor_Off();
            fail_safety_flag = OFF;
            fail_safety_step = 0U;
            AAFx_Circuit_Short = AAF_CIRCUIT_SHORT;
            Drv8889_Sleep();
            DTC_Status = 0x04U;
            G_Timer1msFlag.MotorShortCheckFlag = 0U;
            Short_Detected = 0U;
        }
    }
    else
    {
        // invalid
    }
}

/***********************************************************************************************************************
 * Function Name: Error_CheckOpen
 * Description  : 모터 단선(Open Load) 감지 시 재시도를 수행
 ***********************************************************************************************************************/
void Error_CheckOpen(void)
{
    /* 첫 검출부터 10초 안에 10회가 안 되면 횟수 초기화 */
    if (motor_Open_chk_count == 0U)
    {
        G_Timer1msFlag.OpenWindowFlag = 0U;
        G_Timer1ms.OpenWindow = 0U;
    }
    else
    {
        G_Timer1msFlag.OpenWindowFlag = 1U;
        if ((G_Timer1ms.OpenWindow >= FAULT_WINDOW_TIME) && (motor_Open_chk_count < FAULT_CONFIRM_COUNT))
        {
            motor_Open_chk_count = 0U;
        }
    }

    if ((AAF_OpenLoad == MOTOR_FAULT) && (Open_Detected == 0U))
    {
        G_Timer1ms.MotorOpenCheck = 0U;
        G_Timer1msFlag.MotorOpenCheckFlag = 1U;
        Open_Detected = 1U;
        Open_fault_check = 0U;
        motor_Open_chk_count++;
        Error_StopOnFault();
    }
    else if (Open_Detected == 1U)
    {
        if ((G_Timer1ms.MotorOpenCheck >= FAULT_CLEAR_DELAY) && (Open_fault_check == 0U))
        {
            Motor_FaultClear();
            Open_fault_check = 1U;
        }

        AAF_OpenLoad = (unsigned int)(rx_16bit_spi[9] & 0x100U);

        if (G_Timer1ms.MotorOpenCheck >= OPEN_RETRY_JUDGE_TIME)
        {
            if ((AAF_OpenLoad == NO_ERROR) && (Open_fault_check == 1U))
            {
                Re_Init();
                G_Timer1ms.MotorOpenCheck = 0U;
                G_Timer1msFlag.MotorOpenCheckFlag = 0U;
                Open_Detected = 0U;
            }
            else if ((AAF_OpenLoad == MOTOR_FAULT) && (motor_Open_chk_count < FAULT_CONFIRM_COUNT))
            {
                Open_Detected = 0U;
            }
            else
            {
                // invalid
            }
        }
        else
        {
            // invalid
        }

        if (motor_Open_chk_count >= FAULT_CONFIRM_COUNT)
        {
            Motor_Off();
            fail_safety_flag = OFF;
            fail_safety_step = 0U;
            AAFx_Motor_Fault = 1U;
            Drv8889_Sleep();
            DTC_Status = 0x10u;
            G_Timer1msFlag.MotorOpenCheckFlag = 0U;
        }
    }
    else
    {
        // invalid
    }
}
