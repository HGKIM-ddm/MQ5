/***********************************************************************************************************************
 * File        : Timer_Service.c
 * Layer       : App
 *               Service         <== HERE
 *               Driver
 *               Hal
 *               Common
 * Description : 타이머 서비스 (G_Timer 1ms 카운트)
 ***********************************************************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Config.h"
#include "Tms.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
/* Tms 1ms 알림 (EV r_Config_TAUD0_3_interrupt) */
void Tms_1msNotification(void)
{
    //Nomal Timer
    TIMER_1MS(InitMove);
    TIMER_1MS(AdcCheck);
    TIMER_1MS(External10sCheck);
    TIMER_1MS(Spi);
    TIMER_1MS(InitCheck);
    TIMER_1MS(StallCheck);
    TIMER_1MS(ProtectionMode);
    TIMER_1MS(StallTime);
    TIMER_1MS(MotorDelay);
    TIMER_1MS(VoltCheckDelay);
    TIMER_1MS(DiagAutoMode);
    TIMER_1MS(VoltStatChangeDelay);
    TIMER_1MS(MotorAcceleration);
    TIMER_1MS(InitFailCheck);
    TIMER_1MS(LinSleepMode);
    TIMER_1MS(AntipinchCheck);
    TIMER_1MS(SpiErrorCheck);
    TIMER_1MS(AdcErrorCheck);
    TIMER_1MS(FdlErrorCheck);
    TIMER_1MS(ProtectionCheck);
    TIMER_1MS(MotorMovingCheck);
    TIMER_1MS(MotorStepCheck);
    TIMER_1MS(WatchdogCheck);
    TIMER_1MS(ErrorCheck);
    TIMER_1MS(MotorShortCheck);
    TIMER_1MS(MotorOpenCheck);
    TIMER_1MS(Adc1sCheck);
    TIMER_1MS(IgnCheck);
    TIMER_1MS(AdcRecoveryCheck);
    TIMER_1MS(HighSpeedExitCheck);
    TIMER_1MS(NrstCheck);
    TIMER_1MS(IGNOffCheck);
    TIMER_1MS(SleepGuard);
    //Extra Timer

    G_Timer1ms.LinBusInactive++;

    if(G_Timer1msFlag.Timer3minuteFlag == 1)
    {
        G_Timer1ms.Timer3minute++;
        if(G_Timer1ms.Timer3minute >= 1000) 
        {
            G_Timer1ms.Timer3minuteSec++;
            G_Timer1ms.Timer3minute = 0;
        }
    }
}
