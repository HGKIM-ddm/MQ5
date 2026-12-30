/***********************************************************************************************************************
 * File        : Freeze_Check.c
 * Layer       : App             <== HERE
 *               Service
 *               Driver
 *               Hal
 *               Common
 * Description : 결빙 (Freeze Hold) 판정
 ***********************************************************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Freeze_Check.h"
#include "Config.h"
#include "AAF.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
void Freeze_Hold_Mode_Recognition(void)
{
    if (AmbTempSta == 0x01U)
    {
        if (Freeze_Hold_Mode_Recognition_Chk == OFF)
        {
            G_Timer1ms.Freeze_Hold_ModeChk = 0U;
            G_Timer1msFlag.Freeze_Hold_ModeChkFlag = 1U;
            Freeze_Hold_Mode_Recognition_Chk = ON;
        }
        if (G_Timer1ms.Freeze_Hold_ModeChk >= 10000)
        {
            Freeze_Hold_Mode = Freeze_Hold_On;
            G_Timer1msFlag.Freeze_Hold_ModeChkFlag = 0U;
            G_Timer1ms.Freeze_Hold_ModeChk = 10000U;
        }
    }
    else
    {
        if (Freeze_Hold_Mode_Recognition_Chk == ON)
        {
            G_Timer1ms.Freeze_Hold_ModeChk = 0U;
            G_Timer1msFlag.Freeze_Hold_ModeChkFlag = 1U;
            Freeze_Hold_Mode_Recognition_Chk = OFF;
        }

        if (G_Timer1ms.Freeze_Hold_ModeChk >= 10000)
        {
            Freeze_Hold_Mode = Freeze_Hold_Off;
            G_Timer1msFlag.Freeze_Hold_ModeChkFlag = 0U;
            G_Timer1ms.Freeze_Hold_ModeChk = 10000U;
        }
    }
}

void Freeze_Hold_Start(void)
{
    Error_UnknownStatus(); // open stopper re
}
