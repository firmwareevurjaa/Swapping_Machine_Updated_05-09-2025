/*
 * FICS_A7672_Lib.c
 *
 *  Created on: Mar 30, 2022
 *      Author: Atm
 */


#include <Kiosk_Config.h>
#include<A7672_AT.h>

extern IWDG_HandleTypeDef hiwdg;

char IMEI[16], CSQ[2];
extern char RxBuf[], RxBuf1[], MODEM_RxBuffer[];
extern int Inco_SIM_Size;
char END=(char)26;
int _TimeStamp=0;

_Bool SIM_INIT(void)
{
	SIM_CMD(SIM_CMEE);
	SIM_RESP("OK",GEN_TIMEOUT);

	SIM_Get_IMEI(IMEI);

	SIM_CMD("AT+CGATT?\r");

	if(SIM_RESP("+CGATT:0", GEN_TIMEOUT)){

		SIM_CMD(SIM_CGATT);
	if(!SIM_RESP("OK", GEN_TIMEOUT))
	{
		if(SERIAL_DEBUG)
		Serial_print("\nSTM >> CGATT FAIL\n");
	return 0;
	}
	}

	SIM_CMD(SIM_CGACT);
	if(!SIM_RESP2("OK","PDN ACT",CGACT_TIMEOUT))
	{
		if(SERIAL_DEBUG)
		Serial_print("\nSTM >> CGACT FAIL\n");
	return 0;
	}

	SIM_CMD(SIM_CGDCONT);
	if(!SIM_RESP("OK", GEN_TIMEOUT))
	{
		if(SERIAL_DEBUG)
		Serial_print("\nSTM >> CGDCONT FAIL\n");
	return 0;
	}

	return 1;
}

void Check_Net_Time(void)
{
	SIM_CMD(SIM_LOC_TIME_CHECK);
	if(SIM_RESP("CTZU: 0",GEN_TIMEOUT))
	{
		if(SERIAL_DEBUG)
			{
			Serial_print("\nSTM >> Local Time Zone setting not found...");
			Serial_print("\nSTM >> System Restart with LTZ Setting...");
			}
		SIM_CMD(SIM_SET_LOCAL_TIME);
		HAL_Delay(500);
		NVIC_SystemReset();
	}
	else
	{
		if(SERIAL_DEBUG)
			Serial_print("\nSTM >> LTZ Setting Present...OK");
	}
}

_Bool TIME_INFO(TIME_Struct *time)
{
	unsigned long Time;

	SIM_CMD(SIM_GET_TIME);

	Time = HAL_GetTick();

	while(HAL_GetTick() - Time < TIMEINFO_TIMEOUT)
	{
		if(strstr(MODEM_RxBuffer,"+CCLK:"))
		{
			if(Get_String_ID(0, time->TimeString, '\r'))
				return 1;
			else
				return 0;

		}
	}
	return 0;
}

uint8_t SIM_Get_IMEI(char imei[])
{
	IMEI[0]='K';
	int idx=0;

	SIM_CMD(SIM_GSN_IMEI);

	if(SIM_RESP("+GSN",GENERAL_TIMEOUT))
	{
		while(MODEM_RxBuffer[idx]!='\n')
			{
			idx++;
			if(idx>=Inco_SIM_Size)
				return 0;
			}

		idx++;

		for(int i = 0 ; i < 15 ; i++)
		imei[i+1]=MODEM_RxBuffer[idx+i];

	}

		return 1;
}

uint8_t SIM_Get_CSQ(char csq[])
{

SIM_CMD(SIM_CSQ);

 if(strstr(MODEM_RxBuffer,"+CSQ:"))
 {
		csq[0]=MODEM_RxBuffer[15];
		csq[1]=MODEM_RxBuffer[16];
 }
}

int MODEM_InitNonBlock(void)
{
	static unsigned long Time;
	static int step=-1;
	int resp;
	static int PwrCycle=0;

	switch(step)
	{
		case -1: 	Serial_print("\nSTM >> MODEM Initiating..");
					SIM_CMD(SIM_HTTP_TERMINATE);

					HAL_Delay(3000);
					SIM_CMD("AT\r");
					step++;

					Serial_print(step);
					break;

		case 0: resp = SIM_RESP_NoWait("K",6000);

				if(resp==1)
					{
						Serial_print("\nSTM >> MODEM Power...OK");
						SIM_CMD(SIM_CREG_DIS);
						SIM_CMD(SIM_CPIN);
						step=7;
					}

				else if(resp==-1)
				{
					if(SERIAL_DEBUG)
						Serial_print("\nSTM >> MODEM Powered OFF or Busy...Powering ON...");
					Time = HAL_GetTick();
					Serial_print("\nSTM >> MODEM Power Key Press");
					HAL_GPIO_WritePin(SIM_RST_GPIO_Port, SIM_RST_Pin, 1);
					step++;
				}
				break;

		case 1: if(HAL_GetTick()- Time > 11000)
					{
						HAL_GPIO_WritePin(SIM_RST_GPIO_Port, SIM_RST_Pin, 0);
						Serial_print("\nSTM >> MODEM Power Key Release");
						step++;
						PwrCycle=1;
					}
				break;

		case 2: resp = SIM_RESP_NoWait("ATREADY", 6000);

				if(resp==1)
					{
						Serial_print("\nSTM >> MODEM Ready...OK");
						SIM_CMD(SIM_CPIN);
						step=7;
					}

				else if(resp==-1)
				{
					Serial_print("\nSTM >> MODEM Busy...Power Cycling");
					Time = HAL_GetTick();
					step++;
					HAL_GPIO_WritePin(SIM_RST_GPIO_Port, SIM_RST_Pin, 1);
					Serial_print("\nSTM >> MODEM Power Key Press");
				}
				break;

		case 6: resp = SIM_RESP_NoWait("ATREADY",1000);
				if(resp==1)
					{
						Serial_print("\nSTM >> MODEM Ready...OK");
						step++;
						SIM_CMD(SIM_CPIN);
					}
				else if(resp==-1)
				{
					Serial_print("\nSTM >> MODEM Init Timeout...Check Connection");
					step=-1;
				}
				break;

		case 7:	resp = SIM_RESP_NoWait("CPIN: READY",10000);

				if(resp==1)
				{
					Serial_print("\nSTM >> SIM Ready...OK");
					step++;
				}
				else if(resp==-1)
				{
					Serial_print("\nSTM >> SIM Not Present...System Offline");
					HAL_GPIO_WritePin(SIM_RST_GPIO_Port, SIM_RST_Pin, 1);
					Serial_print("\nSTM >> MODEM Power Key Press");
					Time = HAL_GetTick();
					step=20;
				}

				break;

		case 8: /*if(PwrCycle==0)*/
				SIM_CMD(SIM_CREG_EN);
				Serial_print("\nin step 8");
				step++;
				break;

		case 9: /*if(PwrCycle==0)
					resp = SIM_RESP_NoWait("+CREG: 0,1",1000);
				else*/
			Serial_print("\nin step 9");
					resp = SIM_RESP_NoWait("CREG: 1",6000);

				if(resp==1 || resp == 0)
					step++;

				else if(resp==-1)
					{
						step--;
//						SIM_CMD(SIM_CREG_CHK);
					}


				break;

		case 10: Serial_print("\nSTM >> Network Registered...OK");
				 SIM_CMD(SIM_CMEE);
				 step++;
				 break;

		case 11: SIM_CMD(SIM_CGATT);
				 step++;
				 break;

		case 12:
				 resp = SIM_RESP_NoWait("OK", 10000);
				 if(resp==1)
					 {
					 	 Serial_print("\nSTM >> CGATT...OK");
					 	 step = 15;
					 }
				 else if(resp==-1)
					 {
					 	 Serial_print("\nSTM >> CGATT...Fail");
					 	 step--;
					 }
				 break;

		case 13: SIM_CMD(SIM_CGACT);
				 step++;
				 break;

		case 14: resp=SIM_RESP_NoWait("OK",CGACT_TIMEOUT);
				 if(resp==1)
					 {
					 	 Serial_print("\nSTM >> CGACT...OK");
					 	 step++;
					 }
				 else if(resp==-1)
					 {
					 	 Serial_print("\nSTM >> CGACT...Fail *****");
					 	 step--;
					 }
				 break;

		case 15: SIM_CMD(SIM_CGDCONT);
				 step++;
				 break;

		case 16: resp=SIM_RESP_NoWait("OK",GEN_TIMEOUT);
				 if(resp==1)
				 {
					 Serial_print("\nSTM >> CGDCONT...OK");
					 step=-1;
					 SIM_Get_IMEI(IMEI);
					 return 1;
				 }
				 else if(resp==-1)
				 {
					 Serial_print("\nSTM >> CGDCONT...Fail #####");
					 step--;
				 }
				 break;

		case 20: if(HAL_GetTick() - Time > 4000)
				 {
					step++;
					HAL_GPIO_WritePin(SIM_RST_GPIO_Port, SIM_RST_Pin, 0);
					Serial_print("\nSTM >> MODEM Power Key Release");
					Time = HAL_GetTick();
				 }
				 break;

		case 21: if(HAL_GetTick() - Time > 2000)
				 {
					step=-1;
					PwrCycle=0;
				 }
				 break;

	}
	return 0;
}

_Bool SIM_Restart()
{
	unsigned long Time = HAL_GetTick();

	int counter=0;

	SIM_CMD("AT\r");

	if(SIM_RESP("OK",1000))
	{
		if(SERIAL_DEBUG)
			Serial_print("\nSTM >> MODEM Powered ON...OK");

		SIM_CMD(SIM_CPIN);

		int resp = SIM_RESP("CPIN: READY",6000);

		if(!resp)
			return 0;

		SIM_CMD(SIM_CREG_DIS);

		HAL_Delay(50);

		SIM_CMD(SIM_CREG_CHK);

		resp = SIM_RESP("+CREG: 0,1",AT_RESP_TIMEOUT);

		if(resp)
		{
			if(SERIAL_DEBUG)
				Serial_print("\nSTM >> Network Registered...OK");
			return 1;
		}

		else
		{
			SIM_CMD(SIM_CREG_EN);

			int reg = SIM_RESP("+CREG: 1",NET_REG_TIMEOUT);

			if(reg)
			{
				if(SERIAL_DEBUG)
					Serial_print("\nSTM >> Network Registered...OK");
				return 1;
			}

			else
			{
				PWRGPIO_EN(4000);
				HAL_Delay(2000);
				NVIC_SystemReset();
				return 0;
			}
		}
	}

	else
	{
		if(SERIAL_DEBUG)
			Serial_print("\nSTM >> MODEM Unresponsive or Powered OFF...");

		PWRGPIO_EN(1000);

		if(SIM_RESP("ATREADY",ATREADY_TIMEOUT))
		{
			if(SERIAL_DEBUG)
				Serial_print("\nSTM >> MODEM Ready... Checking Network...");
		}
		else
		{
				if(SERIAL_DEBUG)
					Serial_print("\nSTM >> MODEM Power Issue... System Reset...");

			PWRGPIO_EN(4000);
			NVIC_SystemReset();
		}

	}

	Time = HAL_GetTick();

	int response=0;

	response = SIM_RESP("+CPIN: READY", AT_RESP_TIMEOUT*5);

	SIM_CMD(SIM_CPIN);

	response = SIM_RESP("+CPIN: READY", AT_RESP_TIMEOUT);

	if(!response)
	{
		SIM_CLR();
		if(SERIAL_DEBUG)
			Serial_print("\nSTM >> SIM Not Inserted... Offline Mode...");
		HAL_Delay(3000);

		return 0;
	}

	SIM_CMD(SIM_CREG_EN);

	response = SIM_RESP("+CREG: 1", NET_REG_TIMEOUT);
	SIM_CLR();

	HAL_Delay(3000);

	if(response)
	{
		if(SERIAL_DEBUG)
			Serial_print("\nSTM >> Network Registered...OK");

		SIM_CMD(SIM_CREG_DIS);

		return 1;
	}
	else
	{
		if(SERIAL_DEBUG)
			Serial_print("\nSTM >> Network Registration Timed Out..");
		return 0;
	}
}

void PWRGPIO_EN(int press_dly)
{
	unsigned long time;
	time=HAL_GetTick();

	if(SERIAL_DEBUG)
		Serial_print("\nSTM >> MODEM Power Toggle...");

	HAL_GPIO_WritePin(SIM_RST_GPIO_Port, SIM_RST_Pin, 1);
	Set_LED(10,255,0);
	WS2812_Send();

	time = HAL_GetTick();

		while(HAL_GetTick()-time < press_dly)
		{
			LED_HB(0x00ff00, 5, 500);
			HAL_IWDG_Refresh(&hiwdg);
		}

	HAL_GPIO_WritePin(SIM_RST_GPIO_Port, SIM_RST_Pin, 0);
	HAL_IWDG_Refresh(&hiwdg);

	time=HAL_GetTick();
	while(HAL_GetTick()-time < 2000)
	{
		BSL_Cycle_RGB(1);
		HAL_IWDG_Refresh(&hiwdg);
	}

}
int SSL_confic()
{

int response;
int step=0;
	switch(step)

	{
	case 0:

	SIM_CMD(SIM_SSL_CONFI);
	HAL_Delay(2000);
	step++;

	break;

	case 1:
			if(SERIAL_DEBUG)
			Serial_print(MODEM_RxBuffer);
			step++;
		break;

	case 2:

		SIM_CMD(SIM_SSL_VSION);
			HAL_Delay(2000);
			step++;
		break;

	case 3:
		response = SIM_RESP_NoWait("OK",AT_RESP_TIMEOUT);
				if(response==1)
				{
					if(SERIAL_DEBUG)
						Serial_print(MODEM_RxBuffer);
					step++;
				}
				else if(response == -1)
				{
					Serial_print(MODEM_RxBuffer);
					step=0;
				}
				break;

	case 4:

			SIM_CMD(SIM_SSL_AUTH);
				HAL_Delay(2000);
				step++;
			break;
	case 5:
			response = SIM_RESP_NoWait("OK",AT_RESP_TIMEOUT);
					if(response==1)
					{
						if(SERIAL_DEBUG)
							Serial_print(MODEM_RxBuffer);
						step++;
					}
					else if(response == -1)
					{
						Serial_print(MODEM_RxBuffer);
						step=0;
					}
					break;
		case 6:

				SIM_CMD(SIM_SSL_IGTIME);
					HAL_Delay(2000);
					step++;
				break;
		case 7:
				response = SIM_RESP_NoWait("OK",AT_RESP_TIMEOUT);
						if(response==1)
						{
							if(SERIAL_DEBUG)
								Serial_print(MODEM_RxBuffer);
							step++;
						}
						else if(response == -1)
						{
							Serial_print(MODEM_RxBuffer);
							step=0;
						}
						break;

				case 8:

						SIM_CMD(SIM_SSL_CA);
							HAL_Delay(2000);
							step++;
						break;
				case 9:
						response = SIM_RESP_NoWait("OK",AT_RESP_TIMEOUT);
								if(response==1)
								{
									if(SERIAL_DEBUG)
										Serial_print(MODEM_RxBuffer);
									step++;
								}
								else if(response == -1)
								{
									Serial_print(MODEM_RxBuffer);
									step=0;
								}
								break;

				case 10:

						SIM_CMD(SIM_SSL_CCERT);
							HAL_Delay(2000);
							step++;
						break;
				case 11:
						response = SIM_RESP_NoWait("OK",AT_RESP_TIMEOUT);
								if(response==1)
								{
									if(SERIAL_DEBUG)
										Serial_print(MODEM_RxBuffer);
									step++;
								}
								else if(response == -1)
								{
									Serial_print(MODEM_RxBuffer);
									step=0;
								}
								break;

				case 12:

					SIM_CMD(SIM_SSL_CKEY);
					HAL_Delay(2000);
					step++;
					break;

				case 13:

					response = SIM_RESP_NoWait("OK",AT_RESP_TIMEOUT);
					if(response==1)
					{
						if(SERIAL_DEBUG)
							Serial_print(MODEM_RxBuffer);
						step++;
					}
					else if(response == -1)
					{
						Serial_print(MODEM_RxBuffer);
						step=0;
					}
					break;

				case 14:

				SIM_CMD(SIM_SSL_SNI);
				HAL_Delay(2000);
				step++;
				break;

				case 15:

				response = SIM_RESP_NoWait("OK",AT_RESP_TIMEOUT);
				if(response==1)
				{
					if(SERIAL_DEBUG)
						Serial_print(MODEM_RxBuffer);
					return 1;
				}
				else if(response == -1)
				{
					Serial_print(MODEM_RxBuffer);
					step=0;
				}
				break;


	}
	return -1;

}
