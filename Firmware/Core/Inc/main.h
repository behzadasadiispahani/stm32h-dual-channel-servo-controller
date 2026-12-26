/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32h7xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "refer.h"
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
extern 		__IO 			ADC_STAT 									ADC_STATUS;
extern 		__IO 			uint32_t 									adcConvertedValue;
extern 		__IO		float 											Current;
extern 		__IO		float 											Voltage;
extern 		__IO		float 											VBAT;



/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

void MeasuringVoltAmps(void);

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define GPO_LED1_Pin GPIO_PIN_4
#define GPO_LED1_GPIO_Port GPIOE
#define GPO_LED2_Pin GPIO_PIN_5
#define GPO_LED2_GPIO_Port GPIOE
#define GPO_LED3_Pin GPIO_PIN_6
#define GPO_LED3_GPIO_Port GPIOE
#define PWM_OUT_CH0_Pin GPIO_PIN_5
#define PWM_OUT_CH0_GPIO_Port GPIOA
#define PWM_OUT_CH7_Pin GPIO_PIN_1
#define PWM_OUT_CH7_GPIO_Port GPIOB
#define MCU_V32_EN_Pin GPIO_PIN_2
#define MCU_V32_EN_GPIO_Port GPIOB
#define GPI_AutoMode_Pin GPIO_PIN_14
#define GPI_AutoMode_GPIO_Port GPIOE
#define GPI_Mode2_Pin GPIO_PIN_15
#define GPI_Mode2_GPIO_Port GPIOE
#define RS232U3Tx_Pin GPIO_PIN_8
#define RS232U3Tx_GPIO_Port GPIOD
#define RS232U3Rx_Pin GPIO_PIN_9
#define RS232U3Rx_GPIO_Port GPIOD
#define Magnet_I2C1_SDA_Pin GPIO_PIN_7
#define Magnet_I2C1_SDA_GPIO_Port GPIOB
#define Magnet_I2C1_SCL_Pin GPIO_PIN_8
#define Magnet_I2C1_SCL_GPIO_Port GPIOB
#define I2C1_ADD_Pin GPIO_PIN_9
#define I2C1_ADD_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
