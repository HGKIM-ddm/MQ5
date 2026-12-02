/***********************************************************************************************************************
 * File        : AAF.c
 * Layer       : App             <== HERE
 *               Service
 *               Driver
 *               Hal
 *               Common
 * Description : AAF 최상위 분기 (초기화 / 주기 실행 → HW / SW 로직)
 ***********************************************************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "AAF.h"
#include "Config.h"
#include "Volt_Service.h"
#include "Wdg.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
static void App_HwCheck(void);

void AAF_Init(void)
{
    G_Timer1msFlag.VoltCheckDelayFlag = 1U;
}

void AAF_App(void)
{
    // 2. Hardware Signal Monitoring (ADC)
    App_HwCheck();

    // 4. Watchdog Refresh
    Wdg_Refresh();
}

static void App_HwCheck(void)
{
    ADC_GetStatus();
}
