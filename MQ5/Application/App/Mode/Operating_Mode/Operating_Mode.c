/***********************************************************************************************************************
 * File        : Operating_Mode.c
 * Layer       : App             <== HERE
 *               Service
 *               Driver
 *               Hal
 *               Common
 * Description : 명령 위치 동작 (대기 / 구동 / 도착 확인)
 ***********************************************************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Operating_Mode.h"
#include "Config.h"
#include "Motor_Service.h"
#include "Drv8889.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
/*----------------------------------------------------------------------------*/
/* Static Functions Prototype                                                 */
/*----------------------------------------------------------------------------*/
static void Operate_Waiting(void);
static void Operate_SetupAction(void);
static void Operate_Action(unsigned int action);
static void Operate_Process(void);
static void Operate_NormalProcess(void);
static void Operate_NormalAction(unsigned int direction);
static void Operate_DiagProcess(void);
static void Operate_DiagAction(unsigned int direction);
static void Operate_CheckRange(void);
static void Operate_SelectAAFxMode(void);
static void Operate_HandleStall(void);
static void Operate_CheckCondition(void);
static void Operate_Init(void);
static void Operate_Finish(void);
static void Init_StartMotor(uint8_t next_step, uint8_t dir, uint8_t is_case0);
static void Init_StallCheck(uint8_t next_step, uint8_t dir);
static void Init_Delay(uint8_t next_step);
static void Init_MoveLimitPosition(void);
static void Init_CheckLimitArrival(void);
static void InitMove_Cycle1(void);
static void InitMove_Cycle2(void);
static unsigned int Operate_GetDirection(void);
static void Operate_SetupAutoAction(void);
static uint8_t Init_CheckArrived(void);

/***********************************************************************************************************************
 * Function Name: Operate_Waiting
 * Description  : 명령 또는 Diag Auto 반복 구동 시작 대기
 * Called By    : Operating_Mode
 ***********************************************************************************************************************/
static void Operate_Waiting(void)
{
	if (lin_bus_inactive_flag == OFF)
	{
		if (step_start_flag == ON)
		{
			Operate_SetupAction();
		}
		else if (diag_mode_auto_action == ON)
		{
			Operate_SetupAutoAction();
		}
		else
		{
			// invalid
		}
	}
}

/***********************************************************************************************************************
 * Function Name: Operate_SetupAction
 * Description  : LIN 명령에 맞는 구동 준비
 * Called By    : Operate_Waiting
 ***********************************************************************************************************************/
static void Operate_SetupAction(void)
{
	if ((lin_aaf_command == OPEN) || (lin_aaf_command == CLOSE))
	{
		Operate_Action(lin_aaf_command);
	}
	else if (((lin_aaf_command == DIAG_MODE_OPEN) || (lin_aaf_command == DIAG_MODE_CLOSE)) &&
			 (AAF_Tx_Position != lin_aaf_command))
	{
		Operate_Action(lin_aaf_command);
	}
	else if (lin_aaf_command == DIAG_MODE_AUTO)
	{
		Drv8889_Wakeup();

		if (diag_mode_auto_action == OFF)
		{
			diag_mode_auto_action = ON;
			diag_mode_auto_dir = CLOSE;		/* 첫 구동은 OPEN */
		}
		Operate_SetupAutoAction();
	}
	else
	{
		// invalid
	}

	aaf_action_complete_chk = FLAP_START;
	step_start_flag = OFF;
}

/***********************************************************************************************************************
 * Function Name: Operate_Action
 * Description  : LIN 명령을 받아 모터 드라이버를 깨우고 해당 동작 모드로 설정함
 * Arguments    : action - 실행할 동작 (OPEN, CLOSE, OPEN_1ST 등)
 * Return Value : void
 ***********************************************************************************************************************/
static void Operate_Action(unsigned int action)
{
	Drv8889_Wakeup();
	G_Timer1ms.DiagAutoMode = 0U;
	G_Timer1msFlag.DiagAutoModeFlag = OFF;
	diag_mode_auto_action = OFF;

	aaf_action = action;
	aaf_step = AAF_OPERATE;
}

/***********************************************************************************************************************
 * Function Name: Operate_SetupAutoAction
 * Description  : Diag Auto 구동 준비 (이전 방향의 반대로)
 * Called By    : Operate_Waiting, Operate_SetupAction
 ***********************************************************************************************************************/
static void Operate_SetupAutoAction(void)
{
	diag_mode_auto_dir = (diag_mode_auto_dir == OPEN) ? CLOSE : OPEN;

	G_Timer1msFlag.DiagAutoModeFlag = ON;
	aaf_action = DIAG_MODE_AUTO;
	aaf_step = AAF_OPERATE;
	aaf_action_complete_chk = FLAP_START;
	step_start_flag = OFF;
}

/***********************************************************************************************************************
 * Function Name: Operate_Process
 * Description  : 구동 시작 (일반 / 진단)
 * Called By    : Operating_Mode
 ***********************************************************************************************************************/
static void Operate_Process(void)
{
	Operating_flag = 1U;

	if ((aaf_action == OPEN) || (aaf_action == CLOSE))
	{
		AAFx_Last_Command = aaf_action;
		Operate_NormalProcess();
	}
	else
	{
		Operate_DiagProcess();
	}

	aaf_action_complete_chk = FLAP_MOVING;
}

/***********************************************************************************************************************
 * Function Name: Operate_NormalProcess
 * Description  : 목표 위치가 아니면 구동 시작
 * Called By    : Operate_Process
 ***********************************************************************************************************************/
static void Operate_NormalProcess(void)
{
	if ((aaf_action == OPEN) && (step_position >= (step_position_open + limit_step_position)))
	{
		Operate_NormalAction(OPEN);
	}
	else if ((aaf_action == CLOSE) && (step_position <= (step_position_close - limit_step_position_close)))
	{
		Operate_NormalAction(CLOSE);
	}
	else
	{
		/* 이미 목표 위치 */
	}

	aaf_step = TRAVEL_RANGE_COMPLETE_CHECK;
}

/***********************************************************************************************************************
 * Function Name: Operate_NormalAction
 * Description  : 일반 모드 구동 시작
 * Called By    : Operate_NormalProcess
 ***********************************************************************************************************************/
static void Operate_NormalAction(unsigned int direction)
{
	if (direction == OPEN)
	{
		Motor_Open();
	}
	else
	{
		Motor_Close();
	}
	Motor_On();

	G_Timer1msFlag.StallCheckFlag = ON;
	G_Timer1ms.StallTime = 0U;

	flap_move = direction;
	Diag_Mode = 0U;
}

/***********************************************************************************************************************
 * Function Name: Operate_GetDirection
 * Description  : 현재 동작의 구동 방향 (OPEN / CLOSE, 구동 아님 = FLAP_STOP)
 * Called By    : Operate_DiagProcess, Operate_CheckRange
 ***********************************************************************************************************************/
static unsigned int Operate_GetDirection(void)
{
	unsigned int direction = FLAP_STOP;

	if ((aaf_action == OPEN) || (aaf_action == DIAG_MODE_OPEN))
	{
		direction = OPEN;
	}
	else if ((aaf_action == CLOSE) || (aaf_action == DIAG_MODE_CLOSE))
	{
		direction = CLOSE;
	}
	else if (aaf_action == DIAG_MODE_AUTO)
	{
		direction = diag_mode_auto_dir;
	}
	else
	{
		// invalid
	}

	return direction;
}

/***********************************************************************************************************************
 * Function Name: Operate_DiagProcess
 * Description  : 진단 모드 구동 시작
 * Called By    : Operate_Process
 ***********************************************************************************************************************/
static void Operate_DiagProcess(void)
{
	unsigned int direction = Operate_GetDirection();

	if (direction != FLAP_STOP)
	{
		Operate_DiagAction(direction);
	}
}

/***********************************************************************************************************************
 * Function Name: Operate_DiagAction
 * Description  : 진단 모드 모터 구동
 * Called By    : Operate_DiagProcess
 ***********************************************************************************************************************/
static void Operate_DiagAction(unsigned int direction)
{
	if (direction == OPEN)
	{
		Motor_Open();
	}
	else
	{
		Motor_Close();
	}
	Motor_On();

	G_Timer1msFlag.StallCheckFlag = ON;
	G_Timer1ms.StallTime = 0U;

	flap_move = direction;
	Diag_Mode = 1U;
	aaf_step = TRAVEL_RANGE_COMPLETE_CHECK;
}

/***********************************************************************************************************************
 * Function Name: Operate_CheckRange
 * Description  : 목표 위치 도달 확인, 도달 전이면 스톨 확인
 * Called By    : Operating_Mode
 ***********************************************************************************************************************/
static void Operate_CheckRange(void)
{
	unsigned int direction = Operate_GetDirection();

	Operate_SelectAAFxMode();

	if (((direction == OPEN) && (step_position <= (step_position_open + limit_step_position))) ||
		((direction == CLOSE) && (step_position >= (step_position_close - limit_step_position_close))))
	{
		AAF_Tx_Position = aaf_action;
		aaf_step = FINISHED_OPERATE;
	}
	else
	{
		Operate_HandleStall();
	}
}

/***********************************************************************************************************************
 * Function Name: Operate_SelectAAFxMode
 * Description  : LIN 응답 AAFx_Mode 갱신 (0 일반, 1 Auto, 2 Open, 3 Close)
 * Called By    : Operate_CheckRange
 ***********************************************************************************************************************/
static void Operate_SelectAAFxMode(void)
{
	if (ReqAAFDiagMode == 0U)
	{
		AAFx_Mode = 0U;
	}
	else if (aaf_action == DIAG_MODE_AUTO)
	{
		AAFx_Mode = 1U;
	}
	else if (aaf_action == DIAG_MODE_OPEN)
	{
		AAFx_Mode = 2U;
	}
	else if (aaf_action == DIAG_MODE_CLOSE)
	{
		AAFx_Mode = 3U;
	}
	else
	{
		// invalid
	}
}

/***********************************************************************************************************************
 * Function Name: Operate_HandleStall
 * Description  : 목표 도달 전 스톨 : 정지 후 끼임 방지로 전환
 * Called By    : Operate_CheckRange
 ***********************************************************************************************************************/
static void Operate_HandleStall(void)
{
	if ((motor_stall_flag == MOTOR_STALL) && (G_Timer1ms.StallCheck >= 100U))
	{
		Motor_Off();

		if ((aaf_action == DIAG_MODE_OPEN) || (aaf_action == DIAG_MODE_CLOSE) || (aaf_action == DIAG_MODE_AUTO))
		{
			AAF_Tx_Position = aaf_action;
		}

		aaf_step = CHECK_AAF_CONDITION;
		aaf_action = FLAP_STOP;
		G_Timer1msFlag.InitCheckFlag = 0U;
		G_Timer1ms.InitCheck = 0U;
	}
}

/***********************************************************************************************************************
 * Function Name: Operate_CheckCondition
 * Description  : 스톨 직전 구동 방향으로 끼임 방지 시작
 * Called By    : Operating_Mode
 ***********************************************************************************************************************/
static void Operate_CheckCondition(void)
{
	if ((flap_move == OPEN) || (flap_move == CLOSE))
	{
		antipinch_previous_action = flap_move;
		antipinch_action_on = ON;
		flap_move = FLAP_STOP;
	}

	G_Timer1ms.StallCheck = 0U;
	G_Timer1msFlag.StallCheckFlag = 0U;
}

/***********************************************************************************************************************
 * Function Name: Operate_Init
 * Description  : 시스템 초기화 시퀀스(학습 모드)를 단계별로 처리함
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
static void Operate_Init(void)
{
	switch (aaf_init_step)
	{
	case START_INITIALIZATION:
		AAFx_InitStatus = DURING_INITIALIZATION;

		if (fail_safety_flag == ON)
		{
			init_move_step = 0U;
		}

		aaf_init_step = CHECK_TRAVELRANGE;

		break;

	case CHECK_TRAVELRANGE:
		Init_move();

		if ((init_move_step == 19U) && (fail_safety_flag == OFF))
		{
			init_move_step = 0U;
			aaf_init_step = NORMAL_INITIALIZATION;
		}

		break;

	case TRAVEL_RANGE_ERROR:

		break;

	case NORMAL_INITIALIZATION:
		aaf_step = FINISHED_OPERATE;
		if ((EngRunSta == 0x01U) || (HevRdy == 0x01U))
		{
			AAFx_InitStatus = NORMAL_FINISHED_INITIALIZATION;
			if ((step_position <= (step_position_open + limit_step_position)))
			{
				AAF_Tx_Position = OPEN;
				AAFx_Position_Status = Open_Status;
			}
			else
			{
				if ((step_position >= (step_position_close - limit_step_position_close)))
				{
					AAF_Tx_Position = CLOSE;
					AAFx_Position_Status = Close_Status;
				}
			}
		}
		else
		{
			AAFx_InitStatus_Temporary = NORMAL_FINISHED_INITIALIZATION;
			if ((step_position <= (step_position_open + limit_step_position)))
			{
				AAF_Tx_Position_Temporary = OPEN;
				AAFx_Position_Status_Temporary = Open_Status;
			}
			else
			{
				if ((step_position >= (step_position_close - limit_step_position_close)))
				{
					AAF_Tx_Position_Temporary = CLOSE;
					AAFx_Position_Status_Temporary = Close_Status;
				}
			}
			if (IGN_Chk == 1U)
			{
				IGN_Chk = 2U;
			}
		}
		break;

	default:
		break;
	}
}

/***********************************************************************************************************************
 * Function Name: Operate_Finish
 * Description  : 모든 동작이 완료된 후 드라이버를 끄고 변수들을 초기화하며 대기 상태(AAF_WAITING)로 전환함
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
static void Operate_Finish(void)
{
	Motor_Off();

	if ((AAF_Tx_Position == OPEN) && (Diag_Mode == 0U))
	{
		AAFx_Position_Status = Open_Status;
	}
	else if ((AAF_Tx_Position == CLOSE) && (Diag_Mode == 0U))
	{
		AAFx_Position_Status = Close_Status;
	}
	else if ((AAF_Tx_Position == DIAG_MODE_OPEN) || (AAF_Tx_Position == DIAG_MODE_CLOSE) || (AAF_Tx_Position == DIAG_MODE_AUTO))
	{
		AAFx_Position_Status = Unknown_Status;
	}
	else
	{
		// invalid
	}

	G_Timer1ms.StallCheck = 0U;
	G_Timer1msFlag.StallCheckFlag = 0U;
	G_Timer1msFlag.InitCheckFlag = 0U;
	G_Timer1ms.InitCheck = 0U;
	G_Timer1msFlag.StallTimeFlag = 0U;
	G_Timer1ms.StallTime = 0U;
	Operating_flag = 0U;

	if (aaf_action == DIAG_MODE_AUTO)
	{
		if (G_Timer1ms.DiagAutoMode >= 5000U)
		{
			G_Timer1ms.DiagAutoMode = 0U;
			G_Timer1msFlag.DiagAutoModeFlag = 0U;

			AAF_Tx_Position = DIAG_MODE_AUTO;

			aaf_action = FLAP_STOP;
			aaf_action_complete_chk = FLAP_STOP;
			aaf_step = AAF_WAITING;
		}
	}
	else
	{
		aaf_action = FLAP_STOP;
		aaf_action_complete_chk = FLAP_STOP;
		aaf_step = AAF_WAITING;
	}
}

/***********************************************************************************************************************
 * Function Name: Operating_Mode
 * Description  : AAF 시스템의 메인 상태 머신(State Machine). 현재 단계(aaf_step)에 따라 적절한 프로세스를 호출함
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
void Operating_Mode(void)
{
	switch (aaf_step)
	{
	case AAF_WAITING:

		Operate_Waiting();

		break;

	case AAF_OPERATE:

		Operate_Process();

		break;

	case TRAVEL_RANGE_COMPLETE_CHECK:

		Operate_CheckRange();

		break;

	case CHECK_AAF_CONDITION:

		Operate_CheckCondition();

		break;

	case AAF_INITIALIZATION:


		Operate_Init();

		break;

	case FINISHED_OPERATE:

		Operate_Finish();

		break;

	default:
		break;
	}
}

void Torque_TestMode(void)
{
	torque_test_position = (ReqRespAAFID == AAFx_Index) ? lin_target_position : WAITING;

	switch (torque_test_position)
	{
	case 0x7F: // STOP
		Motor_Off();
		break;
	case 0x00: // CLOSE
		Motor_Close();
		Motor_On();
		break;
	case 0x64: // OPEN
		Motor_Open();
		Motor_On();
		break;
	default:
		break;
	}
}

/***********************************************************************************************************************
 * Function Name: Init_StartMotor
 * Description  : Start the motor drive, initialize the relevant variables and move on to the next step
 * Called By    : Process_init_step_0_to_9
 * Arguments    : next_step - Next Case
 * dir       - Motor Drive Direction (OPEN / CLOSE)
 * is_case0  - first entry (Case 0) or not (TRUE: Perform additional initialization / FALSE: not)
 * Return Value : void
 ***********************************************************************************************************************/
static void Init_StartMotor(uint8_t next_step, uint8_t dir, uint8_t is_case0)
{
    if (dir == OPEN)
        Motor_Open();
    else
        Motor_Close();

    Motor_On();

    // (Case 0, 6, 9)
    motor_stall_flag = MOTOR_NORMAL;
    G_Timer1ms.StallTime = 0U;
    G_Timer1ms.Spi = 0U;
    AAF_Tx_Position = UNKOWN_POSITION;
    AAFx_Position_Status = Unknown_Status;
    antipinch_previous_action = INITIALIZATION;
    G_Timer1ms.InitCheck = 0U;
    G_Timer1msFlag.InitCheckFlag = 1U;

    // (Case 0)
    if (is_case0 == TRUE)
    {
        Motor_SetStepPosition(REFERENCE_POSITION);
    }

    init_move_step = next_step;
}

/***********************************************************************************************************************
 * Function Name: Init_StallCheck
 * Description  : 스톨 또는 시간 초과 시 정지, 끝 위치 기록
 * Called By    : InitMove_Cycle1, InitMove_Cycle2
 ***********************************************************************************************************************/
static void Init_StallCheck(uint8_t next_step, uint8_t dir)
{
    if ((motor_stall_flag == MOTOR_STALL) || (G_Timer1ms.InitCheck >= STEP_POSITION_MAXIMUM_Time))
    {
        Motor_Off();

        if (dir == CLOSE)
        {
            step_position_close = step_position;
        }
        else
        {
            step_position_open = step_position;
        }

        G_Timer1msFlag.InitFailCheckFlag = 0U;
        G_Timer1ms.InitFailCheck = 0U;
        init_move_step = next_step;
    }
}

/***********************************************************************************************************************
 * Function Name: Init_Delay
 * Description  : Wait 100 ms and move to the next step (Step 5, 8, 11 common)
 * Called By    : Process_init_step_0_to_9, Process_init_step_10_to_15
 * Arguments    : next_step - next case
 * Return Value : void
 ***********************************************************************************************************************/
static void Init_Delay(uint8_t next_step)
{
    G_Timer1msFlag.InitMoveFlag = 1U;

    if (G_Timer1ms.InitMove >= 100U)
    {
        G_Timer1msFlag.InitMoveFlag = 0U;
        G_Timer1ms.InitMove = 0U;
        init_move_step = next_step;

        G_Timer1msFlag.InitCheckFlag = 0U;
        G_Timer1ms.InitCheck = 0U;
    }
}

/***********************************************************************************************************************
 * Function Name: Init_MoveLimitPosition
 * Description  : 끝 위치에서 안쪽으로 이동 (외장형 : OPEN 끝 → CLOSE 방향, 내장형 : CLOSE 끝 → OPEN 방향)
 * Called By    : InitMove_Cycle2
 ***********************************************************************************************************************/
static void Init_MoveLimitPosition(void)
{
    uint8_t need_move;

    if (CONFIG_AAF_TYPE == EXTERNAL_TYPE)
    {
        need_move = (step_position <= (step_position_open + limit_step_position)) ? 1U : 0U;
    }
    else
    {
        need_move = (step_position >= (step_position_close - limit_step_position_close)) ? 1U : 0U;
    }

    if (need_move == 1U)
    {
        if (CONFIG_AAF_TYPE == EXTERNAL_TYPE)
        {
            Motor_Close();
        }
        else
        {
            Motor_Open();
        }
        Motor_On();
        motor_stall_flag = MOTOR_NORMAL;
        G_Timer1ms.StallTime = 0U;
        G_Timer1ms.Spi = 0U;
    }

    init_move_step = 14U;
}

/***********************************************************************************************************************
 * Function Name: Init_CheckArrived
 * Description  : 안쪽 위치 도달 시 1 반환
 * Called By    : Init_CheckLimitArrival
 ***********************************************************************************************************************/
static uint8_t Init_CheckArrived(void)
{
    uint8_t arrived;

    if (CONFIG_AAF_TYPE == EXTERNAL_TYPE)
    {
        arrived = (step_position >= (step_position_open + limit_step_position)) ? 1U : 0U;
    }
    else
    {
        arrived = (step_position <= (step_position_close - limit_step_position_close)) ? 1U : 0U;
    }

    return arrived;
}

/***********************************************************************************************************************
 * Function Name: Init_CheckLimitArrival
 * Description  : 이동 범위 / 스톨 확인, 안쪽 위치 도달 시 초기화 마무리
 * Called By    : InitMove_Cycle2
 ***********************************************************************************************************************/
static void Init_CheckLimitArrival(void)
{
    unsigned int range = step_position_close - step_position_open;

    if (((motor_stall_flag == MOTOR_STALL) ||
         (range <= STEP_POSITION_MINIMUM_RANGE) ||
         (range >= STEP_POSITION_MAXIMUM_RANGE)) &&
        (stall_test_mode == 0U))
    {
        Motor_Off();
        G_Timer1msFlag.InitFailCheckFlag = 0U;
        G_Timer1ms.InitFailCheck = 0U;

        if (fail_safety_step == 0U)
        {
            fail_safety_flag = ON;
        }
        else if (fail_safety_step == 4U)
        {
            fail_safety_step = 5U;
        }
        else if (fail_safety_step == 9U)
        {
            fail_safety_step = 10U;
        }
        else
        {
            // invalid
        }
    }
    else if (Init_CheckArrived() == 1U)
    {
        Motor_Off();
        G_Timer1msFlag.InitFailCheckFlag = 0U;
        G_Timer1ms.InitFailCheck = 0U;
        init_move_step = 15U;
    }
    else
    {
        G_Timer1msFlag.InitFailCheckFlag = 1U;

        if (G_Timer1ms.InitFailCheck >= 5000U)
        {
            init_move_step = 0U;
            G_Timer1msFlag.InitFailCheckFlag = 0U;
            G_Timer1ms.InitFailCheck = 0U;
        }
    }
}

/***********************************************************************************************************************
 * Function Name: InitMove_Cycle1
 * Description  : case 0 ~ 9
 * Called By    : Init_move
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
static void InitMove_Cycle1(void)
{
    uint8_t dir_first, dir_second;
    if (CONFIG_AAF_TYPE == EXTERNAL_TYPE)
    {
        dir_first = OPEN; // 외장형: OPEN 먼저
        dir_second = CLOSE;
    }
    else
    {
        dir_first = CLOSE; // 내장형: CLOSE 먼저
        dir_second = OPEN;
    }

    switch (init_move_step)
    {
    case 0:
        Init_StartMotor(4U, dir_first, TRUE);
        break;
    case 4:
        Init_StallCheck(5U, dir_first); // dir_first stall → 해당 방향 위치 기록
        break;
    case 5:
        Init_Delay(6U);
        break;
    case 6:
        Init_StartMotor(7U, dir_second, FALSE);
        break;
    case 7:
        Init_StallCheck(8U, dir_second);
        break;
    case 8:
        Init_Delay(9U);
        break;
    case 9:
        Init_StartMotor(10U, dir_first, FALSE); // 다시 첫 방향
        break;
    default:
        break;
    }
}

/***********************************************************************************************************************
 * Function Name: InitMove_Cycle2
 * Description  : case 10 ~ 15
 * Called By    : Init_move
 * Arguments    : void
 * Return Value : void
 ***********************************************************************************************************************/
static void InitMove_Cycle2(void)
{
    switch (init_move_step)
    {
    case 10:
        Init_StallCheck(11U, (CONFIG_AAF_TYPE == EXTERNAL_TYPE) ? OPEN : CLOSE);
        break;
    case 11:
        Init_Delay(12U);
        break;
    case 12:
        limit_step_position = (step_position_close - step_position_open) * AAF_ERROR_ANGLE / AAF_FULL_ANGLE;
        limit_step_position_close = (step_position_close - step_position_open) * AAF_ERROR_ANGLE_CLOSE / AAF_FULL_ANGLE;
        init_move_step = 13U;
        break;
    case 13:
        Init_MoveLimitPosition();
        break;
    case 14:
        Init_CheckLimitArrival();
        break;
    case 15:
        G_Timer1msFlag.InitMoveFlag = 1U;
        if (G_Timer1ms.InitMove >= 500U)
        {
            G_Timer1msFlag.InitMoveFlag = 0U;
            G_Timer1ms.InitMove = 0U;
            evrdy_on_flag = ON;
            motor_Short_chk_count = 0U;
            motor_Open_chk_count = 0U;
            Freeze_Hold_Mode_Count = 0U;
            Init_Fail_Chk = 0U;
            init_move_step = 19U;
            if (AAFx_Type == INTERNAL_TYPE)
            {
                AAFx_Last_Command = CLOSE;
            }
            else
            {
                AAFx_Last_Command = OPEN;
            }
        }
        break;
    default:
        break;
    }
}

void Init_move(void)
{
    if (init_move_step < 10U)
    {
        InitMove_Cycle1();
    }
    else
    {
        InitMove_Cycle2();
    }
}
