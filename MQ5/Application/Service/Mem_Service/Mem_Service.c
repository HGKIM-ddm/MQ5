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
#define MEM_FDL_ADDR        (0x000U)        /* DFlash 저장 주소 (LX 확인 필요 : 오프셋 / 절대주소) */
#define MEM_FDL_WORD        (5U)            /* 저장 데이터 20 byte = 5 word (len 단위 word 가정) */

/*******************************************************************************
**                      Local Functions                                       **
*******************************************************************************/
/* 오류 시 100ms 대기 후 fdl_fail 증가 */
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

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
/* Boot ROM DFlash 함수는 별도 초기화 없음 */
void Mem_Init(void)
{
	ret = 0;

	G_Timer1msFlag.FdlErrorCheckFlag = 0U;
	G_Timer1ms.FdlErrorCheck = 0U;
}

void Mem_Write(void)
{
	G_Timer1msFlag.FdlErrorCheckFlag = 0U;
	G_Timer1ms.FdlErrorCheck = 0U;
	close_memory_write = step_position_close;
	open_memory_write = step_position_open;
	now_step_memory_write = step_position;
	Initial_memory_write = evrdy_on_flag;
	limit_memory_write = limit_step_position;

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

	DTC_memory_write |= DTC_Status;
	power_chk_memory_write = power_chk;
	First_Powerchk_memory_write = First_Powerchk;

	w_buff[0] = close_memory_write & 0x00FFU;
	w_buff[1] = (close_memory_write & 0xFF00U) >> 8U;

	w_buff[2] = open_memory_write & 0x00FFU;
	w_buff[3] = (open_memory_write & 0xFF00U) >> 8U;

	w_buff[4] = now_step_memory_write & 0x00FFU;
	w_buff[5] = (now_step_memory_write & 0xFF00U) >> 8U;

	w_buff[6] = position_memory_write & 0xFFU;
	w_buff[7] = (Initial_memory_write & 0xFFU);

	w_buff[8] = limit_memory_write & 0x00FFU;
	w_buff[9] = (limit_memory_write & 0xFF00U) >> 8U;

	w_buff[10] = position_status_memory_write & 0x0FU;
	w_buff[11] = (AAFx_InitStatus_memory_write & 0x0FU);

	w_buff[12] = DTC_memory_write & 0x00FFU;
	w_buff[13] = (DTC_memory_write & 0xFF00U) >> 8U;

	w_buff[14] = power_chk_memory_write & 0x00FFU;
	w_buff[15] = (power_chk_memory_write & 0xFF00U) >> 8U;

	w_buff[16] = First_Powerchk_memory_write & 0x00FFU;
	w_buff[17] = (First_Powerchk_memory_write & 0xFF00U) >> 8U;

	// w_buff[18] = FW_VERSION & 0x00FFU;
	// w_buff[19] = (FW_VERSION & 0xFF00U) >> 8U;   // 0x00

	ret = Mem_FlashErase(MEM_FDL_ADDR);

	G_Timer1msFlag.FdlErrorCheckFlag = 1U;

	if (ret != 0) // error
	{
		Mem_ErrorDelay();
	}

	ret = Mem_FlashWrite(w_buff, MEM_FDL_ADDR, MEM_FDL_WORD);

	G_Timer1msFlag.FdlErrorCheckFlag = 1U;

	if (ret != 0) // error
	{
		Mem_ErrorDelay();
	}

	G_Timer1msFlag.FdlErrorCheckFlag = 0U;
	G_Timer1ms.FdlErrorCheck = 0U;
}

void Mem_Read(void)
{

	ret = Mem_FlashRead(r_buff, MEM_FDL_ADDR, MEM_FDL_WORD);

	G_Timer1msFlag.FdlErrorCheckFlag = 1U;

	if (ret != 0) // error
	{
		//초기화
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
        // fw_version_memory_read      = 0xFFFFU;    

		Mem_ErrorDelay();

		return;
	}

	G_Timer1msFlag.FdlErrorCheckFlag = 0U;
	G_Timer1ms.FdlErrorCheck = 0U;

	close_memory_read = (unsigned int)r_buff[0U] & 0xFFFFu;
	open_memory_read = (unsigned int)(r_buff[0U] >> 16U) & 0xFFFFu;

	now_step_memory_read = (unsigned int)r_buff[1U] & 0xFFFFu;

	position_Initial_combined_read = (unsigned int)(r_buff[1U] >> 16U) & 0xFFFFu;
	position_memory_read = (unsigned int)position_Initial_combined_read & 0xFFu;
	Initial_memory_read = (unsigned int)(position_Initial_combined_read >> 8U) & 0xFFu;

	limit_memory_read = (unsigned int)r_buff[2U] & 0xFFFFu;

	position_Initstatus_combined_read = (unsigned int)(r_buff[2U] >> 16U) & 0xFFFFu;
	position_status_memory_read = (unsigned int)position_Initstatus_combined_read & 0x0Fu;
	AAFx_InitStatus_memory_read = (unsigned int)(position_Initstatus_combined_read >> 8U) & 0x0Fu;

	DTC_memory_read = (unsigned int)(r_buff[3U]) & 0xFFFFu;

	power_chk_memory_read = (unsigned int)(r_buff[3U] >> 16U) & 0xFu;
	First_Powerchk_memory_read = (unsigned int)(r_buff[4U]) & 0xFu;
	
	// fw_version_memory_read = (unsigned int)(r_buff[4U] >> 16U) & 0xFFFFu; // 버전 읽기 (r_buff[4] 상위 16bit)

	if (position_status_memory_read >= Memory_Range_Break)
	{
		position_status_memory_read = Memory_Range_Init;
	}
	if (AAFx_InitStatus_memory_read >= Memory_Range_Break)
	{
		AAFx_InitStatus_memory_read = Memory_Range_Init;
	}
}

void Mem_PositionWrite(void)
{
    AAF_Tx_Position_Temporary = AAF_Tx_Position;
    AAFx_Position_Status_Temporary = AAFx_Position_Status;
    AAFx_InitStatus_Temporary = AAFx_InitStatus;

    AAF_Tx_Position = UNKOWN_POSITION;
    AAFx_Position_Status = Unknown_Status;
    AAFx_InitStatus = DURING_INITIALIZATION;
}

void Mem_PositionRead(void)
{
    AAF_Tx_Position = AAF_Tx_Position_Temporary;
    AAFx_Position_Status = AAFx_Position_Status_Temporary;
    AAFx_InitStatus = AAFx_InitStatus_Temporary;
}
