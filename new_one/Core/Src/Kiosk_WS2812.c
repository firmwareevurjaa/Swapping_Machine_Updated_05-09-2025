/*
 * FICS_WS2812.c
 *
 *  Created on: Apr 9, 2022
 *      Author: Atm
 */
#include <Kiosk_Config.h>

#define LED_Per_Door 6

uint32_t T_CH;

_Bool WS_sent;
extern TIM_HandleTypeDef htim1;

uint16_t pwmData[24+50];
uint16_t pwmDoorData[(24*LED_Per_Door*BAT_SLOTS)+50];

uint8_t LED_Data[3];
uint8_t LED_Door_Data[LED_Per_Door*BAT_SLOTS][3];


void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{
	HAL_TIM_PWM_Stop_DMA(&htim1, T_CH);
	WS_sent=1;
}

void Set_Door_LED(int Index, int R, int G, int B, int br)
{
	float lum;

	lum = br/255.0;

	for(int i = 0 ; i < LED_Per_Door ; i++)
	{
	LED_Door_Data[Index*6+i][0] = G*lum;
	LED_Door_Data[Index*6+i][1] = R*lum;
	LED_Door_Data[Index*6+i][2] = B*lum;
	}

}

void Set_LED (int Red, int Green, int Blue)
{
	T_CH = TIM_CHANNEL_4;

	LED_Data[0] = Green;
	LED_Data[1] = Red;
	LED_Data[2] = Blue;
}

void WS2812_Send (void)
{
	uint32_t indx=0;
	uint32_t color;

		color = ((LED_Data[0]<<16) | (LED_Data[1]<<8) | (LED_Data[2]));

		for (int i=23; i>=0; i--)
		{
			if (color&(1<<i))
			{
				pwmData[indx] = 140;  // 2/3 of 90
			}

			else pwmData[indx] = 70;  // 1/3 of 90

			indx++;
		}

	for (int i=0; i<50; i++)
	{
		pwmData[indx] = 0;
		indx++;
	}

	HAL_TIM_PWM_Start_DMA(&htim1, T_CH, (uint32_t *)pwmData, indx);

	while (!WS_sent)
	{
	};
	WS_sent = 0;
}

void WS2812_Door_Send (int index)
{
	uint32_t indx=0;
	uint32_t color;

	if(index/2==0)
	T_CH = TIM_CHANNEL_1;

	else if(index/2==1)
	T_CH = TIM_CHANNEL_2;

	else if(index/2==2)
	T_CH = TIM_CHANNEL_3;
	
	else if(index/2==3)
	T_CH = TIM_CHANNEL_4;

	for(int i = (index/2)*12 ; i < (index/2)*12 + LED_Per_Door*2; i++)
	{
		if(T_CH == TIM_CHANNEL_4)
		{
			break;
		}

		color = ((LED_Door_Data[i][0]<<16) | (LED_Door_Data[i][1]<<8) | (LED_Door_Data[i][2]));

		for (int j=23; j>=0; j--)
		{
			if (color&(1<<j))
			{
				pwmDoorData[indx] = 140;  // 2/3 of 90
			}

			else pwmDoorData[indx] = 70;  // 1/3 of 90

			indx++;
		}
	}
	if(T_CH == TIM_CHANNEL_4)
				{
	for(int i = (index/2)*12 -1 ; i < (index/2)*12 + LED_Per_Door*2 +2; i++)
		{


			color = ((LED_Door_Data[i][0]<<16) | (LED_Door_Data[i][1]<<8) | (LED_Door_Data[i][2]));

			for (int j=23; j>=0; j--)
			{
				if (color&(1<<j))
				{
					pwmDoorData[indx] = 140;  // 2/3 of 90
				}

				else pwmDoorData[indx] = 70;  // 1/3 of 90

				indx++;
			}
		}
	}

	for (int i=0; i<50; i++)
	{
		pwmDoorData[indx] = 0;
		indx++;
	}

	HAL_TIM_PWM_Start_DMA(&htim1, T_CH, (uint32_t *)pwmDoorData, indx);
	while (!WS_sent){};
	WS_sent = 0;
}

void BSL_Cycle_RGB(int delay)
{
for(int i = 0 ; i < 256 ; i++)
{

	Set_LED(255-i, i, 0);
	  WS2812_Send();
	  HAL_Delay(delay);
}
for(int i = 0 ; i < 256 ; i++)
{
	  Set_LED(0, 255-i, i);
	  WS2812_Send();
	  HAL_Delay(delay);
}
for(int i = 0 ; i < 256 ; i++)
{
	  Set_LED(i, 0, 255-i);
	  WS2812_Send();
	  HAL_Delay(delay);
}
WDT_Reset();
}

void Door_Cycle(int delay)
{

	for(int i = 0 ; i < 256 ; i++)
	{
		for(int k = 0 ; k < 3 ; k++)
		  {
			Set_Door_LED(2*k, 255-i, i, 0, 255);
			Set_Door_LED(2*k+1, 255-i, i, 0, 255);
			WS2812_Door_Send(k);
		  }
		WDT_Reset();
		  HAL_Delay(delay);
	}

	for(int i = 0 ; i < 256 ; i++)
	{
		for(int k = 0 ; k < 3 ; k++)
		  {
			Set_Door_LED(2*k, 0, 255-i, i, 255);
			Set_Door_LED(2*k+1, 0, 255-i, i, 255);
			WS2812_Door_Send(k);
		  }
		WDT_Reset();
		  HAL_Delay(delay);
	}

	for(int i = 0 ; i < 256 ; i++)
	{
		for(int k = 0 ; k < 3 ; k++)
		{
		  Set_Door_LED(2*k, i, 0, 255-i, 255);
		  Set_Door_LED(2*k+1, i, 0, 255-i, 255);
		  WS2812_Door_Send(k);
		}
		WDT_Reset();
		HAL_Delay(delay);
	}
}
