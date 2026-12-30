/***********************************************************************************************************************
 * File        : Ign_Check.c
 * Layer       : App             <== HERE
 *               Service
 *               Driver
 *               Hal
 *               Common
 * Description : IGN / LDCRdy 상태 감시
 ***********************************************************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Ign_Check.h"
#include "Config.h"
#include "AAF.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/

/***********************************************************************************************************************
 * Function Name: Error_CheckAfterIGN
 * Description  : IGN/HEV 신호를 모니터링하고 에러 체크 루틴을 수행함
 ***********************************************************************************************************************/
void Error_CheckAfterIGN(void)
{
    if ((EngRunSta == 0x00u) && (HevRdy == 0x00u) && (IGN_Chk_On == 0U))
    {
        G_Timer1msFlag.IgnCheckFlag = 0U;
        G_Timer1ms.IgnCheck = 0U;
    }
    if ((((EngRunSta == 0x01u) || (HevRdy == 0x01u)) && (G_Timer1ms.IgnCheck <= 500U)) || (IGN_Chk_On == 1U))
    {
        if (G_Timer1ms.IgnCheck < 500U)
        {
            G_Timer1msFlag.IgnCheckFlag = 1U;
        }
        else
        {
            G_Timer1msFlag.IgnCheckFlag = 0U;
            G_Timer1ms.IgnCheck = 500U;
            IGN_Chk_On = 1U;
            Error_Check();
        }
    }
}
