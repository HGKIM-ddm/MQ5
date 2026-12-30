/***********************************************************************************************************************
 * File        : Limp_Home.c
 * Layer       : App             <== HERE
 *               Service
 *               Driver
 *               Hal
 *               Common
 * Description : Limp Home 동작
 ***********************************************************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Limp_Home.h"
#include "Config.h"
#include "AAF.h"
#include "Motor_Service.h"
#include "Re_Init.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/

void Limp_Home(void)
{
	if ((fail_safety_flag == OFF) && (LIMP_function == OFF))
	{
		switch (LIMP_HOME_step)
		{
		case 0:
			if (((AliveError_Count >= ALIVE_ERROR_ENTRY_THRESHOLD) || (CheckSumError_Count >= CHKSUM_ERROR_ENTRY_THRESHOLD)) && (aaf_step == AAF_WAITING))
			{
				Motor_Open();
				Motor_On();
				G_Timer1msFlag.StallCheckFlag = ON;
				motor_stall_flag = MOTOR_NORMAL;
				G_Timer1ms.StallTime = 0U;
				LIMP_HOME_step = 1U;
				G_Timer1ms.InitCheck = 0U;
				G_Timer1msFlag.InitCheckFlag = 1U;
			}
			break;
		case 1:
			if ((step_position <= (step_position_open + limit_step_position)) || (motor_stall_flag == MOTOR_STALL) || (G_Timer1ms.InitCheck >= STEP_POSITION_MAXIMUM_Time)) //
			{
				G_Timer1msFlag.InitCheckFlag = 0U;
				G_Timer1ms.InitCheck = 0U;
				Error_UnknownStatus();
				LIMP_HOME_step = 2U;
			}
			break;
		case 2:
			LIMP_function = ON;
			break;

		default:
			break;
		}
	}
}

void Limp_Home_Recovery(void)
{
	if ((fail_safety_flag == OFF) && (AliveError_Count < ALIVE_ERROR_ENTRY_THRESHOLD) && (CheckSumError_Count < CHKSUM_ERROR_ENTRY_THRESHOLD) && (AAF_LIN_ChkSum_CHK == PASS) && (LIMP_HOME_step == 2U))
	{
		AliveError_Count = 0U;
		CheckSumError_Count = 0U;
		LIMP_HOME_step = 0U;
		LIMP_function = OFF;
		Re_Init();
	}
}
