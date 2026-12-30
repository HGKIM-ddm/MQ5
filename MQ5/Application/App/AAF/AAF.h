/***********************************************************************************************************************
 * File        : AAF.h
 * Layer       : App             <== HERE
 *               Service
 *               Driver
 *               Hal
 *               Common
 * Description : AAF 최상위 분기 (초기화 / 주기 실행 → HW / SW 로직)
 ***********************************************************************************************************************/
#ifndef AAF_H
#define AAF_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Define.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
void AAF_SetType(void);
void App_HwCheck(void);
void Hw_Reset(void);
void AAF_Init(void);
void AAF_App(void);
void App_SwLogic(void);
void Error_Check(void);
void Error_UnknownStatus(void);

#endif /* AAF_H */
