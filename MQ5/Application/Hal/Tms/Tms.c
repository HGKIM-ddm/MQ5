/***********************************************************************************************************************
 * File        : Tms.c
 * Layer       : App
 *               Service
 *               Driver
 *               Hal             <== HERE
 *               Common
 * Description : 1ms 틱 카운트 (TMS01), 1us 틱 카운트 (TMS00)
 ***********************************************************************************************************************/
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Tms.h"
#include "device_LX61101.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
static volatile uint32 Tms_1ms = 0U;            /* 1ms 틱 */
static uint32 Tms_1Us        = 0U;              /* 누적 us */
static uint32 Tms_Last25ns   = 0U;              /* 지난번 갱신 때의 TMS00 카운트 */
static uint32 Tms_Remain25ns = 0U;              /* 1us 가 안 된 나머지 */

/* 1ms 주기 인터럽트 */
void USER_TMS01_Handler(void)
{
    Tms_1ms++;
    Tms_1msNotification();
}

uint32 Tms_GetTickMs(void)
{
    return Tms_1ms;
}

/* TMS00(25ns 감소 카운터) → 1us 누적 틱 */
uint32 Tms_GetTickUs(void)
{
    uint32 Primask = __get_PRIMASK();
    uint32 Now25ns;

    __disable_irq();                               /* 메인/인터럽트 동시 호출 보호 */

    Now25ns         = 0xFFFFFFFFU - TMS00->VALUEA; /* 감소 → 증가 값으로 변환 */
    Tms_Remain25ns  += Now25ns - Tms_Last25ns;     /* 지난번 이후 증가분 (오버플로우 처리) */
    Tms_Last25ns    = Now25ns;
    Tms_1Us         += Tms_Remain25ns / 40U;       /* 40 x 25ns = 1us */
    Tms_Remain25ns  = Tms_Remain25ns % 40U;

    __set_PRIMASK(Primask);

    return Tms_1Us;
}

/* 1us 갱신 */
void USER_TMS00_Handler(void)
{
    (void)Tms_GetTickUs();
}

