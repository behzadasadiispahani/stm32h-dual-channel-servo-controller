#ifndef __REFER_H
#define __REFER_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>

/* Define ----------------------------------------------------------*/
#define LOG_BUF_SIZE		256
#define RX_BUF_SIZE			256
#define SCAN_RX_END			RX_BUF_SIZE - 1
#define SCAN_RX_START		0

	
/* Exported types ------------------------------------------------------------*/



/* Exported constants --------------------------------------------------------*/

/* Exported macro ------------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/
typedef enum MOTOR_SUPPLY_STATUS_t
{
	TELE_VALUES 								= 0xE1,
	
	TURN_ON_SUPPLY 							= 0xF1,
	TURN_OFF_SUPPLY 						= 0xF2,
	
	MOTOR01_START_ONE_TIME 			= 0xF3,
	MOTOR01_START_CONTINUES 		= 0xF4,
	MOTOR01_STOP 								= 0xF5,
	
	MOTOR02_START_ONE_TIME 			= 0xF6,
	MOTOR02_START_CONTINUES 		= 0xF7,
	MOTOR02_STOP 								= 0xF8,
	
	UNAVAILABLE									= 0x0F,
	
}MOTOR_SUPPLY_STATUS;

typedef struct MOTOR_SUPPLY_t
{
	float 		M1DUTY_CYCLE;			// = 0.05F;
	float 		M2DUTY_CYCLE;			// = 0.05F;
	
	//uint16_t 	FEREQUENCY;			// = 50;
	uint16_t 	M1PWM_FULL_SCALE;	// = 20000UL;
	uint16_t 	M2PWM_FULL_SCALE;	// = 20000UL;
	
	uint8_t		M1ID;
	uint8_t		M1MinDegree;
	uint8_t		M1MaxDegree;
	uint8_t		M1MaxCurrent;
	uint8_t 	M1FromDegree;
	uint8_t 	M1ToDegree;
	uint8_t 	M1NowDegree;
	uint8_t 	M1NowDegreeTemp;
	uint16_t 	M1Gyros_X_Degree;
	uint16_t 	M1Gyros_Y_Degree;
	uint16_t 	M1Gyros_Z_Degree;
	uint16_t 	M1Temperature;
	
	uint8_t		M2ID;
	uint8_t		M2MinDegree;
	uint8_t		M2MaxDegree;
	uint8_t		M2MaxCurrent;
	uint8_t 	M2FromDegree;
	uint8_t 	M2ToDegree;
	uint8_t 	M2NowDegree;
	uint8_t 	M2NowDegreeTemp;
	uint16_t 	M2Gyros_X_Degree;
	uint16_t 	M2Gyros_Y_Degree;
	uint16_t 	M2Gyros_Z_Degree;
	uint16_t  M2Temperature;
	
	MOTOR_SUPPLY_STATUS SUPPLY_STATUS;
	MOTOR_SUPPLY_STATUS MOTOR1_STATUS;
	MOTOR_SUPPLY_STATUS MOTOR2_STATUS;
	MOTOR_SUPPLY_STATUS COMMAND_STATUS;
	
}MOTOR_SUPPLY;

typedef enum ADC_STATUS_t
{
	ADC_READY_TO_CONVERT_NEXT = 0 ,
	ADC_CONVERSION_COMPLETED,
	ADC_STARTED,
	ADC_ERROR_OCCURED,
}
ADC_STAT;



/* Private defines -----------------------------------------------------------*/


/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "i2c.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"


#include "debug.h"
#include "command.h"
#include "machine.h"

//////////////////////////////////////////
extern 			__IO 		ADC_STAT             					ADC_STATUS;
extern 			__IO 		uint32_t 											adcConvertedValue;


#ifdef __cplusplus
}
#endif

#endif /* __REFER_H */

