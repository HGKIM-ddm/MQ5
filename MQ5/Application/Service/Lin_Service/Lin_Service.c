/***********************************************************************************************************************
 * File        : Lin_Service.c
 * Layer       : App
 *               Service         <== HERE
 *               Driver
 *               Hal
 *               Common
 * Description : LIN 수신 / 응답 처리, 버스 감시
 ***********************************************************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Lin_Service.h"
#include "Config.h"
#include "Motor_Service.h"
#include "Re_Init.h"
#include "Sleep.h"
#include "Lin.h"

/*----------------------------------------------------------------------------*/
/* Static Functions Prototype                                                 */
/*----------------------------------------------------------------------------*/
static uint8_t Lin_CheckIGN(void);
static void Lin_UpdateErrorCount(unsigned int *count, uint8_t is_ok, unsigned int max_count);
#if (ALIVE_CHECK_ENABLE == ON)
static void Lin_CheckAlive(uint8_t alive_rx);
#endif
static unsigned int Lin_CalculateChecksum(const uint8_t *data, uint8_t length, unsigned int alive);
static void Lin_CalculateVerifyChecksum(uint8_t is_response_received);
static void Lin_HandleReceivedResponse(void);
static void Lin_CheckBusError(void);
#ifdef ENABLE_TORQUE_TEST
static void Lin_ParseTorqueTestMode(void);
static void Lin_ExecuteTorqueTestMode(void);
#endif
static void Lin_DiagRx(void);
static void Lin_DiagAction(void);
static void Lin_TranslateRxData(void);
static void Lin_ProcessTargetCommand(void);
static void Lin_ParseCommand(void);
static void Lin_Error_Status(void);

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/

/***********************************************************************************************************************
 * Function Name: Lin_CheckIGN
 * Description  : 시동 신호 500ms 이후면 1 반환 (Alive / Checksum 카운트 시작 조건)
 * Called By    : Lin_CheckAlive, Lin_CalculateVerifyChecksum, Lin_CheckBusError
 ***********************************************************************************************************************/
static uint8_t Lin_CheckIGN(void)
{
    return ((G_Timer1ms.IgnCheck >= 500U) && ((EngRunSta == 0x01U) || (HevRdy == 0x01U))) ? 1U : 0U;
}

/***********************************************************************************************************************
 * Function Name: Lin_UpdateErrorCount
 * Description  : LIN 에러 카운트 갱신 (정상 -4, 에러 +2)
 * Called By    : Lin_CheckAlive, Lin_CalculateVerifyChecksum, Lin_CheckBusError
 ***********************************************************************************************************************/
static void Lin_UpdateErrorCount(unsigned int *count, uint8_t is_ok, unsigned int max_count)
{
    if (is_ok == 1U)
    {
        *count = (*count >= 4U) ? (*count - 4U) : 0U;
    }
    else
    {
        *count = (*count <= (max_count - 2U)) ? (*count + 2U) : max_count;
    }
}

#if (ALIVE_CHECK_ENABLE == ON)
/***********************************************************************************************************************
 * Function Name: Lin_CheckAlive
 * Description  : Alive 값이 직전과 같으면 에러 (자기 AAF 차례 프레임에서만 호출)
 * Called By    : Lin_CalculateVerifyChecksum
 ***********************************************************************************************************************/
static void Lin_CheckAlive(uint8_t alive_rx)
{
    static uint8_t LastAliveRx = 0xFFU;     /* 0xFF : 기준값 없음 */

    if ((LastAliveRx != 0xFFU) && (Lin_CheckIGN() == 1U))
    {
        Lin_UpdateErrorCount(&AliveError_Count, (alive_rx != LastAliveRx) ? 1U : 0U, ALIVE_ERROR_MAX_COUNT);
    }
    LastAliveRx = alive_rx;
}
#endif

/***********************************************************************************************************************
 * Function Name: Lin_CalculateChecksum
 * Description  : 데이터의 상위 / 하위 4bit 합과 Alive 로 체크섬 계산
 * Called By    : Lin_CalculateVerifyChecksum, Lin_TxCheck
 * Arguments    : data - 체크섬 앞까지의 데이터, length - 바이트 수, alive - Alive 값
 ***********************************************************************************************************************/
static unsigned int Lin_CalculateChecksum(const uint8_t *data, uint8_t length, unsigned int alive)
{
    unsigned int sum = alive;
    uint8_t i;

    for (i = 0U; i < length; i++)
    {
        sum += ((unsigned int)data[i] >> 4U) + ((unsigned int)data[i] & 0x0FU);
    }

    return (16U - (sum & 0x0FU)) & 0x0FU;
}

/***********************************************************************************************************************
 * Function Name: Lin_CalculateVerifyChecksum
 * Description  : 수신 프레임 체크섬 / Alive 판정
 * Called By    : Lin_HandleReceivedResponse
 ***********************************************************************************************************************/
static void Lin_CalculateVerifyChecksum(uint8_t is_response_received)
{
    unsigned int alive_rx = (unsigned int)(Slave_RxData1[5] & 0x0FU);
    uint8_t is_ok;

    AAF_LIN_ChkSum_CHK = WAIT;

    if (is_response_received == 1U)
    {
        Req_Alive_Tx = alive_rx;

        is_ok = (Lin_CalculateChecksum(Slave_RxData1, 5U, alive_rx) == ((unsigned int)Slave_RxData1[5] >> 4U)) ? 1U : 0U;
        AAF_LIN_ChkSum_CHK = (is_ok == 1U) ? PASS : FAIL;

        if (Lin_CheckIGN() == 1U)
        {
            Lin_UpdateErrorCount(&CheckSumError_Count, is_ok, CHKSUM_ERROR_MAX_COUNT);
        }

#if (ALIVE_CHECK_ENABLE == ON)
        /* 체크섬 결과와 무관하게 판정 */
        if (((unsigned int)Slave_RxData1[0] >> 6U) == AAFx_Index)
        {
            Lin_CheckAlive((uint8_t)alive_rx);
        }
#endif
    }
}

/***********************************************************************************************************************
 * Function Name: Lin_HandleReceivedResponse
 * Description  : LIN 수신 처리 (0x25 / 0x3C 데이터 저장, 체크섬 / Alive 판정, 버스 타이머 리셋, Wakeup)
 * Called By    : Lin_RxCheck
 ***********************************************************************************************************************/
static void Lin_HandleReceivedResponse(void)
{
	static uint32 last_rx_ms = 0U;
	uint32 now_rx_ms;
	uint8_t receive_response_flag = 0U;

	if (Lin_GetRxData(LIN_CTRL, Slave_RxData1) == TRUE)
	{
		lin_rx_chk_flag = ON;
		receive_response_flag = 1U;
	}

	(void)Lin_GetRxData(LIN_MASTER_REQ, Slave_RxSwData1);

	now_rx_ms = Lin_GetLastRxMs();
	if ((now_rx_ms != last_rx_ms) || (receive_response_flag == 1U))
	{
		last_rx_ms = now_rx_ms;

		Lin_CalculateVerifyChecksum(receive_response_flag);

		G_Timer1ms.LinBusInactive = 0U;

		Sleep_Wakeup();
	}
}

/***********************************************************************************************************************
 * Function Name: Lin_CheckBusError
 * Description  : LIN 통신 에러 (깨진 프레임) 를 체크섬 에러 카운트에 반영
 * Called By    : Lin_RxCheck
 ***********************************************************************************************************************/
static void Lin_CheckBusError(void)
{
	uint8_t error_cnt = Lin_GetErrorCount();

	if (Lin_CheckIGN() == 1U)
	{
		for (; error_cnt > 0U; error_cnt--)
		{
			Lin_UpdateErrorCount(&CheckSumError_Count, 0U, CHKSUM_ERROR_MAX_COUNT);
		}
	}
}

#ifdef ENABLE_TORQUE_TEST
/***********************************************************************************************************************
 * Function Name: Lin_ParseTorqueTestMode
 * Description  : 토크 테스트 및 초기화 관련 플래그 파싱 및 즉각 Re_Init 검사 수행
 ***********************************************************************************************************************/
static void Lin_ParseTorqueTestMode(void)
{
	AAF_Init_Flag = (unsigned int)((ID_chk_rxdata[1U] & 0x80U) >> 7U);
	AAF_Flap_Fixation_Test_Mode = (unsigned int)((ID_chk_rxdata[2U] & 0x80U) >> 7U);
	AAF_Maximum_Torque_Test_Mode = (unsigned int)((ID_chk_rxdata[3U] & 0x80U) >> 7U);
	Re_Init_check = (unsigned int)((ID_chk_rxdata[4U] & 0x80U) >> 7U);

	if (Re_Init_check == 0x01U)
	{
		Re_Init_check_flag = 1U;
	}
	else
	{
		Re_Init_check_flag = 0U;
	}

	if ((Re_Init_check_flag == 1U) && (aaf_step == AAF_WAITING) && (Re_Init_check_prev == 0U))
	{
		Re_Init();
	}
	Re_Init_check_prev = Re_Init_check;
}

/***********************************************************************************************************************
 * Function Name: Lin_ExecuteTorqueTestMode
 * Description  : 파싱된 플래그를 기반으로 토크, 고정 테스트 모드 토글 동작 및 초기화 수행
 ***********************************************************************************************************************/
static void Lin_ExecuteTorqueTestMode(void)
{
	if ((AAF_Init_Flag_tog == OFF) && (AAF_Init_Flag == ON))
	{
		if (((ID_chk_rxdata[1U] & 0x7FU) == 0x7FU) || ((ID_chk_rxdata[2U] & 0x7FU) == 0x7FU) || ((ID_chk_rxdata[3U] & 0x7FU) == 0x7FU))
		{
			evrdy_on_flag = OFF;
			Re_Init();
		}
		AAF_Init_Flag_tog = ON;
	}
	else if ((AAF_Init_Flag_tog == ON) && (AAF_Init_Flag == OFF))
	{
		AAF_Init_Flag_tog = OFF;
	}
	else
	{
		// Waiting
	}

	if ((AAF_Flap_Fixation_Test_Mode_tog == OFF) && (AAF_Flap_Fixation_Test_Mode == ON))
	{
		AAF_Flap_Fixation_Test_Mode_tog = ON;
	}
	else if ((AAF_Flap_Fixation_Test_Mode_tog == ON) && (AAF_Flap_Fixation_Test_Mode == OFF))
	{
		evrdy_on_flag = OFF;
		Re_Init();
		AAF_Flap_Fixation_Test_Mode_tog = OFF;
	}
	else
	{
		// Waiting
	}

	if ((AAF_Maximum_Torque_Test_Mode_tog == OFF) && (AAF_Maximum_Torque_Test_Mode == ON))
	{
		AAF_Maximum_Torque_Test_Mode_tog = ON;
	}
	else if ((AAF_Maximum_Torque_Test_Mode_tog == ON) && (AAF_Maximum_Torque_Test_Mode == OFF))
	{
		evrdy_on_flag = OFF;
		Re_Init();
		AAF_Maximum_Torque_Test_Mode_tog = OFF;
	}
	else
	{
		// Waiting
	}
}
#endif

static void Lin_DiagRx(void)
{
	if (Slave_RxSwData1[0U] == 0x26u)
	{
		if ((Slave_RxSwData1[1U] == 0x06U) && (Slave_RxSwData1[2U] == 0xB2U) && (Slave_RxSwData1[3U] == 0x01U) && (Slave_RxSwData1[4U] == 0x0Au) && (Slave_RxSwData1[5U] == 0x00U) && (Slave_RxSwData1[6U] == 0x0Bu) && (Slave_RxSwData1[7U] == 0x00U))
		{
			SW_Chk = 1U; // SW VER
		}
		else
		{
			SW_Chk = 3U;
		}
	}
	else
	{
		SW_Chk = 0U;
	}
}

static void Lin_DiagAction(void)
{
	if (SW_Chk == 1U)
	{
		Slave_SwData[0] = (uint8_t)(0x26u);
		Slave_SwData[1] = (uint8_t)(0x05u);
		Slave_SwData[2] = (uint8_t)(0xF2u);
		Slave_SwData[3] = (uint8_t)(CONFIG_VEHICLE_ID);											  // VECHILE
		Slave_SwData[4] = (uint8_t)(TO_ENGINE_MODEL_BYTE(CONFIG_ENGINE_TYPE, CONFIG_MODEL_TYPE)); // ENGINE, MODEL
		Slave_SwData[5] = (uint8_t)(TO_BCD(FW_VER_MAJOR * 10 + FW_VER_MINOR));
		Slave_SwData[6] = (uint8_t)TO_YM_BYTE(FW_YEAR, FW_MONTH);
		Slave_SwData[7] = (uint8_t)(0xFFu);
	}
	else if (SW_Chk == 3U)
	{
		Slave_SwData[0] = (uint8_t)(0x26u);
		Slave_SwData[1] = (uint8_t)(0x03u);
		Slave_SwData[2] = (uint8_t)(0x7Fu);
		Slave_SwData[3] = (uint8_t)(0xB2u);
		Slave_SwData[4] = (uint8_t)(0x12u);
		Slave_SwData[5] = (uint8_t)(0xFFu);
		Slave_SwData[6] = (uint8_t)(0xFFu);
		Slave_SwData[7] = (uint8_t)(0xFFu);
	}
	else
	{
		// invalid
	}
}

/***********************************************************************************************************************
 * Function Name: Lin_TranslateRxData
 * Description  : 체크섬 통과한 새 제어 프레임 복사
 * Called By    : Lin_RxCheck
 ***********************************************************************************************************************/
static void Lin_TranslateRxData(void)
{
	if (lin_rx_chk_flag == ON)
	{
		for (uint8_t i = 0U; i < 8U; i++)
		{
			ID_chk_rxdata[i] = Slave_RxData1[i];
		}

		AmbTempSta = (unsigned int)((ID_chk_rxdata[4U] & 0xC0U) >> 6U);

		lin_rx_chk_flag = OFF;
		lin_rx_pass_flag = PASS;
	}
}

/***********************************************************************************************************************
 * Function Name: Lin_ProcessTargetCommand
 * Description  : 자기 AAF 의 목표 위치 / 진단 모드로 명령 결정, 구동 시작 요청
 * Called By    : Lin_ParseCommand
 ***********************************************************************************************************************/
static void Lin_ProcessTargetCommand(void)
{
	static unsigned int target_select = CLOSE;

	switch (ReqAAFDiagMode)
	{
	case 0x01U:
		target_select = DIAG_MODE_AUTO;
		break;
	case 0x02U:
		target_select = DIAG_MODE_OPEN;
		break;
	case 0x03U:
		target_select = DIAG_MODE_CLOSE;
		break;
	default:
		if (lin_target_position == 0x00U)
		{
			target_select = OPEN;
		}
		else if (lin_target_position == 0x64U)
		{
			target_select = CLOSE;
		}
		else if (lin_target_position == 0x7FU)
		{
			target_select = UNKOWN_POSITION;
		}
		else
		{
			/* 범위 밖 : 이전 명령 유지 */
		}
		break;
	}

	if (aaf_action_complete_chk == FLAP_STOP)
	{
		if ((target_select != AAF_Tx_Position) && (AAF_Tx_Position != UNKOWN_POSITION) && (target_select != UNKOWN_POSITION))
		{
			step_start_flag = ON;
		}
	}
	else if ((aaf_action == DIAG_MODE_AUTO) && (target_select != aaf_action))
	{
		step_start_flag = ON;
	}
	else
	{
		/* 구동 중 */
	}

	lin_aaf_command = target_select;
}

/***********************************************************************************************************************
 * Function Name: Lin_ParseCommand
 * Description  : 제어 프레임에서 자기 AAF 의 목표 위치 / 진단 모드 추출
 * Called By    : Lin_RxCheck
 ***********************************************************************************************************************/
static void Lin_ParseCommand(void)
{
	lin_target_position = (unsigned int)(ID_chk_rxdata[AAFx_Index] & 0x7FU);
	Lin_ProcessTargetCommand();

	if (AAFx_InitStatus != DURING_INITIALIZATION)
	{
		/* DATA1 : bit0~1 AAF1, bit2~3 AAF2, bit4~5 AAF3 */
		ReqAAFDiagMode = ((unsigned int)ID_chk_rxdata[0U] >> ((AAFx_Index - 1U) * 2U)) & 0x03U;

#ifdef ENABLE_TORQUE_TEST
		Lin_ParseTorqueTestMode();
		Lin_ExecuteTorqueTestMode();
#endif
	}
}

/***********************************************************************************************************************
 * Function Name: Lin_RxCheck
 * Description  : LIN 수신 데이터 처리
 * Called By    : Communication_Check
 ***********************************************************************************************************************/
void Lin_RxCheck(void)
{
	Lin_HandleReceivedResponse();

	Lin_CheckBusError();

	Lin_DiagRx();

	ReqRespAAFID = (unsigned int)((Slave_RxData1[0U] & 0xC0U) >> 6U);
	EngRunSta = (unsigned int)((Slave_RxData1[4U] & 0x30U) >> 4U);
	HevRdy = (unsigned int)((Slave_RxData1[4U] & 0x0CU) >> 2U);
	AAF_LINOut = (unsigned int)(Slave_RxData1[4U] & 0x03U);

	if (AAF_LIN_ChkSum_CHK == PASS)
	{
		Lin_TranslateRxData();

		/* 보호 모드 중에는 구동 명령 무시 */
		if ((lin_rx_pass_flag == PASS) && (protection_function == OFF))
		{
			Lin_ParseCommand();
		}
	}
}

void Lin_TxCheck(void)
{
	if (AAF_Tx_Position == CLOSE)
	{
		AAF_Tx_Position_LIN = 0x64U;
	}
	else if (AAF_Tx_Position == OPEN)
	{
		AAF_Tx_Position_LIN = 0x00U;
	}
	else
	{
		AAF_Tx_Position_LIN = 0x7FU;     /* 진단 모드, 위치 미확정 */
	}

	Slave_TxData[0U] = (uint8_t)((AAFx_Type << 7U) | AAF_Tx_Position_LIN);
	Slave_TxData[1U] = (uint8_t)((TotalNumOfAAF << 6U) | (AAFx_Index << 4U) | (AAFx_Mode << 2U) | AAFx_InitStatus);
	Slave_TxData[2U] = (uint8_t)((1U << 7U) | (AAFx_Over_Volt << 6U) | (AAFx_Low_Volt << 5U) | (AAFx_Motor_Fault << 4U) | (1U << 3U) | (AAFx_Circuit_Short << 2U) | (AAFx_Circuit_Open << 1U) | 1U);
	Slave_TxData[3U] = (uint8_t)((AAFx_Position_Status << 2U) | AAFx_ErrorStatus);
	Slave_TxData[4U] = (uint8_t)((0x1Fu << 3U) | (TotalNumOfAAFSensor));
	Slave_TxData[5U] = 0x00U;                                       /* OBD 센서 없음 */


	Slave_TxData[6U] = (uint8_t)((Lin_CalculateChecksum(Slave_TxData, 6U, Req_Alive_Tx) << 4U) | Req_Alive_Tx);
	Lin_DiagAction();
	Lin_Error_Status();

	/* 0x26 : ReqRespAAFID 가 자기 AAF 일 때만 응답 */
	if (AAFx_Index == ReqRespAAFID)
	{
		Lin_SetTxData(LIN_RESP, Slave_TxData);
	}
	else
	{
		Lin_SetNoResponse(LIN_RESP);
	}

	/* 0x3D : SW 버전 진단 요청 시에만 응답 */
	if ((SW_Chk == 1U) || (SW_Chk == 3U))
	{
		Lin_SetTxData(LIN_SLAVE_RESP, Slave_SwData);
	}
	else
	{
		Lin_SetNoResponse(LIN_SLAVE_RESP);
	}

	lin_rx_pass_flag = WAITING;
}

/***********************************************************************************************************************
 * Function Name: Lin_BusCheck
 * Description  : LIN 수신이 4초 동안 없으면 버스 비활성 판정
 * Called By    : Safety_Check
 ***********************************************************************************************************************/
void Lin_BusCheck(void)
{
	if ((G_Timer1ms.LinBusInactive >= LIN_BUS_CHK_TIME_4_SEC) && (lin_bus_inactive_flag == OFF) &&
		(antipinch_action_on == OFF))
	{
		lin_bus_inactive_flag = ON;
		sleep_step = 0U;
		aaf_step = AAF_WAITING;
	}
}

static void Lin_Error_Status(void)
{
	if ((antipinch_previous_action == OPEN) && (antipinch_action_on == ON))
	{
		AAFx_ErrorStatus = Open_ErrorStatus;
	}
	else if ((antipinch_previous_action == CLOSE) && (antipinch_action_on == ON))
	{
		AAFx_ErrorStatus = Close_ErrorStatus;
	}
	else
	{
		AAFx_ErrorStatus = No_ErrorStatus;
	}
}
