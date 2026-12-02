/***********************************************************************************************************************
 * File        : Lin_Service.h
 * Layer       : App
 *               Service         <== HERE
 *               Driver
 *               Hal
 *               Common
 * Description : LIN 수신 / 응답 처리, 버스 감시
 ***********************************************************************************************************************/
#ifndef LIN_SERVICE_H
#define LIN_SERVICE_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Define.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
void Lin_RxCheck(void);
void Lin_TxCheck(void);
void Lin_BusCheck(void);                           /* 임시 : 4초 무통신 → lin_bus_inactive_flag */
void Lin_CheckAAF1RxData(void);
void Lin_CheckAAF2RxData(void);
void Lin_CheckAAF3RxData(void);

#endif /* LIN_SERVICE_H */
