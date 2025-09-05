/*
 * FICS_UART.c
 *
 *  Created on: Mar 25, 2022
 *      Author: Atm
 */

#include <Kiosk_Config.h>

extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;
extern UART_HandleTypeDef huart4;
extern UART_HandleTypeDef huart6;

char RxBuf[BUF_SIZE], MODEM_RxBuffer[BUF_SIZE];
char RxBuf1[TBUF_SIZE], TermComm[TBUF_SIZE];
uint16_t RxPointer=0;

char RF_Write[22];
_Bool RF_WriteFlag;

volatile _Bool TXF=0, AT_MODE=0, _New_Comm;
uint8_t SERIAL_LOGIN=0;

int Inco_Term_Size=0, Inco_SIM_Size=0;

unsigned long P_Tx_Time=0;
char output[50];

extern _Bool SYS_LED;

void UART_Start_IT()
{
	HAL_UARTEx_ReceiveToIdle_IT(&huart2, RxBuf1, BUF_SIZE);
	HAL_UARTEx_ReceiveToIdle_IT(&huart1, RxBuf1, BUF_SIZE);
	HAL_UARTEx_ReceiveToIdle_IT(&huart4, RxBuf1, BUF_SIZE);
	HAL_UARTEx_ReceiveToIdle_IT(&huart6, RxBuf, BUF_SIZE);
}

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
	WDT_Reset();
	//If AT Command is forwarded through Serial Terminal
	if (huart->Instance == USART1)
	{
		_New_Comm = 1;
		Inco_Term_Size = Size;
	}
	else if (huart->Instance == UART4)
		{
			_New_Comm = 1;
			Inco_Term_Size = Size;
		}
	else if (huart->Instance == USART2)
			{
				_New_Comm = 1;
				Inco_Term_Size = Size;
			}

	//If SIM808 sends a response
	if(huart->Instance == USART6)
	{
		Inco_SIM_Size = Size;

		for(int i = 0 ; i < Inco_SIM_Size ; i++)
			{
			MODEM_RxBuffer[RxPointer]=RxBuf[i];
			RxPointer++;
			if(RxPointer>=BUF_SIZE)
				RxPointer=0;
			}

		if(SERIAL_DUMP){
			HAL_UART_Transmit(&huart1, RxBuf, Inco_SIM_Size,1000);
			HAL_UART_Transmit(&huart2, RxBuf, Inco_SIM_Size,1000);
			HAL_UART_Transmit(&huart4, RxBuf, Inco_SIM_Size,1000);
		}

	}

		HAL_UARTEx_ReceiveToIdle_IT(&huart2, RxBuf1, BUF_SIZE);

		HAL_UARTEx_ReceiveToIdle_IT(&huart6, RxBuf, BUF_SIZE);

		HAL_UARTEx_ReceiveToIdle_IT(&huart1, RxBuf1, BUF_SIZE);

		HAL_UARTEx_ReceiveToIdle_IT(&huart4, RxBuf1, BUF_SIZE);
}

void ProcessUART_Command()
{
	int Index=0;
	int ptr=0;

	if(strstr(TermComm,"cfson"))
			{
			for(int i = 0 ; i < BAT_SLOTS ; i++)
			Charger_Fan_State(i,0);
			SIPO_Update();

					Serial_print("\nSTM >> Charger Fans ON\n");
			}

	if(strstr(TermComm,"cfsoff"))
			{
			for(int i = 0 ; i < BAT_SLOTS ; i++)
			Charger_Fan_State(i,1);
			SIPO_Update();

					Serial_print("\nSTM >> Charger Fans OFF\n");
			}

	if(strstr(TermComm,"bfson"))
			{
			for(int i = 0 ; i < BAT_SLOTS ; i++)
			Battery_Fan_State(i,0);
			SIPO_Update();

					Serial_print("\nSTM >> Battery Fans ON\n");
			}

	if(strstr(TermComm,"bfsoff"))
			{
			for(int i = 0 ; i < BAT_SLOTS ; i++)
			Battery_Fan_State(i,1);
			SIPO_Update();

					Serial_print("\nSTM >> Charger Fans OFF\n");
			}

	if(strstr(TermComm,"slson"))
			{
			for(int i = 0 ; i < BAT_SLOTS ; i++)
			{
				Solenoid_State(i,0);
				SIPO_Update();
				HAL_Delay(Solenoids_Delay);
			}


					Serial_print("\nSTM >> Solenoids ON\n");
			}

	if(strstr(TermComm,"slsoff"))
			{
			for(int i = 0 ; i < BAT_SLOTS ; i++)
			Solenoid_State(i,1);
			SIPO_Update();

					Serial_print("\nSTM >> Solenoids OFF\n");
			}

	if(strstr(TermComm,"bcson"))
			{
			for(int i = 0 ; i < BAT_SLOTS ; i++)
			{
				SSR_State(i,1);
				SIPO_Update();
				HAL_Delay(Chargers_Delay);
			}

					Serial_print("\nSTM >> Chargers ON\n");
			}

	if(strstr(TermComm,"bcsoff"))
			{
			for(int i = 0 ; i < BAT_SLOTS ; i++)
			SSR_State(i,0);
			SIPO_Update();

					Serial_print("\nSTM >> Chargers OFF\n");
			}


	while(TermComm[ptr]!=' ')
	{
		ptr++;
		if(ptr>=Inco_Term_Size)
		{
			ClearTerminal();
			break;
		}
	}

	if(strstr(TermComm,"cfon"))
	{
		if(TermComm[ptr+1]>='a'&& TermComm[ptr+1]<='h')
		{
			Index=(int)TermComm[ptr+1]-97;
			Charger_Fan_State(Index,0);
			sprintf(output, "\nSTM >> Charger Fan for Bay:%d ON", Index+1);
			Serial_print(output);
			SIPO_Update();
		}

		else
		Serial_print("\nSTM >> Invalid Bay Selected\n");

	}

	if(strstr(TermComm,"cfoff"))
		{
			if(TermComm[ptr+1]>='a'&&TermComm[ptr+1]<='h')
			{
				Index=(int)TermComm[ptr+1]-97;
				Charger_Fan_State(Index,1);
				sprintf(output, "\nSTM >> Charger Fan for Bay:%d OFF", Index+1);
				Serial_print(output);
				SIPO_Update();
			}

			else
			Serial_print("\nSTM >> Invalid Bay Selected\n");

		}

	if(strstr(TermComm,"bfon"))
			{

				if(TermComm[ptr+1]>='a'&&TermComm[ptr+1]<='h')
				{
					Index=(int)TermComm[ptr+1]-97;
					Battery_Fan_State(Index,0);
					sprintf(output, "\nSTM >> Battery Fan for Bay:%d ON", Index+1);
					Serial_print(output);
					SIPO_Update();
				}

				else
				Serial_print("\nSTM >> Invalid Bay Selected\n");

			}

	if(strstr(TermComm,"bfoff"))
			{

				if(TermComm[ptr+1]>='a'&&TermComm[ptr+1]<='h')
				{
					Index=(int)TermComm[ptr+1]-97;
					Battery_Fan_State(Index,1);
					sprintf(output, "\nSTM >> Battery Fan for Bay:%d OFF", Index+1);
					Serial_print(output);
					SIPO_Update();
				}

				else
				Serial_print("\nSTM >> Invalid Bay Selected\n");

			}

	if(strstr(TermComm,"slon"))
			{

				if(TermComm[ptr+1]>='a'&&TermComm[ptr+1]<='h')
				{
					Index=(int)TermComm[ptr+1]-97;
					Solenoid_State(Index,0);
					sprintf(output, "\nSTM >> Solenoid Unlocked for Bay:%d", Index+1);
					Serial_print(output);
					SIPO_Update();
				}

				else
				Serial_print("\nSTM >> Invalid Bay Selected\n");

			}

	if(strstr(TermComm,"sloff"))
			{

				if(TermComm[ptr+1]>='a'&&TermComm[ptr+1]<='h')
				{
					Index=(int)TermComm[ptr+1]-97;
					Solenoid_State(Index,1);
					sprintf(output, "\nSTM >> Solenoid Locked for Bay:%d", Index+1);
					Serial_print(output);
					SIPO_Update();
				}

				else
				Serial_print("\nSTM >> Invalid Bay Selected\n");

			}

	if(strstr(TermComm,"bcon"))
			{

				if(TermComm[ptr+1]>='a'&&TermComm[ptr+1]<='h')
				{
					Index=(int)TermComm[ptr+1]-97;
					SSR_State(Index,1);
					sprintf(output, "\nSTM >> Charger for Bay:%d ON", Index+1);
					Serial_print(output);
					SIPO_Update();
				}

				else
				Serial_print("\nSTM >> Invalid Bay Selected\n");

			}

	if(strstr(TermComm,"bcoff"))
			{

				if(TermComm[ptr+1]>='a'&&TermComm[ptr+1]<='h')
				{
					Index=(int)TermComm[ptr+1]-97;
					SSR_State(Index,0);
					sprintf(output, "\nSTM >> Charger for Bay:%d OFF", Index+1);
					Serial_print(output);
					SIPO_Update();
				}

				else
				Serial_print("\nSTM >> Invalid Bay Selected\n");

			}

	if(strstr(TermComm,"bmson"))
	{
		if(TermComm[ptr+1]>='a'&&TermComm[ptr+1]<='h')
		{
			Index=(int)TermComm[ptr+1]-97;
			DischargeMOS(Index, CAN_BITRATE, 1);
			sprintf(output, "\nSTM >> BMS ON for Bay:%d", Index+1);
			Serial_print(output);
		}

		else
		Serial_print("\nSTM >> Invalid Bay Selected\n");
	}


}

void Serial_print(char prt[])
{
	HAL_UART_Transmit_IT(&huart1, prt, strlen(prt));
	HAL_Delay(Terminal_Print_Delay);
	HAL_UART_Transmit_IT(&huart2, prt, strlen(prt));
	HAL_Delay(Terminal_Print_Delay);
	HAL_UART_Transmit_IT(&huart4, prt, strlen(prt));
}

void Serial_print_val(int n)
{
	char str[20];
	int size;

	size = sprintf(str, "%d", n);

	HAL_UART_Transmit_IT(&huart1, str, size);
	HAL_Delay(Terminal_Print_Delay);
	HAL_UART_Transmit_IT(&huart2, str, size);
	HAL_Delay(Terminal_Print_Delay);
	HAL_UART_Transmit_IT(&huart4, str, size);
	
}

void Serial_Buffer_Out(char buf[], int len)
{
	HAL_UART_Transmit_IT(&huart1, buf, len);
	HAL_UART_Transmit_IT(&huart2, buf, len);
	HAL_UART_Transmit_IT(&huart4, buf, len);
}

_Bool SerialModeFunction(void)
{
	if(_New_Comm)
	{
		_New_Comm = 0;

		if(SERIAL_LOGIN==0)
		{
			if(strstr(RxBuf1,username))
			{
				SERIAL_LOGIN = 1;
				Serial_print("\nSTM >> User OK");
			}

			else
				//Serial_print("\nSTM >> Login to Access Serial Command...INC_USR");

			ClearTerminal();

		}

		else if(SERIAL_LOGIN==1)
		{
			if(strstr(RxBuf1,password))
				{
				SERIAL_LOGIN = 2;
				Serial_print("\nSTM >> Serial Login Successful");
				}

			else
				{
				//Serial_print("\nSTM >> Login to Access Serial Command...INC_PWRD");
				SERIAL_LOGIN = 0;
				}

			ClearTerminal();
		}

		else if(SERIAL_LOGIN == 2)
		{
			if(AT_MODE)
			{
				if(strstr(RxBuf1,"AT_OFF"))
				{
					AT_MODE=0;
					Serial_print("\nSTM >> Normal Command Mode\n");
					ClearTerminal();
					return 0;
				}

				if(strstr(RxBuf1,"AT+"))
				{
					RxBuf1[Inco_Term_Size]=0x0D;
					HAL_UART_Transmit_IT(&huart6, (char*)RxBuf1, Inco_Term_Size+1);
				}
				else
					Serial_print("\nSTM >> WARNING!! AT Command Mode ON\n");

				ClearTerminal();
			}

			else
			{
				if(strstr(RxBuf1,"AT_ON"))
				{
					AT_MODE = 1;
					Serial_print("\nSTM >> AT Command Mode\n");
					ClearTerminal();
					return 0;
				}

				if(strstr(RxBuf1,"WRITE"))
				{
					for(int i = 0 ; i < 22 ; i++)
						RF_Write[i]=RxBuf1[i];
					RF_WriteFlag=1;
				}

				for(int i = 0 ; i < Inco_Term_Size ; i++)
				{
					if((int)RxBuf1[i]>=65 && (int)RxBuf1[i]<=90)
						TermComm[i]=(char)((int)RxBuf1[i] + 32);
					else
						TermComm[i]=RxBuf1[i];
				}

				ProcessUART_Command();
				ClearTerminal();
			}
		}
	}
}

int SIM_CMD(uint8_t cmd[])
{
	SIM_CLR();
	HAL_UART_Transmit_IT(&huart6, (uint8_t*)cmd, strlen(cmd));
	HAL_Delay(SIM_Command_Delay);
	return 1;
}

void SIM_CMD_CONT(uint8_t cmd[], int byt)
{
	SIM_CLR();
	HAL_UART_Transmit(&huart6, (uint8_t*)cmd, byt, USART_TIMEOUT);
	//HAL_Delay(SIM_Command_Delay_cont);
}

_Bool SIM_RESP(char resp[], uint16_t tmout)
{
	static unsigned long Time;
	Time = HAL_GetTick();

	while(!(strstr(MODEM_RxBuffer, resp)||strstr(MODEM_RxBuffer,"not allowed")))
	{
		LED_HB(0xFC5003,2,500);

		if(HAL_GetTick() - Time > tmout || strstr(MODEM_RxBuffer,"ERROR"))
		{
			Time = HAL_GetTick();
			while(HAL_GetTick()-Time<800)
			{
				Set_LED(255,0,0);
				WS2812_Send();
			}
			return 0;
		}
		WDT_Reset();
	}

	Time = HAL_GetTick();
	while(HAL_GetTick()-Time<200)
	{
		Set_LED(20,255,0);
		WS2812_Send();
	}
	return 1;
}

int SIM_RESP_NoWait(char resp[], int tmo)
{
	static unsigned long Time;
	static _Bool state=0;

	if(state==0)
	{
		Time = HAL_GetTick();
		state=1;
	}

	if(strstr(MODEM_RxBuffer,resp))
		{

		state=0;
		return 1;
		}

	else if(strstr(MODEM_RxBuffer,"error")||(HAL_GetTick()-Time > tmo))
	{
		sprintf("\nSTM >> %s",MODEM_RxBuffer);
		state=0;
		return -1;
	}

	return 0;
}


_Bool SIM_RESP2(char resp1[], char resp2[], uint16_t tmout)
{
	static unsigned long Time;
	Time = HAL_GetTick();

	while(!(strstr(MODEM_RxBuffer, resp1)||strstr(MODEM_RxBuffer,"not allowed")||strstr(MODEM_RxBuffer, resp2)))
	{
		if(HAL_GetTick() - Time > tmout || strstr(MODEM_RxBuffer,"ERROR"))
		{
			Time = HAL_GetTick();
			return 0;
		}

		if(SYS_LED)
			LED_HB(0xFC5003,2,500);
		WDT_Reset();
	}

	return 1;
}

_Bool SIM_RESP3(char resp1[], char resp2[], char resp3[], unsigned long tmout)
{
	static unsigned long Time;
	Time = HAL_GetTick();

	while(!(strstr(MODEM_RxBuffer, resp1)||strstr(MODEM_RxBuffer,"not allowed")||strstr(MODEM_RxBuffer, resp2)||strstr(MODEM_RxBuffer,resp3)))
	{
		if(HAL_GetTick() - Time > tmout || strstr(MODEM_RxBuffer,"ERROR"))
		{
			Time = HAL_GetTick();
			return 0;
		}
		if(SYS_LED)
			LED_HB(0xFC5003,2,500);
		WDT_Reset();
	}

	return 1;
}

void SIM_CLR(void)
{
	memset(MODEM_RxBuffer, '\0', BUF_SIZE);
	RxPointer=0;
}

void ClearTerminal(void)
{
	memset(TermComm,'0',TBUF_SIZE);
	memset(RxBuf1,'0',TBUF_SIZE);
}
