/***********************************************************************************************************************
 * File        : Motor_Service.h
 * Layer       : App
 *               Service         <== HERE
 *               Driver
 *               Hal
 *               Common
 * Description : 열림 / 닫힘 → 모터 방향 (RH / LH)
 ***********************************************************************************************************************/
#ifndef MOTOR_SERVICE_H
#define MOTOR_SERVICE_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Define.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
void App_MotorAction(void);
void Motor_Open(void);
void Motor_Close(void);
void Motor_UpdateStepPosition(void);
void Motor_SetStepPosition(unsigned long long position);
void Motor_On(void);
void Motor_Off(void);
void Motor_FaultClear(void);

#endif /* MOTOR_SERVICE_H */
