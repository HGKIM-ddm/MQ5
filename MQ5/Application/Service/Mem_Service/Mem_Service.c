/***********************************************************************************************************************
 * File        : Mem_Service.c
 * Layer       : App
 *               Service         <== HERE
 *               Driver
 *               Hal
 *               Common
 * Description : 위치 / 상태 데이터 저장 관리 (Boot ROM DFlash 함수 사용)
 ***********************************************************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Mem_Service.h"
#include "Config.h"
#include "device_LX61101.h"

/*******************************************************************************
**                      Local Definitions                                     **
*******************************************************************************/
#define MEM_FDL_ADDR        (0x000U)        /* DFlash 저장 주소 */
#define MEM_FDL_WORD        (6U)            /* 저장 데이터 24 byte = 6 word */
#define MEM_FDL_BLANK       (0xFFFFFFFFU)   /* 저장된 적 없는 값 */

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
/*----------------------------------------------------------------------------*/
/* Static Functions Prototype                                                 */
/*----------------------------------------------------------------------------*/
static void Mem_ErrorDelay(void);
static char Mem_FlashErase(uint32 addr);
static char Mem_FlashWrite(const uint8_t *buff, uint32 addr, uint16 word_cnt);
static char Mem_FlashRead(uint32_t *buff, uint32 addr, uint16 word_cnt);
static void Mem_ClearReadData(void);

/***********************************************************************************************************************
 * Function Name: Mem_ErrorDelay
 * Description  : 오류 시 100ms 대기 후 fdl_fail 증가
 * Called By    : Mem_Write, Mem_Read
 ***********************************************************************************************************************/
static void Mem_ErrorDelay(void)
{
    while (*(volatile unsigned int *)&G_Timer1ms.FdlErrorCheck < 100U)
    {
    }
    fdl_fail += 1U;
}

static char Mem_FlashErase(uint32 addr)
{
    return (DFlashErasePage(addr) == ERR_CODE_SUCCESS) ? (char)0 : (char)1;
}

/* byte 버퍼를 word (little endian) 로 묶어 쓰기 */
static char Mem_FlashWrite(const uint8_t *buff, uint32 addr, uint16 word_cnt)
{
    uint32 data[MEM_FDL_WORD];
    uint16 i;

    for (i = 0U; i < word_cnt; i++)
    {
        data[i] = (uint32)buff[(i * 4U)]
                | ((uint32)buff[(i * 4U) + 1U] << 8U)
                | ((uint32)buff[(i * 4U) + 2U] << 16U)
                | ((uint32)buff[(i * 4U) + 3U] << 24U);
    }

    return (DFlashWrite(addr, data, word_cnt) == ERR_CODE_SUCCESS) ? (char)0 : (char)1;
}

static char Mem_FlashRead(uint32_t *buff, uint32 addr, uint16 word_cnt)
{
    return (DFlashRead(addr, buff, word_cnt) == ERR_CODE_SUCCESS) ? (char)0 : (char)1;
}

/***********************************************************************************************************************
 * Function Name: Mem_ClearReadData
 * Description  : 읽은 값 초기화 (Step_Check 에서 재초기화로 판정됨)
 * Called By    : Mem_Read
 ***********************************************************************************************************************/
static void Mem_ClearReadData(void)
{
    close_memory_read           = 0U;
    open_memory_read            = 0U;
    now_step_memory_read        = 0U;
    position_memory_read        = UNKOWN_POSITION;
    Initial_memory_read         = OFF;
    limit_memory_read           = 0U;
    position_status_memory_read = Unknown_Status;
    AAFx_InitStatus_memory_read = DURING_INITIALIZATION;
    DTC_memory_read             = 0U;
    power_chk_memory_read       = Shutdown_Check;
    First_Powerchk_memory_read  = 0U;
}

/***********************************************************************************************************************
 * Function Name: Mem_Init
 * Description  : 저장 상태 변수 초기화 (Boot ROM DFlash 함수는 별도 초기화 없음)
 * Called By    : AAF_Init
 ***********************************************************************************************************************/
void Mem_Init(void)
{
    ret = 0;

    G_Timer1msFlag.FdlErrorCheckFlag = 0U;
    G_Timer1ms.FdlErrorCheck = 0U;
}

/***********************************************************************************************************************
 * Function Name: Mem_Write
 * Description  : 현재 위치 / 상태를 DFlash 에 저장
 * Called By    : Step_InitAndCheck, Sleep
 ***********************************************************************************************************************/
void Mem_Write(void)
{
    G_Timer1msFlag.FdlErrorCheckFlag = 0U;
    G_Timer1ms.FdlErrorCheck = 0U;

    close_memory_write = step_position_close;
    open_memory_write = step_position_open;
    now_step_memory_write = (unsigned int)step_position;
    Initial_memory_write = evrdy_on_flag;
    limit_memory_write = limit_step_position;

    /* 시동 OFF 후 초기값 송신 중 : 보관해 둔 실제 위치 저장 */
    if ((AAF_LINOut == 0x00U) && (IGN_Chk == 2U))
    {
        position_memory_write = AAF_Tx_Position_Temporary;
        position_status_memory_write = AAFx_Position_Status_Temporary;
        AAFx_InitStatus_memory_write = AAFx_InitStatus_Temporary;
    }
    else
    {
        position_memory_write = AAF_Tx_Position;
        position_status_memory_write = AAFx_Position_Status;
        AAFx_InitStatus_memory_write = AAFx_InitStatus;
    }

    DTC_memory_write = (DTC_Status != 0U) ? DTC_Status : DTC_memory_read;
    power_chk_memory_write = power_chk;
    First_Powerchk_memory_write = First_Powerchk;

    /* 4byte data */
    w_buff[0] = (uint8_t)(close_memory_write & 0xFFU);
    w_buff[1] = (uint8_t)((close_memory_write >> 8U) & 0xFFU);
    w_buff[2] = (uint8_t)((close_memory_write >> 16U) & 0xFFU);
    w_buff[3] = (uint8_t)((close_memory_write >> 24U) & 0xFFU);

    w_buff[4] = (uint8_t)(open_memory_write & 0xFFU);
    w_buff[5] = (uint8_t)((open_memory_write >> 8U) & 0xFFU);
    w_buff[6] = (uint8_t)((open_memory_write >> 16U) & 0xFFU);
    w_buff[7] = (uint8_t)((open_memory_write >> 24U) & 0xFFU);

    w_buff[8] = (uint8_t)(now_step_memory_write & 0xFFU);
    w_buff[9] = (uint8_t)((now_step_memory_write >> 8U) & 0xFFU);
    w_buff[10] = (uint8_t)((now_step_memory_write >> 16U) & 0xFFU);
    w_buff[11] = (uint8_t)((now_step_memory_write >> 24U) & 0xFFU);

    /* 1byte / 2byte data */
    w_buff[12] = (uint8_t)(position_memory_write & 0xFFU);
    w_buff[13] = (uint8_t)(Initial_memory_write & 0xFFU);

    w_buff[14] = (uint8_t)(limit_memory_write & 0xFFU);
    w_buff[15] = (uint8_t)((limit_memory_write >> 8U) & 0xFFU);

    w_buff[16] = (uint8_t)(position_status_memory_write & 0x0FU);
    w_buff[17] = (uint8_t)(AAFx_InitStatus_memory_write & 0x0FU);

    w_buff[18] = (uint8_t)(DTC_memory_write & 0xFFU);
    w_buff[19] = (uint8_t)((DTC_memory_write >> 8U) & 0xFFU);

    w_buff[20] = (uint8_t)(power_chk_memory_write & 0xFFU);
    w_buff[21] = (uint8_t)((power_chk_memory_write >> 8U) & 0xFFU);

    w_buff[22] = (uint8_t)(First_Powerchk_memory_write & 0xFFU);
    w_buff[23] = (uint8_t)((First_Powerchk_memory_write >> 8U) & 0xFFU);

    ret = Mem_FlashErase(MEM_FDL_ADDR);

    G_Timer1msFlag.FdlErrorCheckFlag = 1U;

    if (ret != 0) // error
    {
        Mem_ErrorDelay();
    }

    ret = Mem_FlashWrite(w_buff, MEM_FDL_ADDR, MEM_FDL_WORD);

    if (ret != 0) // error
    {
        G_Timer1ms.FdlErrorCheck = 0U;
        Mem_ErrorDelay();
    }

    G_Timer1msFlag.FdlErrorCheckFlag = 0U;
    G_Timer1ms.FdlErrorCheck = 0U;
}

/***********************************************************************************************************************
 * Function Name: Mem_Read
 * Description  : 저장된 위치 / 상태 읽기 (읽기 오류나 저장된 적 없으면 초기값)
 * Called By    : Step_InitAndCheck
 ***********************************************************************************************************************/
void Mem_Read(void)
{
    ret = Mem_FlashRead(r_buff, MEM_FDL_ADDR, MEM_FDL_WORD);

    if (ret != 0) // error
    {
        Mem_ClearReadData();

        G_Timer1ms.FdlErrorCheck = 0U;
        G_Timer1msFlag.FdlErrorCheckFlag = 1U;
        Mem_ErrorDelay();
        G_Timer1msFlag.FdlErrorCheckFlag = 0U;
        G_Timer1ms.FdlErrorCheck = 0U;

        return;
    }

    if (r_buff[0U] == MEM_FDL_BLANK)
    {
        Mem_ClearReadData();
        return;
    }

    /* 4byte data */
    close_memory_read = (unsigned int)r_buff[0U];
    open_memory_read = (unsigned int)r_buff[1U];
    now_step_memory_read = (unsigned int)r_buff[2U];

    /* 1byte / 2byte data */
    position_Initial_combined_read = (unsigned int)r_buff[3U] & 0xFFFFU;
    position_memory_read = position_Initial_combined_read & 0xFFU;
    Initial_memory_read = (position_Initial_combined_read >> 8U) & 0xFFU;

    limit_memory_read = (unsigned int)(r_buff[3U] >> 16U) & 0xFFFFU;

    position_Initstatus_combined_read = (unsigned int)r_buff[4U] & 0xFFFFU;
    position_status_memory_read = position_Initstatus_combined_read & 0x0FU;
    AAFx_InitStatus_memory_read = (position_Initstatus_combined_read >> 8U) & 0x0FU;

    DTC_memory_read = (unsigned int)(r_buff[4U] >> 16U) & 0xFFFFU;

    power_chk_memory_read = (unsigned int)r_buff[5U] & 0xFFFFU;
    First_Powerchk_memory_read = (unsigned int)(r_buff[5U] >> 16U) & 0xFFFFU;

    if (position_status_memory_read >= Memory_Range_Break)
    {
        position_status_memory_read = Memory_Range_Init;
    }
    if (AAFx_InitStatus_memory_read >= Memory_Range_Break)
    {
        AAFx_InitStatus_memory_read = Memory_Range_Init;
    }
}

/***********************************************************************************************************************
 * Function Name: Mem_PositionWrite
 * Description  : 실제 위치를 보관하고 LIN 으로는 초기값 송신 (시동 OFF)
 * Called By    : Step_InitAndCheck
 ***********************************************************************************************************************/
void Mem_PositionWrite(void)
{
    AAF_Tx_Position_Temporary = AAF_Tx_Position;
    AAFx_Position_Status_Temporary = AAFx_Position_Status;
    AAFx_InitStatus_Temporary = AAFx_InitStatus;

    AAF_Tx_Position = UNKOWN_POSITION;
    AAFx_Position_Status = Unknown_Status;
    AAFx_InitStatus = DURING_INITIALIZATION;
}

/***********************************************************************************************************************
 * Function Name: Mem_PositionRead
 * Description  : 보관해 둔 실제 위치 복원 (시동 ON)
 * Called By    : Step_InitAndCheck
 ***********************************************************************************************************************/
void Mem_PositionRead(void)
{
    AAF_Tx_Position = AAF_Tx_Position_Temporary;
    AAFx_Position_Status = AAFx_Position_Status_Temporary;
    AAFx_InitStatus = AAFx_InitStatus_Temporary;
}
