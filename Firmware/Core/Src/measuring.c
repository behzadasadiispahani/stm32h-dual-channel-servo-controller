

#include "measuring.h"

/*-------------------------------------------------------------------------------------------------------*/
const 	float 												SupplyVoltage				= 3.30F;
const 	float 												OpAmpZeroVoltage		= SupplyVoltage / 2.0F;
const		float													AdcScale						= SupplyVoltage / (65536 - 1); //16bit ADC
const 	float 											  SenseResistor				= 0.002;
const 	uint16_t 											OpAmpGainVoltage		= 50;

				uint32_t											CurrentSum	    		= 0;
				uint32_t											VoltageSum	    		= 0;
				uint32_t											VBATSum	    				= 0;
				
				uint16_t											CurrentIdx					= 0;
				uint16_t											VoltageIdx					= 0;
				uint16_t											VBATIdx							= 0;

__IO		float 												ResistorDivider			= ((float)(8.2F/108.2F));//((float)(8.2F/108.2F));



/*-------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------------*/
void MeasuringVoltAmps(void)
{
	static 		uint8_t 					ch = 2;
	
	ADC_ChannelConfTypeDef sConfig;
	sConfig.Rank                   = ADC_REGULAR_RANK_1;         /* Rank of sampled channel number ADCx_CHANNEL */
	sConfig.SamplingTime           = ADC_SAMPLETIME_16CYCLES_5;   /* Sampling time (number of clock cycles unit) */
	sConfig.SingleDiff             = ADC_SINGLE_ENDED;           /* Single-ended input channel */
	sConfig.OffsetNumber           = ADC_OFFSET_NONE;            /* No offset subtraction */ 
	sConfig.Offset                 = 0;                          /* Parameter discarded because offset correction is disabled */
	sConfig.OffsetSignedSaturation = DISABLE;
	
	switch(ch)
	{
		case 0x00:   /*Config ADC3,PC2,IN0*/
		{
			if(ADC_STATUS == ADC_READY_TO_CONVERT_NEXT || ADC_STATUS == ADC_ERROR_OCCURED)
			{
				sConfig.Channel           = ADC_CHANNEL_0;
				if (HAL_ADC_ConfigChannel(&hadc3, &sConfig) != HAL_OK) { return; }
				if (HAL_ADC_Start_IT(&hadc3) == HAL_OK) { ADC_STATUS = ADC_STARTED; }
				else { ADC_STATUS = ADC_ERROR_OCCURED; return;}
			}
			else if(ADC_STATUS == ADC_CONVERSION_COMPLETED)
			{
				CurrentSum += adcConvertedValue;
				CurrentIdx ++;
				if(CurrentIdx >= 512)
				{
					CurrentSum /= 512;
					CurrentIdx = 0;
					Current 			= (((float)(VBAT / 65535)) * CurrentSum - ((float)(VBAT / 2.0F))) / ((float)(OpAmpGainVoltage * SenseResistor));
					////////////////Calibration//////////////
					Current			 -= 0.38F;
					/////////////////////////////////////////
					ch 						= 0x01;
				}
				ADC_STATUS 		= ADC_READY_TO_CONVERT_NEXT;
			}
		}
		break;
		
		case 0x01:   /*Config ADC3,PC3,IN1*/
		{
			if(ADC_STATUS == ADC_READY_TO_CONVERT_NEXT || ADC_STATUS == ADC_ERROR_OCCURED)
			{
				sConfig.Channel           = ADC_CHANNEL_1;
				if (HAL_ADC_ConfigChannel(&hadc3, &sConfig) != HAL_OK) { return; }
				if (HAL_ADC_Start_IT(&hadc3) == HAL_OK) { ADC_STATUS = ADC_STARTED; }
				else { ADC_STATUS = ADC_ERROR_OCCURED; return;}
			}
			else if(ADC_STATUS == ADC_CONVERSION_COMPLETED)
			{
				VoltageSum += adcConvertedValue;
				VoltageIdx ++;
				if(VoltageIdx >= 512)
				{
					VoltageSum /= 512;
					VoltageIdx = 0;
					Voltage 			= ((float)(((float)(VBAT / 65535)) * VoltageSum)) / ResistorDivider;
					////////////////Calibration//////////////
					if(Voltage <= 6.5F)
					{	 Voltage			 -= (Voltage * 0.078F); }
					else if(Voltage <= 9)
					{	 Voltage			 -= (Voltage * 0.040F); }
					else if(Voltage <= 14)
					{	 Voltage			 -= (Voltage * 0.010F); }
					else if(Voltage <= 18)
					{	 Voltage			 -= (Voltage * 0.003F); }
					/////////////////////////////////////////
					ch 						= 0x02;
				}
				ADC_STATUS 		= ADC_READY_TO_CONVERT_NEXT;
			}
		}
		break;
		
		case 0x02:   /*Config ADC3,  ,VBAT*/
		{
			if(ADC_STATUS == ADC_READY_TO_CONVERT_NEXT || ADC_STATUS == ADC_ERROR_OCCURED)
			{
				sConfig.Channel           = ADC_CHANNEL_VBAT;
				if (HAL_ADC_ConfigChannel(&hadc3, &sConfig) != HAL_OK) { return; }
				if (HAL_ADC_Start_IT(&hadc3) == HAL_OK) { ADC_STATUS = ADC_STARTED; }
				else { ADC_STATUS = ADC_ERROR_OCCURED; return;}
			}
			else if(ADC_STATUS == ADC_CONVERSION_COMPLETED)
			{
				VBATSum += adcConvertedValue;
				VBATIdx ++;
				if(VBATIdx >= 128)
				{
					VBATSum /= 128;
					VBATIdx = 0;
					VBAT 			= AdcScale * VBATSum * 4; 
					//The VBAT pin voltage is divided by 4 before being sampled by the ADC,
					//allowing for measurement of batteries up to 3.6V. 
					ch 						= 0x00;
				}
				ADC_STATUS 		= ADC_READY_TO_CONVERT_NEXT;
			}
		}
		break;
	}
	return;
}









