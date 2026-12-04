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
#include "Mem_Service.h"
#include "Motor_Service.h"
#include "Re_Init.h"
#include "Drv8889.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
/***********************************************************************************************************************
 * Function Name: Error_CheckMotorFault
 * Description  : 모터 드라이버의 Fault 상태 및 초기화 실패 여부를 확인하여 보호 모드(Sleep) 진입
 ***********************************************************************************************************************/
void Error_CheckMotorFault(void)
{
    // 초기화가 비정상적으로 종료되었거나 모터 하드웨어 Fault가 감지된 경우
    if ((AAFx_InitStatus == ABNORMAL_FINISHED_INITIALIZATION) && (motor_fault_chk == 1))
    {
        Drv8889_Sleep();        // 모터 드라이버 보호를 위해 슬립 모드 진입
        AAFx_Motor_Fault = 1U;   // 모터 고장 상태 플래그 세팅
        DTC_Status |= 0x10u;     // 모터 관련 고장 코드(DTC) 기록
    }
}

/***********************************************************************************************************************
 * Function Name: Error_CheckShort
 * Description  : 모터 쇼트(과전류) 감지 시 재시도를 수행
 ***********************************************************************************************************************/
void Error_CheckShort(void)
{
    if (AAFx_Circuit_Short == AAF_CIRCUIT_SHORT) return;
 
    if ((AAF_OverCurrent == OVER_CURRENT) && (Short_Detected == 0U))
    {
        G_Timer1ms.MotorShortCheck = 0U;
        G_Timer1msFlag.MotorShortCheckFlag = 1U;
        Short_Detected = 1U;
        Short_fault_check = 0U;
        motor_Short_chk_count++;
        Motor_Off();
        motor_start = OFF;
        G_Timer1msFlag.StallTimeFlag = 0U;
        G_Timer1ms.StallTime = 0U;
        softstart_complete = OFF;
        AAFx_InitStatus = DURING_INITIALIZATION;          
        AAF_Tx_Position = UNKOWN_POSITION;
        AAFx_Position_Status = Unknown_Status;
    }
    else if (Short_Detected == 1U)
    {
        if ((G_Timer1ms.MotorShortCheck >= 200U) && (Short_fault_check == 0U))
        {
            Motor_FaultClear();
            Short_fault_check = 1U;
        }
        AAF_OverCurrent = (unsigned int)(rx_16bit_spi[9] & 0x800U);
        if (G_Timer1ms.MotorShortCheck >= 1000U)
        {
            if ((AAF_OverCurrent == NO_ERROR) && (Short_fault_check == 1U))
            {
                Re_Init();
                G_Timer1ms.MotorShortCheck = 0U;
                G_Timer1msFlag.MotorShortCheckFlag = 0U;
                Short_Detected = 0U;
            }
            else if ((AAF_OverCurrent == OVER_CURRENT) && (motor_Short_chk_count < 10U))
            {
                Short_Detected = 0U;
            }
            else
            {
                // invalid
            }
        }
        if (motor_Short_chk_count >= 10U)
        {
            Motor_Off();
            motor_start = OFF;
            AAFx_Circuit_Short = AAF_CIRCUIT_SHORT;
            Drv8889_Sleep();
            DTC_Status |= 0x04U;
            G_Timer1msFlag.MotorShortCheckFlag = 0U;
            Short_Detected = 0U;
            Mem_Write();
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
    if (AAFx_Motor_Fault == 1) return;
 
    if ((AAF_OpenLoad == MOTOR_FAULT) && (Open_Detected == 0U))
    {
        G_Timer1ms.MotorOpenCheck = 0U;
        G_Timer1msFlag.MotorOpenCheckFlag = 1U;
        Open_Detected = 1U;
        Open_fault_check = 0U;
        motor_Open_chk_count++;
        Motor_Off();
        motor_start = OFF;
        G_Timer1msFlag.StallTimeFlag = 0U;
        G_Timer1ms.StallTime = 0U;
        softstart_complete = OFF;
        AAFx_InitStatus = DURING_INITIALIZATION;         
        AAF_Tx_Position = UNKOWN_POSITION;
        AAFx_Position_Status = Unknown_Status;
    }
    else if (Open_Detected == 1U)
    {
        if ((G_Timer1ms.MotorOpenCheck >= 200U) && (Open_fault_check == 0U))
        {
            Motor_FaultClear();
            Open_fault_check = 1U;
        }
 
        AAF_OpenLoad = (unsigned int)(rx_16bit_spi[9] & 0x100U);
 
        if (G_Timer1ms.MotorOpenCheck >= 1000U)
        {
            if ((AAF_OpenLoad == NO_ERROR) && (Open_fault_check == 1U))
            {
                Re_Init();
                G_Timer1ms.MotorOpenCheck = 0U;
                G_Timer1msFlag.MotorOpenCheckFlag = 0U;
                Open_Detected = 0U;
            }
            else if ((AAF_OpenLoad == MOTOR_FAULT) && (motor_Open_chk_count < 10U))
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
 
        if (motor_Open_chk_count >= 10U)
        {
            Motor_Off();
            motor_start = OFF;
            AAFx_Motor_Fault = 1U;
            Drv8889_Sleep();
            DTC_Status |= 0x10u;
            G_Timer1msFlag.MotorOpenCheckFlag = 0U;
            Mem_Write();
        }
    }
    else
    {
        // invalid
    }
}
