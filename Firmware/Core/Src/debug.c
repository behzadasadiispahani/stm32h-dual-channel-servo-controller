
#include "debug.h"

uint8_t dbg_buf [128] = {0};

uint16_t dbg_idx = 7;
int16_t dbg_len = 0;

void Debug_Blinking(uint16_t counter)
{	
	const uint8_t T = 50;
	uint8_t dbg_idx = counter;
	while(dbg_idx --)
	{
		HAL_Delay(T);
		HAL_GPIO_WritePin(GPO_LED1_GPIO_Port, GPO_LED1_Pin,GPIO_PIN_SET);
		HAL_Delay(T);
		HAL_GPIO_WritePin(GPO_LED1_GPIO_Port, GPO_LED1_Pin,GPIO_PIN_RESET);
		HAL_Delay(T);
		HAL_GPIO_WritePin(GPO_LED1_GPIO_Port, GPO_LED1_Pin,GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPO_LED2_GPIO_Port, GPO_LED2_Pin,GPIO_PIN_SET);
		HAL_Delay(T);
		HAL_GPIO_WritePin(GPO_LED2_GPIO_Port, GPO_LED2_Pin,GPIO_PIN_RESET);
		HAL_Delay(T);
		HAL_GPIO_WritePin(GPO_LED2_GPIO_Port, GPO_LED2_Pin,GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPO_LED3_GPIO_Port, GPO_LED3_Pin,GPIO_PIN_SET);
		HAL_Delay(T);
		HAL_GPIO_WritePin(GPO_LED3_GPIO_Port, GPO_LED3_Pin,GPIO_PIN_RESET);
		HAL_Delay(T);
		HAL_GPIO_WritePin(GPO_LED3_GPIO_Port, GPO_LED3_Pin,GPIO_PIN_SET);
	}
	return;
}	

void Debug_Introduce(void)
{
	while(dbg_idx --)
	{
		memset((void*)dbg_buf,0,dbg_len);
		dbg_len = 0;
		switch(dbg_idx)
		{
			case 6: dbg_len = sprintf((void*)dbg_buf,"\r\n************************************************\r\n"); break;
			case 5: dbg_len = sprintf((void*)dbg_buf,"\t  RIGHT By BEHZAD 2025  \r\n"); break;
			case 4: dbg_len = sprintf((void*)dbg_buf,"\t  Servo Adjuster Device  \r\n"); break;
			case 3: dbg_len = sprintf((void*)dbg_buf,"\t  To Test and Monitoring Servo Motors  \r\n"); break;
			case 2: dbg_len = sprintf((void*)dbg_buf,"\t  Default Baudrate is 115200  \r\n"); break;
			case 1: dbg_len = sprintf((void*)dbg_buf,"************************************************\r\n"); break;
		}
		
		HAL_UART_Transmit(&huart3,dbg_buf,dbg_len,50);
		HAL_Delay(50);
	}
	return;
}

