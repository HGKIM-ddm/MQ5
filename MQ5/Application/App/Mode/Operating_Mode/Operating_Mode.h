/***********************************************************************************************************************
 * File        : Operating_Mode.h
 * Layer       : App             <== HERE
 *               Service
 *               Driver
 *               Hal
 *               Common
 * Description : 명령 위치 동작 (대기 / 구동 / 도착 확인)
 ***********************************************************************************************************************/
#ifndef OPERATING_MODE_H
#define OPERATING_MODE_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Define.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
void Operating_Mode(void);
void Torque_TestMode(void);
void Operate_SelectTxPostion(void);
unsigned int Operate_GetTargetPosition(unsigned int action);
void Init_move(void);

#endif /* OPERATING_MODE_H */
