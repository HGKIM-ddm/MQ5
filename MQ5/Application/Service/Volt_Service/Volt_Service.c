/***********************************************************************************************************************
 * File        : Volt_Service.c
 * Layer       : App
 *               Service         <== HERE
 *               Driver
 *               Hal
 *               Common
 * Description : VBAT ADC 주기 읽기 / 10회 이동 평균
 ***********************************************************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Volt_Service.h"
#include "Config.h"
#include "Adc.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/

void ADC_GetStatus(void)
{
	G_Timer1msFlag.AdcCheckFlag = 1U;
	if (adc_chk_ready == 1U)
	{
		bat_adc = Adc_GetValue(ADC_CH_VBAT);
		adc_sum = 0U;

		for (uint8_t i = 9U; i > 0U; i--)
		{
			adc_chk[i] = adc_chk[i - 1U];
			adc_sum += adc_chk[i];
		}

		adc_chk[0] = bat_adc;

		adc_sum += adc_chk[0];

		adc_avr = adc_sum / 10U;

		adc_chk_ok_flag++;

		if (adc_chk_ok_flag >= 10U)
		{
			adc_chk_ok_flag = 10U;
		}

		adc_chk_ready = 0U;
		G_Timer1ms.AdcCheck = 0U;
		if ((adc_avr <= ADC_DRIVER_RESET_VOLTAGE) && (adc_chk_ok_flag >= 10U))
		{
			MotorResetCheckFlag = 1U;
			G_Timer1msFlag.PowerResetCheckFlag = 1U;
		}
		else
		{
			G_Timer1msFlag.PowerResetCheckFlag = 0U;
			G_Timer1ms.PowerResetCheck = 0U;
		}
	}
	else if ((G_Timer1ms.AdcCheck >= 10U) && (voltage_chk_delay_complete == 1U) && (adc_chk_ready == 0U))
	{
		adc_chk_ready = 1U;             /* Adc_GetValue 가 변환 완료까지 대기 */
		G_Timer1ms.AdcCheck = 0U;
	}
	else if (G_Timer1ms.VoltCheckDelay >= 5U)
	{
		voltage_chk_delay_complete = 1U;
		G_Timer1ms.VoltCheckDelay = 0U;
		G_Timer1msFlag.VoltCheckDelayFlag = 0U;
		// ADC_UpdateVoltStat();
	}
	else
	{
		// invaild
	}

	if ((G_Timer1ms.VoltStatChangeDelay >= 10U) && (motor_start == OFF))
	{
		voltage_status_change_complete = COMPLETE;
		G_Timer1ms.VoltStatChangeDelay = 0U;
		G_Timer1msFlag.VoltStatChangeDelayFlag = 0U;
	}
}

// void ADC_UpdateVoltStat(void)
// {
// 	if (voltage_status_spi == 0U)
// 	{
// 		if ((bat_adc >= ADC_POWER_ON_VOLTAGE) && (adc_avr < ADC_VOLTAGE_10V) && (motor_start == OFF))
// 		{
// 			voltage_status_spi = LOW_VOLTAGE;
// 		}
// 		else
// 		{
// 			voltage_status_spi = NORMAL_VOLTAGE;
// 		}
//
// 		voltage_status_change = ON;
// 	}
// }
