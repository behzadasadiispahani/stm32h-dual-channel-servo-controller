

#include "machine.h"

				uint8_t 			buf [LOG_BUF_SIZE] 	= {0};
static 	uint8_t 			Motor1Flag 					= 0x00;
static 	uint8_t 			Motor2Flag 					= 0x00;
	

void MACHINE_SendTelemetries (void)
{
	//mchlen = sprintf((void*)buf,"---- %u,--SERVO 1 %s,--DC %f\r\n", HAL_GetTick(), "STARTED", SERVO1_CONFIG.DUTY_CYCLE);
	//HAL_UART_Transmit(&huart3,buf,mchlen,100);
	float tmpF = 0; 
	//////// //////// RESPONSE //////// ////////
	buf[0x00] = 0xAF;
	buf[0x01] = 0xBF;

	buf[0x03] = TELE_VALUES;
	tmpF = VBAT;
	buf[0x04] = ((uint8_t) (tmpF * 1000)) >> 0;
	buf[0x05] = ((uint16_t)(tmpF * 1000) >> 8);
	tmpF = Voltage;
	buf[0x06] = ((uint8_t) (tmpF * 1000)) >> 0;
	buf[0x07] = ((uint16_t)(tmpF * 1000) >> 8);
	tmpF = Current;
	buf[0x08] = ((uint8_t) (tmpF * 1000)) >> 0;
	buf[0x09] = ((uint16_t)(tmpF * 1000) >> 8);
	
	buf[0x0A] = MOTOR_SUPPLY_CONFIG.M1NowDegree;
	//buf[0x0B] = ((uint16_t)(MOTOR_SUPPLY_CONFIG.M1NowDegree * 1000) >> 8);
	
	buf[0x0C] = ((uint8_t)(MOTOR_SUPPLY_CONFIG.M1Gyros_X_Degree * 1000)) >> 0; //X AXIS
	buf[0x0D] = ((uint16_t)(MOTOR_SUPPLY_CONFIG.M1Gyros_X_Degree * 1000) >> 8);
	
	buf[0x0E] = ((uint8_t)(MOTOR_SUPPLY_CONFIG.M1Gyros_Y_Degree * 1000)) >> 0; //Y AXIS
	buf[0x0F] = ((uint16_t)(MOTOR_SUPPLY_CONFIG.M1Gyros_Y_Degree * 1000) >> 8);
	
	buf[0x10] = ((uint8_t)(MOTOR_SUPPLY_CONFIG.M1Gyros_Z_Degree * 1000)) >> 0; //Z AXIS
	buf[0x11] = ((uint16_t)(MOTOR_SUPPLY_CONFIG.M1Gyros_Z_Degree * 1000) >> 8);
	
	buf[0x12] = ((uint8_t)(MOTOR_SUPPLY_CONFIG.M1Temperature * 1000)) >> 0; //TEMP
	buf[0x13] = ((uint16_t)(MOTOR_SUPPLY_CONFIG.M1Temperature * 1000) >> 8);
	
	buf[0x14] = MOTOR_SUPPLY_CONFIG.M2NowDegree;
	//buf[0x15] = ((uint16_t)(MOTOR_SUPPLY_CONFIG.M2NowDegree * 1000) >> 8);
	
	buf[0x16] = ((uint8_t)(MOTOR_SUPPLY_CONFIG.M2Gyros_X_Degree * 1000)) >> 0; //X AXIS
	buf[0x17] = ((uint16_t)(MOTOR_SUPPLY_CONFIG.M2Gyros_X_Degree * 1000) >> 8);
	
	buf[0x18] = ((uint8_t)(MOTOR_SUPPLY_CONFIG.M2Gyros_Y_Degree * 1000)) >> 0; //Y AXIS
	buf[0x19] = ((uint16_t)(MOTOR_SUPPLY_CONFIG.M2Gyros_Y_Degree * 1000) >> 8);
	
	buf[0x1A] = ((uint8_t)(MOTOR_SUPPLY_CONFIG.M2Gyros_Z_Degree * 1000)) >> 0; //Z AXIS
	buf[0x1B] = ((uint16_t)(MOTOR_SUPPLY_CONFIG.M2Gyros_Z_Degree * 1000) >> 8);
	
	buf[0x1C] = ((uint8_t)(MOTOR_SUPPLY_CONFIG.M2Temperature * 1000)) >> 0; //TEMP
	buf[0x1D] = ((uint16_t)(MOTOR_SUPPLY_CONFIG.M2Temperature * 1000) >> 8);
	
	buf[0x1E] = MOTOR_SUPPLY_CONFIG.SUPPLY_STATUS;
	buf[0x1F] = MOTOR_SUPPLY_CONFIG.MOTOR1_STATUS;
	buf[0x20] = MOTOR_SUPPLY_CONFIG.MOTOR2_STATUS;
	
	buf[0x21] = 0x00;
	buf[0x22] = 0x00;
	buf[0x23] = 0xFB;
	buf[0x24] = 0xFA;
		
	buf[0x02] = 0x25; //SIZE
	
	HAL_UART_Transmit_IT(&huart3, buf, buf[0x02]);
	return;
}


void MACHINE_SearchingBuffer (void)
{

	uint16_t idxWrite = idxWriteScanRx;
	if(idxWrite >= 10)
	{
		for(uint16_t idx = 0; idx + 16 < SCAN_RX_END; idx ++)
		{
			if(SCAN_RX_BUFF[idx +  0] == 0xAF && idx + SCAN_RX_BUFF[idx + 2] < SCAN_RX_END && 
				 SCAN_RX_BUFF[idx +  1] == 0xBF &&
				 SCAN_RX_BUFF[idx +  SCAN_RX_BUFF[idx +  2] - 2] ==  0xFB && 
				 SCAN_RX_BUFF[idx +  SCAN_RX_BUFF[idx +  2] - 1] ==  0xFA)
			{
				SCAN_RX_BUFF[idx +  0] = 0;
				SCAN_RX_BUFF[idx +  1] = 0;
				SCAN_RX_BUFF[idx +  SCAN_RX_BUFF[idx +  2] - 2] = 0;
				SCAN_RX_BUFF[idx +  SCAN_RX_BUFF[idx +  2] - 1] = 0;
				
				MOTOR_SUPPLY_CONFIG.COMMAND_STATUS = (MOTOR_SUPPLY_STATUS) SCAN_RX_BUFF[idx + 3];
				
				if(MOTOR_SUPPLY_CONFIG.COMMAND_STATUS != TELE_VALUES &&
					 MOTOR_SUPPLY_CONFIG.COMMAND_STATUS != TURN_ON_SUPPLY &&
					 MOTOR_SUPPLY_CONFIG.COMMAND_STATUS != TURN_OFF_SUPPLY &&
					 MOTOR_SUPPLY_CONFIG.COMMAND_STATUS != MOTOR01_START_ONE_TIME &&
					 MOTOR_SUPPLY_CONFIG.COMMAND_STATUS != MOTOR01_START_CONTINUES &&
					 MOTOR_SUPPLY_CONFIG.COMMAND_STATUS != MOTOR01_STOP &&
					 MOTOR_SUPPLY_CONFIG.COMMAND_STATUS != MOTOR02_START_ONE_TIME &&
					 MOTOR_SUPPLY_CONFIG.COMMAND_STATUS != MOTOR02_START_CONTINUES &&
					 MOTOR_SUPPLY_CONFIG.COMMAND_STATUS != MOTOR02_STOP) { continue; }
				//////// //////// SUPPLY ON / OFF //////// ////////
				if(MOTOR_SUPPLY_CONFIG.COMMAND_STATUS == TURN_ON_SUPPLY ||
					 MOTOR_SUPPLY_CONFIG.COMMAND_STATUS == TURN_OFF_SUPPLY)
				{
					MOTOR_SUPPLY_CONFIG.SUPPLY_STATUS = 
					(MOTOR_SUPPLY_CONFIG.COMMAND_STATUS == TURN_ON_SUPPLY) ? TURN_ON_SUPPLY :
					(MOTOR_SUPPLY_CONFIG.COMMAND_STATUS == TURN_OFF_SUPPLY) ? TURN_OFF_SUPPLY : UNAVAILABLE;
					
					MOTOR_SUPPLY_CONFIG.M1ID = SCAN_RX_BUFF[idx + 4];
					MOTOR_SUPPLY_CONFIG.M1MinDegree = SCAN_RX_BUFF[idx + 5];
					MOTOR_SUPPLY_CONFIG.M1MaxDegree = SCAN_RX_BUFF[idx + 6];
					MOTOR_SUPPLY_CONFIG.M1MaxCurrent = SCAN_RX_BUFF[idx + 7];
					
					MOTOR_SUPPLY_CONFIG.M2ID = SCAN_RX_BUFF[idx + 8];
					MOTOR_SUPPLY_CONFIG.M2MinDegree = SCAN_RX_BUFF[idx + 9];
					MOTOR_SUPPLY_CONFIG.M2MaxDegree = SCAN_RX_BUFF[idx + 10];
					MOTOR_SUPPLY_CONFIG.M2MaxCurrent = SCAN_RX_BUFF[idx + 11];
					//////// //////// RESPONSE //////// ////////
					buf[0x00] = 0xAF;
					buf[0x01] = 0xBF;
					buf[0x02] = 0x10; //SIZE
					buf[0x03] = MOTOR_SUPPLY_CONFIG.SUPPLY_STATUS;
					buf[0x04] = MOTOR_SUPPLY_CONFIG.M1ID;
					buf[0x05] = MOTOR_SUPPLY_CONFIG.M1MinDegree;
					buf[0x06] = MOTOR_SUPPLY_CONFIG.M1MaxDegree;
					buf[0x07] = MOTOR_SUPPLY_CONFIG.M1MaxCurrent;
					buf[0x08] = MOTOR_SUPPLY_CONFIG.M2ID;
					buf[0x09] = MOTOR_SUPPLY_CONFIG.M2MinDegree;
					buf[0x0A] = MOTOR_SUPPLY_CONFIG.M2MaxDegree;
					buf[0x0B] = MOTOR_SUPPLY_CONFIG.M2MaxCurrent;
					buf[0x0C] = 0x00;
					buf[0x0D] = 0x00;
					buf[0x0E] = 0xFB;
					buf[0x0F] = 0xFA;					
					HAL_UART_Transmit_IT(&huart3, buf, buf[0x02]);
					
					ACTIVATE_TELE = (MOTOR_SUPPLY_CONFIG.SUPPLY_STATUS == TURN_ON_SUPPLY) ? 0x01 : 0x00;
				}
				//////// //////// MOTOR 01 START / STOP //////// ////////
				else if(MOTOR_SUPPLY_CONFIG.COMMAND_STATUS == MOTOR01_START_ONE_TIME ||
								MOTOR_SUPPLY_CONFIG.COMMAND_STATUS == MOTOR01_START_CONTINUES ||
								MOTOR_SUPPLY_CONFIG.COMMAND_STATUS == MOTOR01_STOP)
				{
					MOTOR_SUPPLY_CONFIG.MOTOR1_STATUS = 
					(MOTOR_SUPPLY_CONFIG.COMMAND_STATUS == MOTOR01_START_ONE_TIME) ? MOTOR01_START_ONE_TIME :
					(MOTOR_SUPPLY_CONFIG.COMMAND_STATUS == MOTOR01_START_CONTINUES) ? MOTOR01_START_CONTINUES :
					(MOTOR_SUPPLY_CONFIG.COMMAND_STATUS == MOTOR01_STOP) ? MOTOR01_STOP : UNAVAILABLE;
					
					MOTOR_SUPPLY_CONFIG.M1FromDegree = SCAN_RX_BUFF[idx + 4];
					MOTOR_SUPPLY_CONFIG.M1ToDegree = SCAN_RX_BUFF[idx + 5];
					Motor1Flag = 0x00;
					//////// //////// RESPONSE //////// ////////
					buf[0x00] = 0xAF;
					buf[0x01] = 0xBF;
					buf[0x02] = 0x0A; //SIZE
					buf[0x03] = MOTOR_SUPPLY_CONFIG.MOTOR1_STATUS;
					buf[0x04] = MOTOR_SUPPLY_CONFIG.M1FromDegree;
					buf[0x05] = MOTOR_SUPPLY_CONFIG.M1ToDegree;
					buf[0x06] = 0x00;
					buf[0x07] = 0x00;
					buf[0x08] = 0xFB;
					buf[0x09] = 0xFA;					
					HAL_UART_Transmit_IT(&huart3, buf, buf[0x02]);
				}
				//////// //////// MOTOR 02 START / STOP //////// ////////
				else if(MOTOR_SUPPLY_CONFIG.COMMAND_STATUS == MOTOR02_START_ONE_TIME ||
								MOTOR_SUPPLY_CONFIG.COMMAND_STATUS == MOTOR02_START_CONTINUES ||
								MOTOR_SUPPLY_CONFIG.COMMAND_STATUS == MOTOR02_STOP)
				{
					MOTOR_SUPPLY_CONFIG.MOTOR2_STATUS = 
					(MOTOR_SUPPLY_CONFIG.COMMAND_STATUS == MOTOR02_START_ONE_TIME) ? MOTOR02_START_ONE_TIME :
					(MOTOR_SUPPLY_CONFIG.COMMAND_STATUS == MOTOR02_START_CONTINUES) ? MOTOR02_START_CONTINUES :
					(MOTOR_SUPPLY_CONFIG.COMMAND_STATUS == MOTOR02_STOP) ? MOTOR02_STOP : UNAVAILABLE;
					
					MOTOR_SUPPLY_CONFIG.M2FromDegree = SCAN_RX_BUFF[idx + 4];
					MOTOR_SUPPLY_CONFIG.M2ToDegree = SCAN_RX_BUFF[idx + 5];
					Motor2Flag = 0x00;
					//////// //////// RESPONSE //////// ////////
					buf[0x00] = 0xAF;
					buf[0x01] = 0xBF;
					buf[0x02] = 0x0A; //SIZE
					buf[0x03] = MOTOR_SUPPLY_CONFIG.MOTOR2_STATUS;
					buf[0x04] = MOTOR_SUPPLY_CONFIG.M2FromDegree;
					buf[0x05] = MOTOR_SUPPLY_CONFIG.M2ToDegree;
					buf[0x06] = 0x00;
					buf[0x07] = 0x00;
					buf[0x08] = 0xFB;
					buf[0x09] = 0xFA;					
					HAL_UART_Transmit_IT(&huart3, buf, buf[0x02]);
				}
				//uint32_t DateTime 										= ((SCAN_RX_BUFF[idx + 3]) | SCAN_RX_BUFF[idx + 2] << 8) << 16 |
				//																				((SCAN_RX_BUFF[idx + 5]) | SCAN_RX_BUFF[idx + 4] << 8);
				break;
			}
		}
	}
	return;
}

void MACHINE_State(void)
{
	//////// ////////
	if(MOTOR_SUPPLY_CONFIG.SUPPLY_STATUS == TURN_ON_SUPPLY)
	{
		Debug_Blinking(1);
		HAL_GPIO_WritePin(MCU_V32_EN_GPIO_Port, MCU_V32_EN_Pin, GPIO_PIN_SET);
	}
	else if(MOTOR_SUPPLY_CONFIG.SUPPLY_STATUS == TURN_OFF_SUPPLY)
	{
		Debug_Blinking(1);
		HAL_GPIO_WritePin(MCU_V32_EN_GPIO_Port, MCU_V32_EN_Pin, GPIO_PIN_RESET);
		return;
	}
	//////// //////// MOTOR 1 //////// ////////
	if(MOTOR_SUPPLY_CONFIG.MOTOR1_STATUS == MOTOR01_STOP)
	{
		HAL_TIM_PWM_Stop_IT(&htim2,TIM_CHANNEL_1);
	}
	else if(MOTOR_SUPPLY_CONFIG.MOTOR1_STATUS == MOTOR01_START_ONE_TIME || 
					MOTOR_SUPPLY_CONFIG.MOTOR1_STATUS == MOTOR01_START_CONTINUES)
	{		
		if(Motor1Flag == 0x00)
		{
			// 10 percentage per 180 degree
			MOTOR_SUPPLY_CONFIG.M1DUTY_CYCLE = (10.0F/180.0F) *
																				 ((float) MOTOR_SUPPLY_CONFIG.M1FromDegree / 100.0F) *
																				 (MOTOR_SUPPLY_CONFIG.M1PWM_FULL_SCALE) +
																				 (0.025F * MOTOR_SUPPLY_CONFIG.M1PWM_FULL_SCALE);
			__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_1, MOTOR_SUPPLY_CONFIG.M1DUTY_CYCLE);
			HAL_TIM_PWM_Start_IT(&htim2,TIM_CHANNEL_1);
			MOTOR_SUPPLY_CONFIG.M1NowDegree = MOTOR_SUPPLY_CONFIG.M1FromDegree;
			Motor1Flag = 0x01;
//			HAL_Delay(300);
		}
		else if(Motor1Flag == 0x01)
		{			
			if(MOTOR_SUPPLY_CONFIG.MOTOR1_STATUS == MOTOR01_START_ONE_TIME)
			{  MOTOR_SUPPLY_CONFIG.MOTOR1_STATUS = MOTOR01_STOP;  }
			// 10 percentage per 180 degree
			MOTOR_SUPPLY_CONFIG.M1DUTY_CYCLE = (10.0F/180.0F) *
																				 ((float) MOTOR_SUPPLY_CONFIG.M1ToDegree / 100.0F) *
																				 (MOTOR_SUPPLY_CONFIG.M1PWM_FULL_SCALE) +
																				 (0.025F * MOTOR_SUPPLY_CONFIG.M1PWM_FULL_SCALE);
			__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_1, MOTOR_SUPPLY_CONFIG.M1DUTY_CYCLE);
			HAL_TIM_PWM_Start_IT(&htim2,TIM_CHANNEL_1);
			MOTOR_SUPPLY_CONFIG.M1NowDegree = MOTOR_SUPPLY_CONFIG.M1ToDegree;
			Motor1Flag = 0x00;
//			HAL_Delay(300);
		}
	}
	//////// //////// MOTOR 2 //////// ////////
	if(MOTOR_SUPPLY_CONFIG.MOTOR2_STATUS == MOTOR02_STOP)
	{
		HAL_TIM_PWM_Stop_IT(&htim3,TIM_CHANNEL_4);
	}
	else if(MOTOR_SUPPLY_CONFIG.MOTOR2_STATUS == MOTOR02_START_ONE_TIME || 
					MOTOR_SUPPLY_CONFIG.MOTOR2_STATUS == MOTOR02_START_CONTINUES)
	{		
		if(Motor2Flag == 0x00)
		{
			// 10 percentage per 180 degree
			MOTOR_SUPPLY_CONFIG.M2DUTY_CYCLE = (10.0F/180.0F) *
																				 ((float) MOTOR_SUPPLY_CONFIG.M2FromDegree / 100.0F) *
																				 (MOTOR_SUPPLY_CONFIG.M2PWM_FULL_SCALE) +
																				 (0.025F * MOTOR_SUPPLY_CONFIG.M2PWM_FULL_SCALE);
			__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_4, MOTOR_SUPPLY_CONFIG.M2DUTY_CYCLE);
			HAL_TIM_PWM_Start_IT(&htim3,TIM_CHANNEL_4);
			MOTOR_SUPPLY_CONFIG.M2NowDegree = MOTOR_SUPPLY_CONFIG.M2FromDegree;
			Motor2Flag = 0x01;
//			HAL_Delay(300);
		}
		else if(Motor2Flag == 0x01)
		{			
			if(MOTOR_SUPPLY_CONFIG.MOTOR2_STATUS == MOTOR02_START_ONE_TIME)
			{  MOTOR_SUPPLY_CONFIG.MOTOR2_STATUS = MOTOR02_STOP;  }
			// 10 percentage per 180 degree
			MOTOR_SUPPLY_CONFIG.M2DUTY_CYCLE = (10.0F/180.0F) *
																				 ((float) MOTOR_SUPPLY_CONFIG.M2ToDegree / 100.0F) *
																				 (MOTOR_SUPPLY_CONFIG.M2PWM_FULL_SCALE) +
																				 (0.025F * MOTOR_SUPPLY_CONFIG.M2PWM_FULL_SCALE);
			__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_4, MOTOR_SUPPLY_CONFIG.M2DUTY_CYCLE);
			HAL_TIM_PWM_Start_IT(&htim3,TIM_CHANNEL_4);
			MOTOR_SUPPLY_CONFIG.M2NowDegree = MOTOR_SUPPLY_CONFIG.M2ToDegree;
			Motor2Flag = 0x00;
//			HAL_Delay(300);
		}
	}
	//////// //////// //////// ////////
	return;
}


