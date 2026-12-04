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
#include "AntiPinch.h"
#include "FailSafety_Mode.h"
#include "Fault_Check.h"
#include "Ign_Check.h"
#include "Limp_Home.h"
#include "Lin_Service.h"
#include "Mem_Service.h"
#include "Motor_Service.h"
#include "Operating_Mode.h"
#include "Protection_Mode.h"
#include "Re_Init.h"
#include "Sleep.h"
#include "Spi_Service.h"
#include "Volt_Check.h"
#include "Volt_Service.h"
#include "Drv8889.h"
#include "Wdg.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
    
/***********************************************************************************************************************
 * Function Name: Mode_Check
 * Description  : Checks and executes the primary operation modes (Normal, Test, Sleep).
 * Called By    : App_SwLogic
 ***********************************************************************************************************************/
static void Mode_Check(void)
{
    if ((protection_function == OFF) && (voltage_protection_function == OFF) && (protection_Mode_step == 0U) && (lin_bus_inactive_flag == OFF) && (AAF_Maximum_Torque_Test_Mode == OFF) && (G_Timer1ms.ProtectionCheck == 550)) 
    {
        Operating_Mode();
    }
    else if (AAF_Maximum_Torque_Test_Mode == ON) 
    {
        Torque_TestMode();
    }
    else if (lin_bus_inactive_flag == ON)
    {
        Sleep_Mode();
    }
    else
    {
        // invalid
    }

}

/***********************************************************************************************************************
 * Function Name: Communication_Check
 * Description  : Handles all communication related checks (LIN Rx/Tx, SPI).
 * Called By    : App_SwLogic
 ***********************************************************************************************************************/
static void Communication_Check(void)
{
    Lin_RxCheck();
    Lin_TxCheck();
    Spi_Check();
}   

/***********************************************************************************************************************
 * Function Name: Safety_Check
 * Description  : Checks and executes safety (Fail-safe, Antipinch) and protection modes.
 * Called By    : App_SwLogic
 ***********************************************************************************************************************/
static void Safety_Check(void)
{
    // 1. Fail Safety Mode
    if ((protection_function == OFF) && (voltage_protection_function == OFF) && (protection_Mode_step == 0U) && (lin_bus_inactive_flag == OFF) && (AAF_Maximum_Torque_Test_Mode == OFF))
    {
        FailSafety_Mode();
    }

    // 2. Anti-Pinch Logic
    if ((antipinch_previous_action == OPEN) || (antipinch_previous_action == CLOSE))
    {
        Antipinch_Move();
    }

    // 3. LIN Bus Check 
    Lin_BusCheck();
    if (G_Timer1ms.LinBusInactive < LIN_BUS_CHK_TIME_4_SEC)
    {
        Sleep_Wakeup();
    }

    // 4. Protection Mode
    ProtectionMode_Check();

   if (((protection_function == ON) || (voltage_protection_function == ON) || (protection_Mode_step != 0U)) && (lin_bus_inactive_flag == OFF) && (AAF_Maximum_Torque_Test_Mode == OFF))
    {
        Protection_Mode();
    }
}

void AAF_SetType(void)
{
	//Macro
	AAFx_Type           = CONFIG_AAF_TYPE;
    AAFx_Index          = CONFIG_AAF_INDEX;
    AAF_location_type   = CONFIG_AAF_LOCATION;
    TotalNumOfAAF       = CONFIG_AAF_TOTAL;
    TotalNumOfAAFSensor = CONFIG_SENSOR_TOTAL;
	//init
	aaf_step = AAF_INITIALIZATION;
	aaf_init_step = WAIT_INITIALIZATION;
	AAF_Tx_Position = UNKOWN_POSITION;
	AAFx_Position_Status = Unknown_Status;
	AAFx_InitStatus = DURING_INITIALIZATION;
}

void App_HwCheck(void)
{
    Error_CheckAfterIGN();

    ADC_GetStatus();
}

/***********************************************************************************************************************
 * Function Name: App_SwLogic
 * Description  : Monitors software-level states executing logic in the EXACT order of the original loop.
 * Called By    : AAF_App
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
void App_SwLogic(void)
{
    // [Sequence 1] Main Operation Mode Check
    Mode_Check();

    // [Sequence 2] Communication Check
    Communication_Check();

    // [Sequence 3] Safety & Protection Logic (Fail-safe, Antipinch, LIN Bus, Protection)
    Safety_Check();

    // [Sequence 4] Step Initialization Check
    Step_InitAndCheck();
}

/***********************************************************************************************************************
 * Function Name: AAF_Init
 * Description  : This function is main user init
 * Arguments    : None
 * Return Value : None
 ***********************************************************************************************************************/
void AAF_Init(void) 
{
	Mem_Init();

	Drv8889_Wakeup();

	AAF_SetType();

	Drv8889_Init();
	G_Timer1msFlag.SpiFlag = 1U;
	rx_16bit_spi[9] = Drv8889_ReadReg(DRV_CTRL7);
	TRQ_COUNT = (unsigned int)(rx_16bit_spi[9] & 0xFFU);

	G_Timer1msFlag.VoltCheckDelayFlag = 1; // POWER ON AFTER 500ms

	diag_mode_auto_dir = OPEN;
	G_Timer1msFlag.ProtectionCheckFlag = 1;

	voltage_status_change_complete = COMPLETE;
}

/***********************************************************************************************************************
 * Function Name: AAF_App
 * Description  : Application Main Loop Function.
 * Called By    : Main Loop (while(1))
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
void AAF_App(void) 
{
    Motor_UpdateStepPosition();

    // 1. Motor Action & Timer
    App_MotorAction();

    // 2. Hardware Signal Monitoring (IGN, ADC)
    App_HwCheck();

    // 3. Software Logic Execution (Modes, Comms, Safety)
    App_SwLogic();
    
    // 4. Watchdog Refresh
    Wdg_Refresh(); 
}

/***********************************************************************************************************************
 * Function Name: Error_Check
 * Description  : 외부 보호 요청, 전압, 드라이버 결함, 쇼트/오픈 상태를 순차적으로 체크함
 ***********************************************************************************************************************/
void Error_Check(void)
{
    static uint8_t error_step = 0U;

    if ((stall_test_mode == 0U))
    {
        switch (error_step)
        {
            case 0U:
                if (Error_CheckVoltage() == 1U) return;
                error_step++;
                break;
            case 1U:
                Error_CheckMotorFault();
                error_step++;
                break; 
            case 2U:
                Error_CheckShort();
                error_step++;
                break;

            case 3U:
                Error_CheckOpen();
                error_step++;
                break;

            case 4U:
                if (First_Powerchk == 1U)
                {
                    if (fdl_fail >= 10U)
                    {
                        AAFx_Circuit_Open = AAF_CIRCUIT_OPEN;
                    }
                    else
                    {
                        AAFx_Circuit_Open = NO_ERROR;
                    }
                }
                Limp_Home(); 
                error_step = 0U;
                break;

            default:
                error_step = 0U;
                break;
        }
        //Obd_DiagStatCheck();
    }
    else
    {
		//invaild
    }
}

void Error_UnknownStatus(void)
{
	Motor_Off();
	motor_start = OFF;
	G_Timer1msFlag.StallTimeFlag = 0U;
	G_Timer1ms.StallTime = 0U;
	softstart_complete = OFF;
	AAF_Tx_Position = UNKOWN_POSITION;
	AAFx_Position_Status = Unknown_Status;
	AAFx_InitStatus = DURING_INITIALIZATION;
	AAFx_SNSR1_Position = Initial_Value;
	AAFx_SNSR2_Position = Initial_Value;
	AAFx_SNSR3_Position = Initial_Value;
	AAFx_SNSR4_Position = Initial_Value;
	aaf_step = FINISHED_OPERATE;
}
