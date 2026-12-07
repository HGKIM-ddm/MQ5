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
#include "Config.h"
#include "AAF.h"
#include "Re_Init.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
void Error_StartVoltageProtection(void)
{
    if (voltage_protection_function == OFF)
    {
        voltage_protection_function = ON;
        protection_Mode_step = 0U;
        G_Timer1ms.ProtectionMode = 0U;
        G_Timer1msFlag.ProtectionModeFlag = 0U;
    }
}

void Error_ClearVoltageProtection(void)
{
    voltage_protection_function = OFF;

    if (protection_function == ON)
    {
        return;
    }

    if (protection_Mode_step == 4U)
    {
        protection_Mode_step = 5U;
    }
    else if (protection_Mode_step == 0U)
    {
        Re_InitRequest();
    }
    else if ((protection_Mode_step == 3U) &&
             (motor_start == OFF))
    {
        protection_Mode_step = 4U;
    }
    else
    {
        /* protection running */
    }
}

/***********************************************************************************************************************
 * Function Name: Error_CheckVoltage
 * Description  : 전압 상태(저전압/과전압)를 체크하고 임계값 이탈 시 모터를 정지하거나 보호 모드로 진입함
 * Arguments    : void
 * Return Value : 1 (즉시 정지 상황), 0 (정상 또는 대기 상황)
 ***********************************************************************************************************************/
uint8_t Error_CheckVoltage(void)
{
    if (adc_chk_ok_flag != 10U) return 0U;
    if (adc_avr == 0U) return 0U;                           
 
    /* 1. 저전압 (Under Voltage) */
    if (adc_avr <= ADC_UNDER_VOLTAGE_7V)
    {
        Error_UnknownStatus();                           
        AAFx_Low_Volt = UNDER_VOLTAGE;
        return 1U;
    }
 
    if ((AAFx_Low_Volt == UNDER_VOLTAGE))
    {
        if (adc_avr >= ADC_UNDER_VOLTAGE_9V)
        {
            AAFx_Low_Volt = NO_ERROR;
            Under_Voltage_Deceted = 0U;
            G_Timer1ms.Adc1sCheck = 0U;
            G_Timer1msFlag.Adc1sCheckFlag = 0U;
            Error_ClearVoltageProtection();

        }
    }
    else if (adc_avr <= ADC_UNDER_VOLTAGE_8_5V)
    {
        if (Under_Voltage_Deceted == 0U)
        {
            Under_Voltage_Deceted = 1U;
            G_Timer1ms.Adc1sCheck = 0U;
            G_Timer1msFlag.Adc1sCheckFlag = 1U;
        }
        if ((Under_Voltage_Deceted == 1U) && (G_Timer1ms.Adc1sCheck >= ADC_Detect_Time)) 
        {
            AAFx_Low_Volt = UNDER_VOLTAGE;
            DTC_Status |= 0x20u;
            Error_UnknownStatus();
            Error_StartVoltageProtection();                      
            G_Timer1ms.Adc1sCheck = ADC_Detect_Time;       
            G_Timer1msFlag.Adc1sCheckFlag = 0U;
        }
    }
    else
    {
        if (Under_Voltage_Deceted == 1U)
        {
            Under_Voltage_Deceted = 0U;
            G_Timer1ms.Adc1sCheck = 0U;
            G_Timer1msFlag.Adc1sCheckFlag = 0U;
        }
    }
 
    /* 2. 과전압 (Over Voltage) */
    if (adc_avr >= ADC_OVER_VOLTAGE_18V)
    {
        Error_UnknownStatus();                           
        AAFx_Over_Volt = OVER_VOLTAGE;
        return 1U;
    }
 
    if ((AAFx_Over_Volt == OVER_VOLTAGE))
    {
        if (adc_avr <= ADC_OVER_VOLTAGE_16V)
        {
            AAFx_Over_Volt = NO_ERROR;
            Over_Voltage_Deceted = 0U;
            G_Timer1ms.Adc1sCheck = 0U;
            G_Timer1msFlag.Adc1sCheckFlag = 0U;
            Error_ClearVoltageProtection();
        }
    }
    else
    {
        if (adc_avr >= ADC_OVER_VOLTAGE_16_5V)
        {
            if (Over_Voltage_Deceted == 0U)
            {
                Over_Voltage_Deceted = 1U;
                G_Timer1ms.Adc1sCheck = 0U;
                G_Timer1msFlag.Adc1sCheckFlag = 1U;
            }
            if ((Over_Voltage_Deceted == 1U) && (G_Timer1ms.Adc1sCheck >= ADC_Detect_Time)) 
            {
                AAFx_Over_Volt = OVER_VOLTAGE;
                DTC_Status |= 0x40u;
                Error_UnknownStatus();
                Error_StartVoltageProtection();                      
                G_Timer1ms.Adc1sCheck = ADC_Detect_Time;   
                G_Timer1msFlag.Adc1sCheckFlag = 0U;
            }
            else
            {
                //invaild
            }
        }
        else
        {
            if (Over_Voltage_Deceted == 1U)
            {
                Over_Voltage_Deceted = 0U;
                G_Timer1ms.Adc1sCheck = 0U;
                G_Timer1msFlag.Adc1sCheckFlag = 0U;
            }
        }
    }
 
    return 0U;
}
