/***********************************************************************************************************************
 * File        : Dio.c
 * Layer       : App
 *               RTE
 *               BSW
 *                 - Service
 *                 - EAL
 *                 - CDD
 *                 - MCAL          <== HERE
 *                 - Common
 * Description : 디지털 입출력 핀 읽기/쓰기
 ***********************************************************************************************************************/
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Dio.h"
#include "device_LX61101.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
void Dio_WriteChannel(Dio_ChannelType ID, Dio_LevelType Level)
{
    uint32 BitValue = (Level == (Dio_LevelType)STD_LOW) ? 0U : 1U;

    /* PB_GPxxx : 핀 비트밴드 접근 */
    switch (ID)
    {
        case DIO_CH_DRVOFF:     PB_GPA00 = BitValue;    break;
        case DIO_CH_DRV_SLEEP:  PB_GPA03 = BitValue;    break;
        case DIO_CH_DIR:        PB_GPA05 = BitValue;    break;
        case DIO_CH_NSCS:       PB_GPB03 = BitValue;    break;
        default:                                        break;    /* DIO_CH_NFAULT : 입력 핀 */
    }
}

/* 출력 채널 : ODR / 입력 채널(PB_GPC00) : IDR */
Dio_LevelType Dio_ReadChannel(Dio_ChannelType ID)
{
    uint32 BitValue = 0U;

    switch (ID)
    {
        case DIO_CH_DRVOFF:     BitValue = PB_GPA00;    break;
        case DIO_CH_DRV_SLEEP:  BitValue = PB_GPA03;    break;
        case DIO_CH_DIR:        BitValue = PB_GPA05;    break;
        case DIO_CH_NSCS:       BitValue = PB_GPB03;    break;
        case DIO_CH_NFAULT:     BitValue = PB_GPC00;    break;
        default:                                        break;
    }

    return (BitValue == 0U) ? (Dio_LevelType)STD_LOW : (Dio_LevelType)STD_HIGH;
}

/* 현재 레벨 반전 */
Dio_LevelType Dio_FlipChannel(Dio_ChannelType ID)
{
    Dio_LevelType NewLevel;
    NewLevel = (Dio_ReadChannel(ID) == (Dio_LevelType)STD_LOW) ? (Dio_LevelType)STD_HIGH
                                                                       : (Dio_LevelType)STD_LOW;

    Dio_WriteChannel(ID, NewLevel);

    return NewLevel;
}
