#ifndef __COMMAND_H
#define __COMMAND_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "refer.h"

/* Exported types ------------------------------------------------------------*/

extern 	__IO		uint8_t								SCAN_RX_BUFF[];
extern 	__IO		uint16_t							idxWriteScanRx;

extern __IO			MOTOR_SUPPLY					MOTOR_SUPPLY_CONFIG;
extern __IO  		uint8_t 							ACTIVATE_TELE;

/* Exported constants --------------------------------------------------------*/

/* Exported macro ------------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

/* Private defines -----------------------------------------------------------*/

#ifdef __cplusplus
}
#endif

#endif /* __COMMAND_H */
