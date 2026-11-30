/***********************************************************************************************************************
 * File        : Adc_Tune.h
 * Layer       : App
 *               RTE
 *               BSW
 *                 - Service
 *                 - EAL
 *                 - CDD
 *                 - MCAL          <== HERE
 *                 - Common
 * Description : ADC 채널 ID 정의
 ***********************************************************************************************************************/
#ifndef ADC_TUNE_H
#define ADC_TUNE_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Config.h"

typedef uint8 Adc_ChannelType;

/*      Channel ID                                 |  ADC0 CH | Net (schematic)     |                  Note                 */

#define ADC_CH_VBAT         ((Adc_ChannelType)0U)  /* CH01      VBAT_SEN              Battery voltage (x0.0466)             */

#define ADC_CH_COUNT        (1U)

#endif /* ADC_TUNE_H */
