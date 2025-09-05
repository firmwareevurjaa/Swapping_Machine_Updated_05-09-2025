/*
 * FICS_GPIO.c
 *
 *  Created on: Mar 25, 2022
 *      Author: Atm
 */
#include <Kiosk_Config.h>

extern TIM_HandleTypeDef htim10;
extern IWDG_HandleTypeDef hiwdg;
extern ADC_HandleTypeDef hadc1;
extern _Bool SmokeAlarm;

uint8_t SIPO_States[SIPO_OUTPUTS];
_Bool PISO_DOOR_States[DOOR_IN];
uint8_t PISO_BAT_States[BATT_IN];
uint16_t BuzPeriod;
uint8_t BuzBeep;

_Bool PISO_DOOR_States_Get[DOOR_IN];

_Bool ModeStatus=0;
_Bool LockStates[BAT_SLOTS];
unsigned long SolenoidOpenTime[BAT_SLOTS];

void Delay(unsigned long dly)
{
	unsigned long Time = HAL_GetTick();

	while(HAL_GetTick() - Time < dly)
	LED_HB(2,500);
}

int LED_HB(uint32_t COLOR, int blink, int period)
{
	static int STATE=0, FLAG=0, p_blink=-1, p_period=-1;
	static unsigned long time=0;
	static int counter = 0;
	int T_OFF;
	int T_ON=30;
	uint8_t R,G,B;

	B=COLOR&(0xFF);
	G=(COLOR>>8)&(0xFF);
	R=(COLOR>>16)&(0xFF);

	if(blink!=p_blink || period!=p_period)
	{
		counter=0;
		FLAG=0;
		STATE=0;
		p_blink=blink;
		p_period=period;
	}

	T_OFF = (period-(blink*T_ON))/(blink+1);

	if(counter == 2*blink && HAL_GetTick()-time > (T_OFF+(period/4)))
	{
		counter =0;
		FLAG=0;
	}
	if(counter == 0 && FLAG == 0)
	{
		time=HAL_GetTick();
		FLAG=1;
	}
	if(counter<blink*2)
	{
	if(HAL_GetTick()-time >= T_OFF && STATE == 0)
	{
		STATE=1;
		counter++;
		time=HAL_GetTick();
		Set_LED(R, G, B);
		WS2812_Send();
		return 0;
	}

	if(HAL_GetTick()-time >= T_ON && STATE ==1)
	{
		STATE=0;
		counter++;
		time=HAL_GetTick();
		Set_LED(0,0,0);
		WS2812_Send();
		return 0;
	}
}
}

void Buzzer(int Beep, int Period)
{
	BuzBeep = Beep;
	BuzPeriod = Period;
}

void Buzzer_ON(void)
{
	static int STATE=0, FLAG=0, p_Beep=-1, p_Period=-1;
	static unsigned long time=0;
	static int counter = 0;
	int T_OFF;
	int T_ON=50;

	if(BuzBeep!=p_Beep || BuzPeriod!=p_Period)
	{
		counter=0;
		FLAG=0;
		STATE=0;
		p_Beep=BuzBeep;
		p_Period=BuzPeriod;
	}

	T_OFF = (BuzPeriod-(BuzBeep*T_ON))/(BuzBeep+1);

	if(counter == 2*BuzBeep && HAL_GetTick()-time > (T_OFF+(BuzPeriod/4)))
	{
		counter =0;
		FLAG=0;
	}
	if(counter == 0 && FLAG == 0)
	{
		time=HAL_GetTick();
		FLAG=1;
	}
	if(counter<BuzBeep*2)
	{
		if(HAL_GetTick()-time >= T_OFF && STATE == 0)
		{
			STATE=1;
			counter++;
			time=HAL_GetTick();
			HAL_GPIO_WritePin(BUZ_GPIO_Port, BUZ_Pin, STATE);
		}

		if(HAL_GetTick()-time >= T_ON && STATE ==1)
		{
			STATE=0;
			counter++;
			time=HAL_GetTick();
			HAL_GPIO_WritePin(BUZ_GPIO_Port, BUZ_Pin, STATE);
		}
	}
}

void Buzzer_OFF(void)
{
if(!SmokeAlarm)
	{
		BuzBeep=0;
		BuzPeriod=0;
		HAL_GPIO_WritePin(BUZ_GPIO_Port, BUZ_Pin, 0);
	}
}

void SolenoidBurnoutProtect(void)
{
	for(int i = 0 ; i < BAT_SLOTS ; i++)
	{
		if(LockStates[i] && (HAL_GetTick() - SolenoidOpenTime[i] > SOLENOID_MAX_TIMEOUT))
		{
			Solenoid_State(i,1);
			SIPO_Update();
		}
	}
}

void Charger_Fan_State(int Index, _Bool State)
{
    // if (SIPO_States[1] == 0) SIPO_States[9] = 0;
    // if (SIPO_States[5] == 0) SIPO_States[13] = 0;
    // if (SIPO_States[17] == 0) SIPO_States[25] = 0;
    // if (SIPO_States[21] == 0) SIPO_States[29] = 0;

    // if (SIPO_States[9] == 0) SIPO_States[1] = 0; 
    // if (SIPO_States[13] == 0) SIPO_States[5] = 0; 
    // if (SIPO_States[25] == 0) SIPO_States[17] = 0;
    // if (SIPO_States[29] == 0) SIPO_States[21] = 0;

	SIPO_States[4*(Index+1)-3] = State;

	// char pbuf[250];  // Increase buffer size to accommodate more data
	// sprintf(pbuf, "\nCharger_Fan_State pins : %d : %d", Index, 4*(Index+1)-3);
	// Serial_print(pbuf);
}

void Battery_Fan_State(int Index, _Bool State)
{
	SIPO_States[4*(Index+1)-2] = State;
	// char pbuf[250];  // Increase buffer size to accommodate more data
	// sprintf(pbuf, "\nBattery_Fan_State pins : %d : %d : %d", Index, State, 4*(Index+1)-3);
	// Serial_print(pbuf);
}

void Solenoid_State(int Index, _Bool State)
{
	SIPO_States[4*(Index+1)-4] = State;
	if(State==0 && LockStates[Index]==0)
	{
		LockStates[Index]=1;
		SolenoidOpenTime[Index]=HAL_GetTick();
	}
	else if(State==1)
	{
		LockStates[Index]=0;
	}
}

void SSR_State(int Index, _Bool State)
{
	SIPO_States[4*(Index+1)-1] = State;
	
	// char pbuf[250];  // Increase buffer size to accommodate more data
	// sprintf(pbuf, "\nSSR_State pins : %d : %d", Index, State);
	// Serial_print(pbuf);

	if (Index == 0 || Index == 1 || Index == 4 || Index == 5)
	{
		// sprintf(pbuf, " : %d : %d : ", 4*(Index+2+1)-4,  SIPO_States[4*(Index+2+1)-4]);
		// Serial_print(pbuf);
		if(State)
		{
			Charger_Fan_State(Index, !State);
			Charger_Fan_State(Index+2, !State);
		}
		else if(!State && (SIPO_States[4*(Index+2+1)-2] == 1))
		{
			Charger_Fan_State(Index, !State);
			Charger_Fan_State(Index+2, !State);
		}
		else{}
		
	}
	else 
	{		
		// sprintf(pbuf, " : %d : %d : ", 4*(Index-2+1)-4, SIPO_States[4*(Index-2+1)-4]);
		// Serial_print(pbuf); 
		if(State)
		{
			Charger_Fan_State(Index, !State);
			Charger_Fan_State(Index-2, !State);
		}
		else if(!State && (SIPO_States[4*(Index-2+1)-2] == 1))
		{
			Charger_Fan_State(Index, !State);
			Charger_Fan_State(Index-2, !State);
		}
		else{
		}
	}
	
}

void SIPO_Update(void)
{
	HAL_GPIO_WritePin(SIPO_RST_GPIO_Port, SIPO_RST_Pin, 1);

	for(int i = 0 ; i < 8 ; i++)
	{
		HAL_GPIO_WritePin(SIPO_OUT_1_GPIO_Port, SIPO_OUT_1_Pin, SIPO_States[7-i]);
		HAL_GPIO_WritePin(SIPO_OUT_2_GPIO_Port, SIPO_OUT_2_Pin, SIPO_States[15-i]);
		HAL_GPIO_WritePin(SIPO_OUT_3_GPIO_Port, SIPO_OUT_3_Pin, SIPO_States[23-i]);
		HAL_GPIO_WritePin(SIPO_OUT_4_GPIO_Port, SIPO_OUT_4_Pin, SIPO_States[31-i]);

		delay_100ns(2);

		Clock_SIPO_Data();

		delay_100ns(2);
	}

	Latch_SIPO_Data();

	// char pbuf[250];  // Increase buffer size to accommodate more data
	// sprintf(pbuf, "\ncharge_State pins : %d : %d : %d : %d : %d : %d : %d : %d", 
	// SIPO_States[1],
	// SIPO_States[5],
	// SIPO_States[9],
	// SIPO_States[13],
	// SIPO_States[17],
	// SIPO_States[21],
	// SIPO_States[25],
	// SIPO_States[29]);
	// Serial_print(pbuf);

	//BSL_Proc_UARTCMD();
}

void Clock_SIPO_Data()
{
HAL_GPIO_WritePin(SIPO_CLK_GPIO_Port, SIPO_CLK_Pin, 1);
delay_100ns(5);
HAL_GPIO_WritePin(SIPO_CLK_GPIO_Port, SIPO_CLK_Pin, 0);

}

void Latch_SIPO_Data()
{
	HAL_GPIO_WritePin(SIPO_LA_1_GPIO_Port, SIPO_LA_1_Pin, 1);
	HAL_GPIO_WritePin(SIPO_LA_2_GPIO_Port, SIPO_LA_2_Pin, 1);
	HAL_GPIO_WritePin(SIPO_LA_3_GPIO_Port, SIPO_LA_3_Pin, 1);
	HAL_GPIO_WritePin(SIPO_LA_4_GPIO_Port, SIPO_LA_4_Pin, 1);

	delay_100ns(5);

	HAL_GPIO_WritePin(SIPO_LA_1_GPIO_Port, SIPO_LA_1_Pin, 0);
	HAL_GPIO_WritePin(SIPO_LA_2_GPIO_Port, SIPO_LA_2_Pin, 0);
	HAL_GPIO_WritePin(SIPO_LA_3_GPIO_Port, SIPO_LA_3_Pin, 0);
	HAL_GPIO_WritePin(SIPO_LA_4_GPIO_Port, SIPO_LA_4_Pin, 0);

}

void Clock_PISO_Data()
{
	HAL_GPIO_WritePin(PISO_CLK_GPIO_Port, PISO_CLK_Pin, 1);
	delay_100ns(10);
	HAL_GPIO_WritePin(PISO_CLK_GPIO_Port, PISO_CLK_Pin, 0);
}

void Load_PISO_Data()
{
	HAL_GPIO_WritePin(PISO_SH_1_GPIO_Port, PISO_SH_1_Pin, 0);
	HAL_GPIO_WritePin(PISO_SH_2_GPIO_Port, PISO_SH_2_Pin, 0);

	delay_100ns(50);

	HAL_GPIO_WritePin(PISO_SH_1_GPIO_Port, PISO_SH_1_Pin, 1);
	HAL_GPIO_WritePin(PISO_SH_2_GPIO_Port, PISO_SH_2_Pin, 1);
}

void Read_PISO_Data()
{
	  HAL_GPIO_WritePin(PISO_CE_GPIO_Port, PISO_CE_Pin, 0);

	  HAL_GPIO_WritePin(PISO_SH_1_GPIO_Port, PISO_SH_1_Pin, 1);
	  HAL_GPIO_WritePin(PISO_SH_2_GPIO_Port, PISO_SH_2_Pin, 1);

	Load_PISO_Data();

	for(int i = 0 ; i < 8 ; i++)
	{
		PISO_BAT_States[i] = HAL_GPIO_ReadPin(PISO_DIN_1_GPIO_Port, PISO_DIN_1_Pin);
		PISO_DOOR_States_Get[i] = HAL_GPIO_ReadPin(PISO_DIN_2_GPIO_Port, PISO_DIN_2_Pin);		
		
		delay_100ns(10);

		Clock_PISO_Data();

		delay_100ns(10);
	}

	PISO_DOOR_States[0]=PISO_DOOR_States_Get[3];
	PISO_DOOR_States[1]=PISO_DOOR_States_Get[2];
	PISO_DOOR_States[2]=PISO_DOOR_States_Get[1];
	PISO_DOOR_States[3]=PISO_DOOR_States_Get[0];
	PISO_DOOR_States[4]=PISO_DOOR_States_Get[7];
	PISO_DOOR_States[5]=PISO_DOOR_States_Get[6];
	PISO_DOOR_States[6]=PISO_DOOR_States_Get[5];
	PISO_DOOR_States[7]=PISO_DOOR_States_Get[4];

	// char pbuf[250];  // Increase buffer size to accommodate more data
	// sprintf(pbuf, "\n PISO_DOOR_States : %d : %d : %d : %d : %d : %d : %d : %d", 
	// PISO_DOOR_States[0],
	// PISO_DOOR_States[1],
	// PISO_DOOR_States[2],
	// PISO_DOOR_States[3],
	// PISO_DOOR_States[4],
	// PISO_DOOR_States[5],
	// PISO_DOOR_States[6],
	// PISO_DOOR_States[7]);
	// Serial_print(pbuf);
}

int ReadSmokeSensor(void)
{
	HAL_ADC_Start(&hadc1);
	HAL_ADC_PollForConversion(&hadc1,10);

	return HAL_ADC_GetValue(&hadc1);
}

void delay_100ns(float dly)
{
	__HAL_TIM_SET_COUNTER(&htim10,0);

	while(__HAL_TIM_GET_COUNTER(&htim10) < dly*16);

}

void WDT_Reset(void)
{
	HAL_IWDG_Refresh(&hiwdg);
}
