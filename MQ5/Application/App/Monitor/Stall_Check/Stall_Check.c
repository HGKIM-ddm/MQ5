/***********************************************************************************************************************
 * File        : Stall_Check.c
 * Layer       : App             <== HERE
 *               Service
 *               Driver
 *               Hal
 *               Common
 * Description : 스톨 판정 / 스톨 임계값 변경
 ***********************************************************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Stall_Check.h"
#include "Config.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
/*----------------------------------------------------------------------------*/
/* Static Functions Prototype                                                 */
/*----------------------------------------------------------------------------*/
static void StallCheck_UpdateCounter(unsigned int low_limit);

/***********************************************************************************************************************
 * Function Name: StallCheck_UpdateCounter
 * Description  : TRQ_COUNT 가 기준값 이하로 연속되면 스톨 확정
 * Called By    : Stall_Check
 ***********************************************************************************************************************/
static void StallCheck_UpdateCounter(unsigned int low_limit)
{
    if (TRQ_COUNT <= low_limit)
    {
        if ((G_Timer1ms.StallTime >= STALL_CHK_WAIT_TIME) || (stall_test_mode == 1U))
        {
            stall_count++;
        }

        if (stall_count >= STALL_CNT_DEFAULT + STALL_CNT_COMPARISON_VAL)
        {
            motor_stall_flag = MOTOR_STALL;
            stall_count = STALL_CNT_DEFAULT;
        }
    }
    else
    {
        motor_stall_flag = MOTOR_NORMAL;
        stall_count = STALL_CNT_DEFAULT;
    }
}

/***********************************************************************************************************************
 * Function Name: Stall_Check
 * Description  : 모터 구동 중 회전 방향별 기준값으로 스톨 판정
 * Called By    : SpiCheck_HandleData
 ***********************************************************************************************************************/
void Stall_Check(void)
{
    if (motor_start == ON)
    {
        /* CW : RH CLOSE / LH OPEN,  CCW : RH OPEN / LH CLOSE */
        if ((AAF_location_type == RH_TYPE) == (dir_state == CLOSE))
        {
            StallCheck_UpdateCounter(motor_cw_stall_value);
        }
        else
        {
            StallCheck_UpdateCounter(motor_ccw_stall_value);
        }
    }
}
