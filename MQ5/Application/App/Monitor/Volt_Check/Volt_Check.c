/***********************************************************************************************************************
 * File        : Volt_Check.c
 * Layer       : App             <== HERE
 *               Service
 *               Driver
 *               Hal
 *               Common
 * Description : 배터리 전압 상태 판정
 ***********************************************************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Volt_Check.h"
#include "AntiPinch.h"
#include "Config.h"
#include "AAF.h"
#include "Re_Init.h"

/*----------------------------------------------------------------------------*/
/* Static Functions Prototype                                                 */
/*----------------------------------------------------------------------------*/
static uint8_t Error_DetectVoltage(unsigned int *detected, uint8_t out_of_range);
static void Error_StartVoltageProtection(unsigned int *volt_error, uint8_t dtc);
static void Error_UpdateRecoveryTimer(uint8_t in_range);
static void Error_ClearVoltageProtection(void);

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/

/***********************************************************************************************************************
 * Function Name: Error_DetectVoltage
 * Description  : 전압 이탈이 ADC_Detect_Time 동안 유지되면 1 반환
 * Called By    : Error_CheckVoltage
 ***********************************************************************************************************************/
static uint8_t Error_DetectVoltage(unsigned int *detected, uint8_t out_of_range)
{
    uint8_t confirmed = 0U;

    if (out_of_range == 1U)
    {
        if (*detected == 0U)
        {
            *detected = 1U;
            G_Timer1ms.Adc1sCheck = 0U;
            G_Timer1msFlag.Adc1sCheckFlag = 1U;
        }

        if (G_Timer1ms.Adc1sCheck >= ADC_Detect_Time)
        {
            G_Timer1ms.Adc1sCheck = ADC_Detect_Time;
            G_Timer1msFlag.Adc1sCheckFlag = 0U;
            confirmed = 1U;
        }
    }
    else if (*detected == 1U)
    {
        *detected = 0U;
        G_Timer1ms.Adc1sCheck = 0U;
        G_Timer1msFlag.Adc1sCheckFlag = 0U;
    }
    else
    {
        /* 정상 전압 유지 */
    }

    return confirmed;
}

/***********************************************************************************************************************
 * Function Name: Error_StartVoltageProtection
 * Description  : 전압 에러 확정, 보호 모드 진입
 * Called By    : Error_CheckVoltage
 ***********************************************************************************************************************/
static void Error_StartVoltageProtection(unsigned int *volt_error, uint8_t dtc)
{
    protection_function = ON;
    Antipinch_Abort();
    Error_UnknownStatus();
    *volt_error = 1U;
    DTC_Status = dtc;
}

/***********************************************************************************************************************
 * Function Name: Error_UpdateRecoveryTimer
 * Description  : 정상 범위로 돌아온 시간 측정 (다시 벗어나면 리셋)
 * Called By    : Error_CheckVoltage
 ***********************************************************************************************************************/
static void Error_UpdateRecoveryTimer(uint8_t in_range)
{
    if (in_range != Adc_Recovery_Detected)
    {
        Adc_Recovery_Detected = in_range;
        G_Timer1ms.AdcRecoveryCheck = 0U;
        G_Timer1msFlag.AdcRecoveryCheckFlag = in_range;
    }
}

/***********************************************************************************************************************
 * Function Name: Error_CheckVoltage
 * Description  : 저전압 / 과전압 판정. 7V 이하, 18V 이상이면 1 반환
 * Called By    : Error_Check
 ***********************************************************************************************************************/
uint8_t Error_CheckVoltage(void)
{
    if ((adc_chk_ok_flag != 10U) || (adc_avr == 0U))
    {
        return 0U;
    }

    /* 1. 저전압 */
    if (adc_avr <= ADC_UNDER_VOLTAGE_7V)
    {
        Error_StartVoltageProtection(&AAFx_Low_Volt, 0x20U);
        return 1U;
    }

    if ((AAFx_Low_Volt == UNDER_VOLTAGE) && (protection_function == ON))
    {
        Error_UpdateRecoveryTimer((adc_avr >= ADC_UNDER_VOLTAGE_9V) ? 1U : 0U);
    }
    else if (Error_DetectVoltage(&Under_Voltage_Deceted, (adc_avr <= ADC_UNDER_VOLTAGE_8_5V) ? 1U : 0U) == 1U)
    {
        Error_StartVoltageProtection(&AAFx_Low_Volt, 0x20U);
    }
    else
    {
        /* 정상 또는 판정 중 */
    }

    /* 2. 과전압 */
    if (adc_avr >= ADC_OVER_VOLTAGE_18V)
    {
        Error_StartVoltageProtection(&AAFx_Over_Volt, 0x40U);
        return 1U;
    }

    if ((AAFx_Over_Volt == OVER_VOLTAGE) && (protection_function == ON))
    {
        Error_UpdateRecoveryTimer((adc_avr <= ADC_OVER_VOLTAGE_16V) ? 1U : 0U);
    }
    else if (Error_DetectVoltage(&Over_Voltage_Deceted, (adc_avr >= ADC_OVER_VOLTAGE_16_5V) ? 1U : 0U) == 1U)
    {
        Error_StartVoltageProtection(&AAFx_Over_Volt, 0x40U);
    }
    else
    {
        /* 정상 또는 판정 중 */
    }

    return 0U;
}

/***********************************************************************************************************************
 * Function Name: Error_VoltageInRange
 * Description  : 9~16V 이면 1 반환
 * Called By    : Error_Check
 ***********************************************************************************************************************/
uint8_t Error_VoltageInRange(void)
{
    return ((adc_chk_ok_flag == 10U) &&
            (adc_avr >= ADC_UNDER_VOLTAGE_9V) &&
            (adc_avr <= ADC_OVER_VOLTAGE_16V)) ? 1U : 0U;
}

/***********************************************************************************************************************
 * Function Name: Error_ClearVoltageProtection
 * Description  : 보호 모드 해제, 전압 타이머 리셋 후 재초기화
 * Called By    : Error_Check_Recovery
 ***********************************************************************************************************************/
static void Error_ClearVoltageProtection(void)
{
    protection_function = OFF;
    protection_Mode_step = 0U;
    Adc_Recovery_Detected = 0U;
    G_Timer1ms.Adc1sCheck = 0U;
    G_Timer1msFlag.Adc1sCheckFlag = 0U;
    G_Timer1ms.AdcRecoveryCheck = 0U;
    G_Timer1msFlag.AdcRecoveryCheckFlag = 0U;
    Re_Init();
}

/***********************************************************************************************************************
 * Function Name: Error_Check_Recovery
 * Description  : 정상 전압이 ADC_Recovery_Time 동안 유지되면 전압 에러 해제
 * Called By    : Error_Check
 ***********************************************************************************************************************/
void Error_Check_Recovery(void)
{
    if ((AAFx_Low_Volt == UNDER_VOLTAGE) && (G_Timer1ms.AdcRecoveryCheck >= ADC_Recovery_Time))
    {
        AAFx_Low_Volt = NO_ERROR;
        Under_Voltage_Deceted = 0U;
        Error_ClearVoltageProtection();
    }

    if ((AAFx_Over_Volt == OVER_VOLTAGE) && (G_Timer1ms.AdcRecoveryCheck >= ADC_Recovery_Time))
    {
        AAFx_Over_Volt = NO_ERROR;
        Over_Voltage_Deceted = 0U;
        Error_ClearVoltageProtection();
    }
}
