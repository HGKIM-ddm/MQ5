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
void Motor_Open2(void);
void Motor_Close(void);
void Motor_Close2(void);
void Motor_UpdateStepPosition(void);                  /* step_position ← 드라이버 스텝 카운트 */
void Motor_SetStepPosition(unsigned long long position);
void Motor_On(void);                                  /* EV Drv8889_On */
void Motor_Off(void);                                 /* EV Drv8889_Off / Off2 */
void Motor_FaultClear(void);                          /* EV Drv8889_FaultClear */

#endif /* MOTOR_SERVICE_H */
