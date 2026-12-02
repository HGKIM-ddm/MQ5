/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "LX61101.h"
#include "system_LX61101.h"
#include "device_LX61101.h"
#include "interrupt_LX61101.h"
#include "Lin.h"
#include "Wdg.h"
#include "AAF.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
int main(void)
{
    SetupEssential();
    SetupPM();
    SetupGPIO();
    SetupWDT();	/* Watchdog Timer: 417.8ms, Reset after 835.6ms */
    SetupTMS00();	// Timer Interval: 107.4s
    SetupTMS01();	// Timer Interval: 1000.0us
    SetupCMC0();
    SetupCMC1();
    SetupCMC2();
    SetupSPI1();	// SPI Clock: 1Mbps
    SetupMFTRC();
    SetupMFTR0();
    SetupMFTR1();
    SetupADC0();
    SetupLIN();
    SetupInterrupt();

    /* User Code */
    EnableWDT();
    StartTMS00();
    StartTMS01();
    EnableSPI1();
    Lin_Init();         /* 차종별 LIN 필터 설정 (EnableLIN 전) */
    EnableLIN();
    Wdg_Refresh();
    AAF_Init();

    while(1)
    {
        AAF_App();
    }
}
