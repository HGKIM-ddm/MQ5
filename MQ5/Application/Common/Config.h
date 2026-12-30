/***********************************************************************************************************************
 * File        : Config.h
 * Layer       : App
 *               Service
 *               Driver
 *               Hal
 *               Common          <== HERE
 * Description : 전역 변수 / 타이머 선언
 ***********************************************************************************************************************/
#ifndef CONFIG_H
#define CONFIG_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include <stdint.h>
#include "Define.h"
#include "Define_Tune.h"

/*******************************************************************************
 * Global Variable Extern Declarations
 ******************************************************************************/
/* 2.1 Communication Buffers (LIN / SPI) */
extern uint8_t Slave_RxData1[8];
extern uint8_t Slave_TxData[8];
extern uint8_t ID_chk_rxdata[8];
extern uint8_t w_buff[24]; // Only SX3k [30]
extern uint32_t r_buff[8]; // Only SX3k [8]
extern uint8_t Slave_SwData[8];
extern uint8_t Slave_RxSwData1[8];

extern uint16_t rx_16bit_spi[11];

/* 2.2 Motor Control Variables */
extern unsigned int motor_start;
extern unsigned int motor_wait_chk;
extern unsigned long long step_position;
extern unsigned int dir_state;
extern unsigned int init_move_step;
extern unsigned int AAF_OpenLoad;
extern unsigned int TRQ_COUNT;
extern unsigned int motor_stall_flag;
extern unsigned int motor_cw_stall_value;
extern unsigned int motor_ccw_stall_value;
extern unsigned int step_start_flag;

/* 2.3 AAF Application Variables */
extern unsigned int aaf_step;
extern unsigned int aaf_action;
extern unsigned int aaf_init_step;
extern unsigned int aaf_action_complete_chk;
extern unsigned int flap_move;
extern unsigned int step_position_open;
extern unsigned int step_position_close;
extern unsigned int limit_step_position;
extern unsigned int limit_step_position_close;
extern unsigned int protection_function;
extern unsigned int protection_Mode_step;
extern unsigned int LIMP_function;
extern unsigned int AAF_location_type;
extern unsigned int AAF_OverCurrent;
extern unsigned int AAF_LINOut;
extern unsigned int AAFx_Type;
extern unsigned int AAFx_InitStatus;
extern unsigned int AAFx_Index;
extern unsigned int TotalNumOfAAF;
extern unsigned int AAFx_Circuit_Open;
extern unsigned int AAFx_Circuit_Short;
extern unsigned int AAFx_Motor_Fault;
extern unsigned int AAFx_Low_Volt;
extern unsigned int AAFx_Over_Volt;

extern unsigned int AAF_Tx_Position;
extern unsigned int AAF_Tx_Position_LIN;
extern volatile unsigned int AAF_Maximum_Torque_Test_Mode;
extern unsigned int torque_test_position;

extern unsigned int lin_target_position;
extern unsigned int ReqRespAAFID;
extern unsigned int ReqAAFDiagMode;
extern unsigned int EngRunSta;
extern unsigned int HevRdy;
extern unsigned int AAFx_Mode;

extern unsigned int AAFx_Position_Status;
extern unsigned int AAFx_ErrorStatus;
extern unsigned int TotalNumOfAAFSensor;
extern unsigned int Req_Alive_Tx;
extern unsigned int AmbTempSta;

/* 2.4 Communication Flags & Status */
extern unsigned int lin_aaf_command;
extern unsigned int lin_rx_pass_flag;
extern unsigned int lin_rx_chk_flag;
extern unsigned int AAF_LIN_ChkSum_CHK;
extern unsigned int spi_action_step;
extern char ret;
extern unsigned int lin_bus_inactive_flag;
extern unsigned int sleep_step;

/* 2.5 ADC & Power Variables */
extern uint16_t bat_adc;
extern unsigned int adc_chk[10];
extern unsigned int adc_sum;
extern unsigned int adc_avr;
extern unsigned int adc_chk_ok_flag;
extern unsigned int adc_chk_ready;

extern unsigned int voltage_status_spi;
extern unsigned int voltage_status_change;
extern unsigned int voltage_status_change_complete;
extern unsigned int voltage_chk_delay_complete;
extern unsigned int Under_Voltage_Deceted;
extern unsigned int Over_Voltage_Deceted;
extern unsigned int First_Powerchk;

/* 2.6 Fault & Diagnosis */
extern unsigned int fail_safety_flag;
extern unsigned int fail_safety_step;
extern unsigned int stall_count;
extern unsigned int stall_test_mode;
extern unsigned int Sleep_Stall;
extern unsigned int evrdy_on_flag;
extern unsigned int diag_mode_auto_dir;
extern unsigned int diag_mode_auto_action;
extern unsigned int fdl_fail;
extern unsigned int AliveError_Count;
extern unsigned int CheckSumError_Count;
extern unsigned int LIMP_HOME_step;
extern uint8_t DTC_Status;
extern unsigned int power_chk;
extern unsigned int Diag_Mode;
extern unsigned int Short_Detected;
extern unsigned int Open_Detected;
extern unsigned int Short_fault_check;
extern unsigned int Open_fault_check;
extern unsigned int motor_Short_chk_count;
extern unsigned int motor_Open_chk_count;
extern unsigned int Freeze_Hold_Mode;
extern unsigned int Freeze_Hold_Mode_Recognition_Chk;
extern unsigned int Freeze_Hold_Mode_Count;
extern unsigned int Init_Fail_Chk;

/* 2.7 Antipinch */
extern unsigned int antipinch_step;
extern unsigned int antipinch_previous_action;
extern unsigned int antipinch_action_on;

/* 2.8 Flash Memory Variables (Shadow RAM) */
extern unsigned int close_memory_write;
extern unsigned int close_memory_read;
extern unsigned int open_memory_write;
extern unsigned int open_memory_read;
extern unsigned int now_step_memory_write;
extern unsigned int now_step_memory_read;
extern unsigned int position_memory_write;
extern unsigned int position_memory_read;
extern unsigned int Initial_memory_write;
extern unsigned int Initial_memory_read;
extern unsigned int position_Initial_combined_read;
extern unsigned int limit_memory_write;
extern unsigned int limit_memory_read;
extern unsigned int position_status_memory_write;
extern unsigned int position_status_memory_read;
extern unsigned int AAFx_InitStatus_memory_write;
extern unsigned int AAFx_InitStatus_memory_read;
extern unsigned int position_Initstatus_combined_read;
extern unsigned int DTC_memory_write;
extern unsigned int DTC_memory_read;
extern unsigned int power_chk_memory_write;
extern unsigned int power_chk_memory_read;
extern unsigned int First_Powerchk_memory_write;
extern unsigned int First_Powerchk_memory_read;
/* 2.9 Timers */

/* Global 1ms Timer Group */
typedef struct
{
    unsigned int InitMove;
    unsigned int AdcCheck;
    unsigned int Spi;
    unsigned int InitCheck;
    unsigned int StallCheck;
    unsigned int ProtectionMode;
    unsigned int StallTime;
    unsigned int MotorDelay;
    unsigned int VoltCheckDelay;
    unsigned int DiagAutoMode;
    unsigned int VoltStatChangeDelay;
    unsigned int InitFailCheck;
    unsigned int LinSleepMode;
    unsigned int AntipinchCheck;
    unsigned int FdlErrorCheck;
    unsigned int ProtectionCheck;
    unsigned int MotorStepCheck;
    unsigned int MotorShortCheck;
    unsigned int MotorOpenCheck;
    unsigned int ShortWindow;
    unsigned int OpenWindow;
    unsigned int IgnCheck;
    unsigned int AdcRecoveryCheck;
    unsigned int LinBusInactive;
    unsigned int Adc1sCheck;
    unsigned int Timer3minute;
    unsigned int Timer3minuteSec;
    unsigned int LinSleepStall;
    unsigned int IGNOffCheck;
    unsigned int Freeze_Hold_ModeChk;
    unsigned int PowerResetCheck;
    unsigned int LINResetCheck;
} Global_Timer1msType;

typedef struct
{
    unsigned int InitMoveFlag;
    unsigned int AdcCheckFlag;
    unsigned int SpiFlag;
    unsigned int InitCheckFlag;
    unsigned int StallCheckFlag;
    unsigned int ProtectionModeFlag;
    unsigned int StallTimeFlag;
    unsigned int MotorDelayFlag;
    unsigned int VoltCheckDelayFlag;
    unsigned int DiagAutoModeFlag;
    unsigned int VoltStatChangeDelayFlag;
    unsigned int InitFailCheckFlag;
    unsigned int LinSleepModeFlag;
    unsigned int AntipinchCheckFlag;
    unsigned int FdlErrorCheckFlag;
    unsigned int ProtectionCheckFlag;
    unsigned int MotorStepCheckFlag;
    unsigned int MotorShortCheckFlag;
    unsigned int MotorOpenCheckFlag;
    unsigned int ShortWindowFlag;
    unsigned int OpenWindowFlag;
    unsigned int IgnCheckFlag;
    unsigned int AdcRecoveryCheckFlag;
    unsigned int Adc1sCheckFlag;
    unsigned int Timer3minuteFlag;
    unsigned int LinSleepStallFlag;
    unsigned int IGNOffCheckFlag;
    unsigned int Freeze_Hold_ModeChkFlag;
    unsigned int PowerResetCheckFlag;
    unsigned int LINResetCheckFlag;
} Global_Timer1msFlagType;

extern Global_Timer1msType G_Timer1ms;
extern Global_Timer1msFlagType G_Timer1msFlag;

extern unsigned int step_check_flag;
extern unsigned int IGN_Chk;
extern unsigned int IGN_Chk_On;
extern unsigned int SW_Chk;
extern unsigned int Operating_flag;

extern unsigned int AAF_Init_Flag;
extern unsigned int AAF_Init_Flag_tog;
extern unsigned int Re_Init_check;
extern unsigned int Re_Init_check_flag;
extern unsigned int Re_Init_check_prev;
extern volatile unsigned int AAF_Flap_Fixation_Test_Mode;
extern volatile unsigned int AAF_Flap_Fixation_Test_Mode_tog;
extern volatile unsigned int AAF_Maximum_Torque_Test_Mode_tog;

extern unsigned int AAF_Tx_Position_Temporary;
extern unsigned int AAFx_Position_Status_Temporary;
extern unsigned int AAFx_InitStatus_Temporary;
extern unsigned int AAFx_Last_Command;
extern unsigned int LIN_Recover;
extern unsigned int Power_Reset_Flag;
extern unsigned int Fail_Safety_Reset_Flag;
extern unsigned int MotorResetCheckFlag;
extern unsigned int Adc_Recovery_Detected;

#endif /* CONFIG_H */
