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
#include "AntiPinch.h"
#include "Motor_Service.h"
#include "Ign_Check.h"
#include "Fault_Check.h"
#include "Volt_Check.h"
#include "FailSafety_Mode.h"
#include "Freeze_Check.h"
#include "Limp_Home.h"
#include "Lin_Service.h"
#include "Mem_Service.h"
#include "Operating_Mode.h"
#include "Protection_Mode.h"
#include "Spi_Service.h"
#include "Re_Init.h"
#include "Sleep.h"
#include "Drv8889.h"
#include "Wdg.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
/*----------------------------------------------------------------------------*/
/* Static Functions Prototype                                                 */
/*----------------------------------------------------------------------------*/
static void Mode_Check(void);
static void Communication_Check(void);
static void Safety_Check(void);

/***********************************************************************************************************************
 * Function Name: Mode_Check
 * Description  : Checks and executes the primary operation modes (Normal, Test, Sleep).
 * Called By    : App_SwLogic
 ***********************************************************************************************************************/
static void Mode_Check(void)
{
    if ((protection_function == OFF) && (lin_bus_inactive_flag == OFF) && (AAF_Maximum_Torque_Test_Mode == OFF) && (G_Timer1ms.ProtectionCheck == 550))
    {
        Operating_Mode();
    }
#ifdef ENABLE_TORQUE_TEST
    else if (AAF_Maximum_Torque_Test_Mode == ON)
    {
        Torque_TestMode();
    }
#endif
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
    if ((protection_function == OFF) && (lin_bus_inactive_flag == OFF) && (AAF_Maximum_Torque_Test_Mode == OFF))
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

    // 4. Protection Mode
    if ((protection_function == ON) && (lin_bus_inactive_flag == OFF) && (AAF_Maximum_Torque_Test_Mode == OFF))
    {
        Protection_Mode();
    }
    if (LIMP_function == OFF)
    {
        Limp_Home();
    }
}

void AAF_SetType(void)
{
    // Macro
    AAFx_Type = CONFIG_AAF_TYPE;
    AAFx_Index = CONFIG_AAF_INDEX;
    AAF_location_type = CONFIG_AAF_LOCATION;
    TotalNumOfAAF = CONFIG_AAF_TOTAL;
    TotalNumOfAAFSensor = CONFIG_SENSOR_TOTAL;
    // init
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

void Hw_Reset(void)
{
    if (G_Timer1ms.PowerResetCheck >= 4000U)
    {
        Power_Reset_Flag = 1U;
    }
    if (sleep_step != 0U)
    {
        G_Timer1msFlag.LINResetCheckFlag = 1U;
    }
    else
    {
        G_Timer1msFlag.LINResetCheckFlag = 0U;
        G_Timer1ms.LINResetCheck = 0U;
    }
    if ((G_Timer1ms.LinBusInactive >= 15000U) || (G_Timer1ms.LINResetCheck >= 15000U) || ((Power_Reset_Flag == 1U) && (adc_avr >= ADC_UNDER_VOLTAGE_9V)))
    {
        while (1)
        {
        }
    }
}

/***********************************************************************************************************************
 * Function Name: AAF_Init
 * Description  : 부팅 시 AAF 초기화 (드라이버 설정, 타입 설정, 타이머 시작)
 * Called By    : main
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

	motor_cw_stall_value = MOTOR_CW_STALL_CHK_VALUE_NORMAL_VOLTAGE;
	motor_ccw_stall_value = MOTOR_CCW_STALL_CHK_VALUE_NORMAL_VOLTAGE;

	diag_mode_auto_dir = OPEN;
	G_Timer1msFlag.ProtectionCheckFlag = 1;

	voltage_status_change_complete = COMPLETE;
}

/***********************************************************************************************************************
 * Function Name: AAF_App
 * Description  : 메인 루프 1회 실행
 * Called By    : main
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
 * Function Name: App_SwLogic
 * Description  : Monitors software-level states executing logic in the EXACT order of the original loop.
 * Called By    : AAF_App
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
void App_SwLogic(void)
{
    // [Sequence 0] MCU Error Check
    Hw_Reset();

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
 * Function Name: Error_Check
 * Description  : 전압 / 모터 고장 / 단락 / 단선 / 결빙 판정과 복귀
 * Called By    : Error_CheckAfterIGN
 ***********************************************************************************************************************/
void Error_Check(void)
{
    if (stall_test_mode == 0U)
    {
        if (Error_CheckVoltage() == 1U)
        {
            return;
        }

        if (Error_IsFaultConfirmed() == 1U)
        {
            Error_UnknownStatus();      /* 확정 고장 : 정지, 초기값 송신 유지 */
        }

        if (Error_VoltageInRange() == 1U) /* 9~16V 에서만 */
        {
            if (Error_IsFaultConfirmed() == 0U)
            {
                Error_CheckShort();
            }
            if (Error_IsFaultConfirmed() == 0U)
            {
                Error_CheckOpen();
            }

            if (First_Powerchk == 1U)
            {
                if (fdl_fail >= 10U)
                {
                    AAFx_Circuit_Open = AAF_CIRCUIT_OPEN;
                    protection_function = ON;
                }
                else
                {
                    AAFx_Circuit_Open = NO_ERROR;
                }
            }

            Freeze_Hold_Mode_Recognition();

            if ((HevRdy == 0x01U) || (EngRunSta == 0x01U))
            {
                Error_Check_Recovery();
                Limp_Home_Recovery();
            }
        }
    }
}

void Error_UnknownStatus(void)
{
    Motor_Off();
    AAF_Tx_Position = UNKOWN_POSITION;
    AAFx_Position_Status = Unknown_Status;
    AAFx_InitStatus = DURING_INITIALIZATION;
    AAF_Tx_Position_Temporary = UNKOWN_POSITION;
    AAFx_Position_Status_Temporary = Unknown_Status;
    AAFx_InitStatus_Temporary = DURING_INITIALIZATION;
    aaf_step = FINISHED_OPERATE;
}
