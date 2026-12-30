/***********************************************************************************************************************
 * File        : Config.c
 * Layer       : App
 *               Service
 *               Driver
 *               Hal
 *               Common          <== HERE
 * Description : 전역 변수 / 타이머 정의
 ***********************************************************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Config.h"

/* 2.1 Communication Buffers (LIN / SPI) */
uint8_t Slave_RxData1[8]; /*reception data store array*/
uint8_t Slave_TxData[8] = {
	0,
}; /*Transmission data store array*/
uint8_t ID_chk_rxdata[8] = {
	0,
};
uint8_t w_buff[24] = {
	0,
};
uint32_t r_buff[8] = {
	0,
};

uint8_t Slave_SwData[8] = {
	0,
}; /* Transmission data store array  */

uint8_t Slave_RxSwData1[8] = {
	0,
};

uint16_t rx_16bit_spi[11] = {
	0,
};

/* 2.2 Motor Control Variables */
unsigned int motor_start = OFF;
unsigned int motor_wait_chk = 0;
unsigned long long step_position = 0;
unsigned int dir_state = 0;
unsigned int init_move_step = 0;
unsigned int AAF_OpenLoad = 0;
unsigned int TRQ_COUNT = 255;
unsigned int motor_stall_flag = 0;
unsigned int motor_cw_stall_value = 0;
unsigned int motor_ccw_stall_value = 0;
unsigned int step_start_flag = 0;

/* 2.3 AAF Application Variables */
unsigned int aaf_step = 0;
unsigned int aaf_action = 0;
unsigned int aaf_init_step = 0;
unsigned int aaf_action_complete_chk = 0;
unsigned int flap_move = FLAP_STOP;
unsigned int step_position_open = 0;
unsigned int step_position_close = 0;
unsigned int limit_step_position = 0;
unsigned int limit_step_position_close = 0;
unsigned int protection_function = 0;
unsigned int protection_Mode_step = 0;
unsigned int LIMP_function = 0;
unsigned int AAF_location_type = 0;
unsigned int AAF_OverCurrent = 0;
unsigned int AAF_LINOut = 0;
unsigned int AAFx_Type = 0;
unsigned int AAFx_InitStatus = 0;
unsigned int AAFx_Index = 0;
unsigned int TotalNumOfAAF = 0;
unsigned int AAFx_Circuit_Open = 0;
unsigned int AAFx_Circuit_Short = 0;
unsigned int AAFx_Motor_Fault = 0;
unsigned int AAFx_Low_Volt = 0;
unsigned int AAFx_Over_Volt = 0;

unsigned int AAF_Tx_Position = 0;
unsigned int AAF_Tx_Position_LIN = 0;
volatile unsigned int AAF_Maximum_Torque_Test_Mode = 0;
unsigned int torque_test_position = 0;

unsigned int lin_target_position = 0;     /* 자기 AAF 목표 위치 (0x00 Open, 0x64 Close, 0x7F 초기값) */
unsigned int ReqRespAAFID = 0;
unsigned int ReqAAFDiagMode = 0;          /* 자기 AAF 진단 모드 (0 일반, 1 Auto, 2 Open, 3 Close) */
unsigned int EngRunSta = 0;
unsigned int HevRdy = 0;
unsigned int AAFx_Mode = 0;

unsigned int AAFx_Position_Status = 0;
unsigned int AAFx_ErrorStatus = 0;
unsigned int TotalNumOfAAFSensor = 0;
unsigned int Req_Alive_Tx = 0;
unsigned int AmbTempSta = 0U;

/* 2.4 Communication Flags & Status */
unsigned int lin_aaf_command = 0;
unsigned int lin_rx_pass_flag = 0;
unsigned int lin_rx_chk_flag = 0;
unsigned int AAF_LIN_ChkSum_CHK = 0;
unsigned int spi_action_step = 0;
char ret = 0;
unsigned int lin_bus_inactive_flag = 0;
unsigned int sleep_step = 0;

/* 2.5 ADC & Power Variables */
uint16_t bat_adc = 0;
unsigned int adc_chk[10] = {
	0,
};
unsigned int adc_sum = 0;
unsigned int adc_avr = 0;
unsigned int adc_chk_ok_flag = 0;
unsigned int adc_chk_ready = 0;

unsigned int voltage_status_spi = 0;
unsigned int voltage_status_change = 0;
unsigned int voltage_status_change_complete = 0;
unsigned int voltage_chk_delay_complete = 0;
unsigned int Under_Voltage_Deceted = 0U;
unsigned int Over_Voltage_Deceted = 0U;
unsigned int First_Powerchk = 0U;

/* 2.6 Fault & Diagnosis */
unsigned int fail_safety_flag = 0;
unsigned int fail_safety_step = 0;
unsigned int stall_count = STALL_CNT_DEFAULT;
unsigned int stall_test_mode = 0;
unsigned int Sleep_Stall = 0U;
unsigned int evrdy_on_flag = 0;
unsigned int diag_mode_auto_dir = 0;
unsigned int diag_mode_auto_action = 0;
unsigned int fdl_fail = 0;
unsigned int AliveError_Count = 0;
unsigned int CheckSumError_Count = 0;
unsigned int LIMP_HOME_step = 0;
uint8_t DTC_Status = 0;
unsigned int power_chk = 0U;
unsigned int Diag_Mode = 0U;
unsigned int Short_Detected = 0U;
unsigned int Open_Detected = 0U;
unsigned int Short_fault_check = 0U;
unsigned int Open_fault_check = 0U;
unsigned int motor_Short_chk_count = 0U;
unsigned int motor_Open_chk_count = 0U;
unsigned int Freeze_Hold_Mode = 0U;
unsigned int Freeze_Hold_Mode_Recognition_Chk = 0U;
unsigned int Freeze_Hold_Mode_Count = 0U;
unsigned int Init_Fail_Chk = 0U;

/* 2.7 Antipinch */
unsigned int antipinch_step = 0;
unsigned int antipinch_previous_action = INITIALIZATION;
unsigned int antipinch_action_on = 0;

/* 2.8 Flash Memory Variables (Shadow RAM) */
unsigned int close_memory_write = 0; // close step
unsigned int close_memory_read = 0;
unsigned int open_memory_write = 0; // open step
unsigned int open_memory_read = 0;
unsigned int now_step_memory_write = 0; // now step
unsigned int now_step_memory_read = 0;
unsigned int position_memory_write = 0; // AAFx_Position
unsigned int position_memory_read = 0;
unsigned int Initial_memory_write = 0; // evrdy flag
unsigned int Initial_memory_read = 0;
unsigned int position_Initial_combined_read = 0; // AAFx_Position+evrdy flag
unsigned int limit_memory_write = 0;			 // limit step(5%)
unsigned int limit_memory_read = 0;
unsigned int position_status_memory_write = 0; // AAFx_Position_Status
unsigned int position_status_memory_read = 0;
unsigned int AAFx_InitStatus_memory_write = 0; // AAFx_InitStatus
unsigned int AAFx_InitStatus_memory_read = 0;
unsigned int position_Initstatus_combined_read = 0; // AAFx_Position_Status+AAFx_InitStatus
unsigned int DTC_memory_write = 0;					// DTC
unsigned int DTC_memory_read = 0;
unsigned int power_chk_memory_write = 0; // power chk
unsigned int power_chk_memory_read = 0;
unsigned int First_Powerchk_memory_write = 0U;
unsigned int First_Powerchk_memory_read = 0U;

/* 2.9 Timers */

/* 1ms Timer Group */
Global_Timer1msType G_Timer1ms = {0};
Global_Timer1msFlagType G_Timer1msFlag = {0};

unsigned int step_check_flag = 0;
unsigned int IGN_Chk = 0U;
unsigned int IGN_Chk_On = 0U;
unsigned int SW_Chk = 0U;
unsigned int Operating_flag = 0U;

unsigned int AAF_Init_Flag = 0U;
unsigned int AAF_Init_Flag_tog = 0U;
unsigned int Re_Init_check = 0U;
unsigned int Re_Init_check_flag = 0U;
unsigned int Re_Init_check_prev = 0U;
volatile unsigned int AAF_Flap_Fixation_Test_Mode = 0U;
volatile unsigned int AAF_Flap_Fixation_Test_Mode_tog = 0U;
volatile unsigned int AAF_Maximum_Torque_Test_Mode_tog = 0U;

unsigned int AAF_Tx_Position_Temporary = 0U;
unsigned int AAFx_Position_Status_Temporary = 0U;
unsigned int AAFx_InitStatus_Temporary = 0U;
unsigned int AAFx_Last_Command = 0U;
unsigned int LIN_Recover = 0U;
unsigned int Power_Reset_Flag = 0U;
unsigned int Fail_Safety_Reset_Flag = 0U;
unsigned int MotorResetCheckFlag = 0U;
unsigned int Adc_Recovery_Detected = 0U;
