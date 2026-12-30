/***********************************************************************************************************************
 * File        : Spi_Service.c
 * Layer       : App
 *               Service         <== HERE
 *               Driver
 *               Hal
 *               Common
 * Description : DRV8889 SPI 상태 확인 / 전압별 설정 변경
 ***********************************************************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Spi_Service.h"
#include "Config.h"
#include "Stall_Check.h"
#include "Drv8889.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
/*----------------------------------------------------------------------------*/
/* Static Functions Prototype                                                 */
/*----------------------------------------------------------------------------*/
// static void SpiCheck_ExecuteVoltageChange(void);
static void SpiCheck_SendCommand(void);
static void SpiCheck_HandleData(void);
static void SpiCheck_Init(void);
// static void SpiCheck_CurrentLimitingSelect(void);

/* =========================================================================================
 * SPI Check Helper Functions
 * ========================================================================================= */

/***********************************************************************************************************************
 * Function Name: SpiCheck_ExecuteVoltageChange
 * Description  : 전압 상태 변경 시 DRV8889 CTRL1 (전류 / 슬루율) 및 스톨 기준값 변경
 * Called By    : SpiCheck_Init
 ***********************************************************************************************************************/
// static void SpiCheck_ExecuteVoltageChange(void)
// {
//     if (voltage_status_spi == NORMAL_VOLTAGE)
//     {
//         Drv8889_WriteCtrl1(TRQ_DAC_43_75, SLEW_RATE_10V);   /* 0x0690 */
//         motor_cw_stall_value = MOTOR_CW_STALL_CHK_VALUE_NORMAL_VOLTAGE;
//         motor_ccw_stall_value = MOTOR_CCW_STALL_CHK_VALUE_NORMAL_VOLTAGE;
//     }
//     else if (voltage_status_spi == LOW_VOLTAGE)
//     {
//         Drv8889_WriteCtrl1(TRQ_DAC_43_75, SLEW_RATE_35V);   /* 0x0691 */
//         motor_cw_stall_value = MOTOR_CW_STALL_CHK_VALUE_LOW_VOLTAGE_1ST;
//         motor_ccw_stall_value = MOTOR_CCW_STALL_CHK_VALUE_LOW_VOLTAGE_1ST;
//     }
//     else
//     {
//         // Invalid
//     }
//
//     voltage_status_change_complete = WAIT;
//     G_Timer1msFlag.VoltStatChangeDelayFlag = 1U;
//     spi_action_step = 0U;
//     voltage_status_change = OFF;
// }

/***********************************************************************************************************************
 * Function Name: SpiCheck_SendCommand
 * Description  : CTRL7 (TRQ_COUNT) 읽기
 * Called By    : SpiCheck_Init
 ***********************************************************************************************************************/
static void SpiCheck_SendCommand(void)
{
    rx_16bit_spi[9] = Drv8889_ReadReg(DRV_CTRL7);     /* 동기 송수신 → 바로 데이터 처리 */
    spi_action_step = 3U;
}

/***********************************************************************************************************************
 * Function Name: SpiCheck_HandleData
 * Description  : Processes received SPI data and performs stall checking (Step 3).
 * Called By    : Spi_Check
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
static void SpiCheck_HandleData(void)
{
    TRQ_COUNT = (unsigned int)(rx_16bit_spi[9] & 0xFFU);
    AAF_OpenLoad = (unsigned int)(rx_16bit_spi[9] & 0x100U);
    AAF_OverCurrent = (unsigned int)(rx_16bit_spi[9] & 0x800U);

    G_Timer1ms.Spi = 0U;

    if (AAF_Maximum_Torque_Test_Mode == OFF)
    {
        Stall_Check();
    }
    else
    {
        motor_stall_flag = MOTOR_NORMAL;
    }

    spi_action_step = 0U;
}

/***********************************************************************************************************************
 * Function Name: SpiCheck_Init
 * Description  : Checks conditions to start a new SPI transaction (Step 0 Logic).
 * Called By    : Spi_Check
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
static void SpiCheck_Init(void)
{
    // Condition 1: Voltage Status Change
    // if ((voltage_status_change == ON) && (motor_start == OFF) && (G_Timer1ms.Spi >= 20U))
    // {
    //     SpiCheck_ExecuteVoltageChange();
    // }
    // Condition 2: Motor ON (Fast Polling)
    if ((motor_start == ON) && (G_Timer1ms.Spi >= 2U) && (spi_action_step == 0U))
    {
        SpiCheck_SendCommand();
    }
    // Condition 3: Idle (Slow Polling)
    else if ((G_Timer1ms.Spi >= 50U) && (spi_action_step == 0U))
    {

        // SpiCheck_CurrentLimitingSelect();

        if (voltage_status_change == OFF)
        {
            SpiCheck_SendCommand();
        }
    }
    else
    {
        // invalid
    }
}

// static void SpiCheck_CurrentLimitingSelect(void)
// {
//     if ((voltage_status_spi == LOW_VOLTAGE) && (Operating_flag == 0U))
//     {
//         if (adc_avr >= ADC_VOLTAGE_10_5V)
//         {
//             voltage_status_spi = NORMAL_VOLTAGE;
//             voltage_status_change = ON;
//         }
//     }
//     else if ((voltage_status_spi == NORMAL_VOLTAGE) && (Operating_flag == 0U))
//     {
//         if (adc_avr <= ADC_VOLTAGE_10V)
//         {
//             voltage_status_spi = LOW_VOLTAGE;
//             voltage_status_change = ON;
//         }
//     }
//     else
//     {
//         // invaild
//     }
// }

/***********************************************************************************************************************
 * Function Name: Spi_Check
 * Description  : Main function for SPI communication control and stall checking.
 * Metric Info  : FUCYC = 2 (Pass), FUNDC = 2 (Pass)
 * Called By    : Main Loop
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
void Spi_Check(void)
{
    switch (spi_action_step)
    {

    case 0:
        SpiCheck_Init();
        break;

    case 3:
        SpiCheck_HandleData();
        break;

    default:
        // Invalid
        break;
    }
}
