/*
 * FICS_A7672_GPRS.c
 *
 *  Created on: Mar 30, 2022
 *      Author: Atm
 */

#include <Kiosk_Config.h>

#define MAX_HTTP_RETRY 3

_Bool _Upload=0;
extern char RxBuf[], MODEM_RxBuffer[];
extern int Inco_SIM_Size;
extern BAT_Struct BatStruct[];
extern char CSQ[2];
char buf[512], HTTP_POST_RESP[256], HTTP_Act[30];
int pointer=0,idx=0;
extern int MODEM_STATE;

char json_show[1000];

//added by vinay
unsigned long lastPostTime = 0;
//------------


int HTTP_LOOP(int Mode, char URL[], char HTTP_Read[], JSON_Struct *JSON)
{
	HAL_Delay(2000);
	static int step=0;
	static int retry=0;
	int response, size;
	static unsigned long Time;
	char HTTP_URL[100];
	char HTTP_Data[100];
	int Resp_Digit_Count=0;
	uint16_t Resp_Size=0;
	static int P_Mode=0;

	if(P_Mode!=Mode)
	{
		P_Mode = Mode;
		step=0;
		SIM_CMD(SIM_HTTP_TERMINATE);
	}

	switch(step)
	{

	case 0:	Time = HAL_GetTick();
	SIM_CMD(SIM_CPIN);
	step++;
	break;

	case 1: response = SIM_RESP_NoWait("CPIN: READY",2000);
	if(response==1)
	{
		if(SERIAL_DEBUG)
			Serial_print("\nSTM >> Initialize OK..");
		SIM_CMD(SIM_HTTP_INIT);
		step++;
	}
	else if(response == -1)
	{
		SIM_CMD(SIM_HTTP_TERMINATE);
		Serial_print("\nSTM >> MODEM Issue...Please Verify...");

		MODEM_STATE=0;
		step = 0;
		return -1;
	}
	break;


	case 2: size = sprintf(HTTP_URL,"AT+HTTPPARA=\"URL\",\"%s\"\r\n\r",URL);
	SIM_CMD(HTTP_URL);

	sprintf(json_show,"\n url %s", HTTP_URL);
	Serial_print(json_show);
	step++;
	break;

	case 3: response = SIM_RESP_NoWait("OK",HTTP_RESP_TIMEOUT);

	if(response == 1)
	{
		if(SERIAL_DEBUG)
			Serial_print("\nSTM >> URL OK..");
		step++;
		retry=0;
	}

	else if(response == -1)
	{
		if(SERIAL_DEBUG)
			Serial_print("\nSTM >> URL Fail..");
		step=0;
		SIM_CMD(SIM_HTTP_TERMINATE);
		return -1;
	}
	break;

	case 4: SIM_CMD(SIM_HTTP_CONTENT);
	step++;
	break;

	case 5: response = SIM_RESP_NoWait("OK",HTTP_RESP_TIMEOUT);

	if(response == 1)
	{
		if(SERIAL_DEBUG)
			Serial_print("\nSTM >> Content OK..");
		step++;
		retry=0;
	}

	else if(response == -1)
	{

		if(SERIAL_DEBUG)
			Serial_print("\nSTM >> Content Fail..");
		step=0;
		SIM_CMD(SIM_HTTP_TERMINATE);
		return -1;
	}
	break;
//--------------------------------------------------------------------------------------------Commented by vinay-----------------------------------------------------------------------------

	case 6:
		SIM_Get_CSQ(CSQ);

	if(Mode==1)
		SerializeNormalJson(JSON, BatStruct);

	else if(Mode==2)
		SerializeRFIDJson(JSON, "0");

	size = sprintf(HTTP_Data, "AT+HTTPDATA=%d,%d\r", JSON->size, HTTP_TIMEOUT);

	if(SHOW_JSON)
	{
		sprintf(json_show,"\nJSON : %d bytes\n%s",JSON->size,JSON->JsonString);
		Serial_print(json_show);
		Serial_print("\n ... \n");
		Serial_print(HTTP_Data);
	}


	SIM_CMD(HTTP_Data);
	step = 7;

	break;
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//----------------------------------------------------------------------Added by vinay---------------------------------------------------------------------------------------------
//	case 6:
//	    SIM_Get_CSQ(CSQ);
//
//	    if (Mode == 1)
//	        SerializeNormalJson(JSON, BatStruct);
//	    else if (Mode == 2)
//	        SerializeRFIDJson(JSON, "0");
//
//	    unsigned long currentTime = HAL_GetTick();
//	    unsigned long diff = currentTime - lastPostTime;
//	    lastPostTime = currentTime;
//
//	    float freqHz = (diff > 0) ? 1000.0f / diff : 0;
//
//	    size = sprintf(HTTP_Data, "AT+HTTPDATA=%d,%d\r", JSON->size, HTTP_TIMEOUT);
//
//	    if (SHOW_JSON)
//	    {
//	        sprintf(json_show, "\n[STM] JSON : %d bytes\n%s", JSON->size, JSON->JsonString);
//	        Serial_print(json_show);
//
//	        sprintf(json_show, "\n[STM] Time since last POST: %lu ms (~%.2f Hz)", diff, freqHz);
//	        Serial_print(json_show);
//
//	        Serial_print("\n ... \n");
//	        Serial_print(HTTP_Data);
//	    }
//
//	    SIM_CMD(HTTP_Data);
//	    step = 7;
//	    break;
//------------------------------------------------------------------------------------------------------------------------------------------------------
	case 7: 
	response =	SIM_RESP_NoWait("DOWNLOAD", HTTP_RESP_TIMEOUT);
	if(response == 1)
	{
		if(SERIAL_DEBUG)
			Serial_print("\nSTM >> Data OK..");
		step++;
		retry=0;
	}

	else if(response == -1)
	{
		if(SERIAL_DEBUG)
			Serial_print("\nSTM >> Data Fail..");
		step=0;
		SIM_CMD(SIM_HTTP_TERMINATE);
		return -1;
	}
	break;

	case 8: SIM_CMD(JSON->JsonString);
	step++;
	break;

	case 9: response = SIM_RESP_NoWait("OK",HTTP_DATA_TIMEOUT);

	if(response == 1)
	{
		if(SERIAL_DEBUG)
			Serial_print("\nSTM >> JSON OK..");
		step++;
		retry=0;
	}

	else if(response == -1)
	{

		if(SERIAL_DEBUG)
			Serial_print("\nSTM >> JSON Fail..");
		step=0;
		SIM_CMD(SIM_HTTP_TERMINATE);
		return -1;
	}
	break;

	case 10: SIM_CMD(SIM_HTTP_POST);
	step++;
	break;

	case 11: response = SIM_RESP_NoWait("OK",HTTP_RESP_TIMEOUT);

	if(response == 1)
	{
		if(SERIAL_DEBUG)
			Serial_print("\nSTM >> JSON Post OK..");
		step++;
		retry=0;
	}

	else if(response == -1)
	{
		if(SERIAL_DEBUG)
			Serial_print("\nSTM >> HTTP POST FAIL..");
		step=0;
		SIM_CMD(SIM_HTTP_TERMINATE);
		return -1;
	}
	break;
//-------------------------------------------------------------------Commented by Vinay----------------------------------------------------------------------------------------------------------
//	case 12: response = SIM_RESP_NoWait("+HTTPACTION: 1,",HTTP_DATA_TIMEOUT);
//
//	if(response == 1)
//	{
//		idx=0;
//		pointer = 0;
//
//		for(int i = 0 ; i < 2 ; i++)
//		{
//			while(MODEM_RxBuffer[idx]!='+')
//			{
//				idx++;
//				if(idx>=Inco_SIM_Size)
//					break;
//			}
//			idx++;
//		}
//
//		while(pointer<17)
//		{
//			HTTP_Act[pointer]=MODEM_RxBuffer[idx];
//			pointer++;
//			idx++;
//		}
//
//		sprintf(buf, "\nSTM >> Return code : %s", HTTP_Act);
//		Serial_print(buf);
//
//		if(HTTP_Act[14]!='2')
//		{
//			Serial_print("\nSTM >> Post Failed...");
//			SIM_CMD(SIM_HTTP_TERMINATE);
//			step=0;
//			return -1;
//		}
//
//		if(SERIAL_DEBUG)
//			Serial_print("\nSTM >> Post OK...");
//
//		step++;
//		retry=0;
//	}
//
//	else if(response == -1)
//	{
//		if(SERIAL_DEBUG)
//			Serial_print("\nSTM >> Post Fail..");
//		step=0;
//		SIM_CMD(SIM_HTTP_TERMINATE);
//		return -1;
//	}
//	break;
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//------------------------------------------------------------------Added By Vinay--------------------------------------------------------------------------------------------------------------
	case 12:
	    response = SIM_RESP_NoWait("+HTTPACTION:", HTTP_DATA_TIMEOUT);
	    if (response == 1)
	    {
	        char *resp = strstr((char*)MODEM_RxBuffer, "+HTTPACTION: ");
	        if (resp)
	        {
	            int method, status, length;
	            if (sscanf(resp, "+HTTPACTION: %d,%d,%d", &method, &status, &length) == 3)
	            {
	                sprintf(buf, "\nSTM >> Return code : HTTPACTION: %d,%d,%d", method, status, length);
	                Serial_print(buf);

	                if (status < 200 || status >= 300)
	                {
	                    Serial_print("\nSTM >> Post Failed...");
	                    SIM_CMD(SIM_HTTP_TERMINATE);
	                    step = 0;
	                    return -1;
	                }

	                if (SERIAL_DEBUG)
	                    Serial_print("\nSTM >> Post OK...");

	                step++;
	                retry = 0;
	            }
	            else
	            {
	                Serial_print("\nSTM >> HTTPACTION parse error...");
	                step = 0;
	                SIM_CMD(SIM_HTTP_TERMINATE);
	                return -1;
	            }
	        }
	        else
	        {
	            Serial_print("\nSTM >> HTTPACTION not found...");
	            step = 0;
	            SIM_CMD(SIM_HTTP_TERMINATE);
	            return -1;
	        }
	    }
	    else if (response == -1)
	    {
	        Serial_print("\nSTM >> Post Fail..");
	        step = 0;
	        SIM_CMD(SIM_HTTP_TERMINATE);
	        return -1;
	    }
	    break;
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	case 13: SIM_CMD(SIM_HTTP_READ);
	step++;
	break;

	case 14: response = SIM_RESP_NoWait("+HTTPREAD:",HTTP_RESP_TIMEOUT);

	if(response == 1)
	{
		idx=0;
		pointer=0;

		while(MODEM_RxBuffer[idx]!=':')
		{
			idx++;
			if(idx>=Inco_SIM_Size)
				break;
		}

		idx+=2;
		pointer=idx;
		while(MODEM_RxBuffer[pointer]!='\r')
		{

			if(MODEM_RxBuffer[pointer]>='0'||MODEM_RxBuffer[pointer]<='9')
				Resp_Digit_Count++;

			else
				break;

			pointer++;
			if(pointer>=Inco_SIM_Size)
				break;
		}

		for(int i = 0 ; i < Resp_Digit_Count ; i++)
		{
			Resp_Size+=((int)MODEM_RxBuffer[idx+i]-48)*pow(10,Resp_Digit_Count-1-i);
		}

		idx=idx+Resp_Digit_Count+2;

		pointer=idx;

		for(int i = 0 ; i < Resp_Size ; i++)
			HTTP_POST_RESP[i]=MODEM_RxBuffer[idx+i];

		strncpy(HTTP_Read, HTTP_POST_RESP, Resp_Size);

		sprintf(buf,"\nSTM >> %d bytes from Server : %s", Resp_Size, HTTP_Read);
		Serial_print(buf);


		step=0;

		SIM_CMD(SIM_HTTP_TERMINATE);
		return 1;
	}

	else if(response == -1)
	{
		if(SERIAL_DEBUG)
			Serial_print("\nSTM >> Read Fail...");
		SIM_CMD(SIM_HTTP_TERMINATE);
		step=0;
		return -1;
	}
	}

	if(HAL_GetTick() -Time > HTTP_POST_TIMEOUT)
	{
		step = 0;
		SIM_CMD(SIM_HTTP_TERMINATE);
		return -1;
	}
	return 0;
}

/*
_Bool HTTP_INIT(char URL[])
{
	static int step=0;
	int response;
	static unsigned long Time;

	if(step==0)
	{
		Time = HAL_GetTick();
		SIM_CMD(SIM_HTTP_INIT);
		step=1;
	}
	if(step==1)
	{
		response = SIM_RESP_NoWait("OK");

		if(response==1)
		{
			step=0;
			return 1;
		}
		else if(response == -1)
		{
			if(SERIAL_DEBUG)
			Serial_print("\nSTM >> HTTP INIT FAIL\n");
			return 0;
		}
	}

	if(HAL_GetTick() - Time > HTTP_INIT_TIMEOUT)
		step=0;

	return 0;
}

_Bool HTTP_CONNECT(char URL[])
{
	char HTTP_URL[100];
	int size, response;
	static int step=0;
	static unsigned long Time;

	size = sprintf(HTTP_URL,"AT+HTTPPARA=\"URL\",\"%s\"\r\r\n",URL);

	if(step==0)
		{
		Time = HAL_GetTick();
		SIM_CMD_CONT(HTTP_URL,size);
		step=1;
		}

	if(step==1)
	{
		response = SIM_RESP_NoWait("OK");

	if(response == 1)
		step=2;

	else if(response == -1)
	{
		step=0;
		if(SERIAL_DEBUG)
		Serial_print("\nSTM >> HTTP URL FAIL\n");
		return 0;
	}
	}

	if(step==2)
		{
		SIM_CMD(SIM_HTTP_CONTENT);
		step=3;
		}

	if(step==3)
	{
		response = SIM_RESP_NoWait("OK");

	if(response == 1)
		{
		step=0;
		return 1;
		}

	else if(response == -1)
		{
		step=0;
			if(SERIAL_DEBUG)
			Serial_print("\nSTM >> HTTP CONTENT FAIL\n");
		return 0;
		}
	}
if(HAL_GetTick() - Time > HTTP_DATA_TIMEOUT)
	step=0;

		return 0;
}

_Bool HTTP_POST(char HTTP_Read[])
{
	char HTTP_Data[30];
	int size;
	int response;
	static int step=0;
	static unsigned int Time;
	JSON_Struct JSON_OUT;

	if(step==0)
	{
	Time = HAL_GetTick();

	SIM_Get_CSQ(CSQ);

	SerializeJson(&JSON_OUT, Battery);

	if(SERIAL_DEBUG)
		{
		Serial_print("\nJSON String : \n\n");
		Serial_Buffer_Out(JSON_OUT.JsonString,JSON_OUT.size);
		Serial_print("\n\n\n\r");
		}

	size = sprintf(HTTP_Data, "AT+HTTPDATA=%d,%d\r", JSON_OUT.size, HTTP_TIMEOUT);

	 SIM_CMD(HTTP_Data);
	 step=1;
	}

	if(step==1)
	{
		response =	SIM_RESP_NoWait("DOWNLOAD");


	if(response == 1)
		step=2;
	else if(response == -1)
	 {
		step=0;
		 if(SERIAL_DEBUG)
			 Serial_print("\nSTM >> HTTP DATA FAIL\n");
		 return 0;
	 }
	}

	if(step==2)
	 {
		SIM_CMD(JSON_OUT.JsonString);
		step=3;
	 }

	if(step==3)
	{
		response = SIM_RESP_NoWait("OK");

		if(response == 1)
			step=4;

		else if(response == -1)
		 {
			 step=0;
			 if(SERIAL_DEBUG)
				 Serial_print("\nSTM >> HTTP JSON FAIL\n");
			 return 0;
		 }
	}

	if(step==4)
	 {
		SIM_CMD(SIM_HTTP_POST);
		step=5;
	 }

	if(step==5)
	{
		response = SIM_RESP_NoWait("OK");

		if(response == 1)
			step=6;

		else if(response == -1)
		 {
			 step=0;
			 if(SERIAL_DEBUG)
				 Serial_print("\nSTM >> HTTP POST FAIL\n");
			 return 0;
		 }
	}

	if(step==6)
	{
		response = SIM_RESP_NoWait("+HTTPACTION: 1,20");

		if(response == 1)
			step=7;

		else if(response == -1)
		 {
			step=0;
			 if(SERIAL_DEBUG)
				 Serial_print("\nSTM >> HTTP POST FAIL\n");
			 return 0;
		 }
	}

	if(step==7)
	 {
		SIM_CMD(SIM_HTTP_READ);
		step=8;
	 }

	if(step==8)
	{
		response = SIM_RESP_NoWait("+HTTPREAD:");

		if(response == 1)
			{
			 int pointer,idx=0;

			 while(RxBuf[idx]!=':')
				 idx++;
			 while(RxBuf[idx]!='\n')
				 idx++;

			 pointer = idx+1;

			 while(idx<=Inco_SIM_Size)
			 {
				 HTTP_Read[idx-pointer]=RxBuf[idx];
				 idx++;
				 if(RxBuf[idx]=='\r')
					 break;
			 }
			 step=0;
			return 1;
			}

		else if(response == -1)
		 {
			 if(SERIAL_DEBUG)
				 Serial_print("\nSTM >> HTTP READ FAIL\n");
		 }
	}

	if(HAL_GetTick() - Time > HTTP_POST_TIMEOUT)
{
	step=0;
	return 0;
}

return 0;

}

_Bool GPRS_Upload(JSON_Struct JSON)
{
		static int step=-1;
		char JSON_SZ[3];
		static unsigned long Time;

		if(step==-1)
		{
			Time = HAL_GetTick();
			step=0;
		}

		switch(step){

				case 0:
							 sprintf(JSON_SZ, "%d", JSON.size);

								 SIM_CMD_CONT("AT+HTTPDATA=",12);
								 SIM_CMD_CONT(JSON_SZ,3);
								 SIM_CMD_CONT(",100000",5);
								 SIM_CMD_CONT("\r",1);
								 HAL_Delay(10);
								 step++; break;

				case 1: step+=SIM_Check("DOWNLOAD");
									break;

				case 2: SIM_CMD(JSON.JsonString); step++; break;

				case 3: step+=SIM_Check("OK"); break;

				case 4: SIM_CMD(SIM_HTTP_POST); step++; break;

				case 5: SIM_Check("+HTTPACTION: 1");
							while(!strstr(RxBuf,"+HTTPACTION: 1,2"))
							{
								LED_HB(3,500);

								if(HAL_GetTick() - Time > GPRS_Timeout)
								{
									SIM_CMD(SIM_HTTP_TERMINATE);
									_Upload=0;
									step=-1;
									return 1;
								}
							}
							step++;

							break;
				case 6: SIM_CMD(SIM_HTTP_READ); step++; break;

				case 7: step+=SIM_Check("+HTTPREAD"); HAL_Delay(100); break;

			}

			if(HAL_GetTick()-Time > GPRS_Timeout)
			{
				step=-1;
				_Upload=0;
				return 0;
			}

			else
			{
				if(step<8)
					return 0;
				else
				{
					step=-1;
					return 1;
				}
			}

}

_Bool GPRS_Terminate()
{
			static int step=-1;
			static unsigned long Time;

			if(step==-1)
			{
				Time = HAL_GetTick();
				step=0;
			}

			switch(step)
			{


							case 0: SIM_CMD(SIM_HTTP_TERMINATE); step++; break;

							case 1: step+=SIM_Check("OK"); break;
			}

			if(HAL_GetTick()-Time > GPRS_Timeout)
				{
					step=-1;
					_Upload=0;
					return 0;
				}

				else
				{
					if(step<2)
						return 0;
					else
					{
						step=-1;
						return 1;
					}
				}


}

_Bool GPRS_Start(char URL[], JSON_Struct JSON)
{
	static int step=-1;
	char JSON_SZ[3];
	static unsigned long Time;

	if(step==-1)
	{
		Time = HAL_GetTick();
		step=0;
	}

	switch(step){

		case 4: SIM_CMD(SIM_HTTP_INIT); step++; break;

		case 5: step+=SIM_Check("OK"); break;

		case 6: SIM_CMD(URL); step++; break;

		case 7: step+=SIM_Check("OK"); break;

		case 8: SIM_CMD(SIM_HTTP_CONTENT); step++; break;

		case 9: step+=SIM_Check("OK"); break;

		case 10:
					 sprintf(JSON_SZ, "%d", JSON.size);

						 SIM_CMD_CONT("AT+HTTPDATA=",12);
						 SIM_CMD_CONT(JSON_SZ,3);
						 SIM_CMD_CONT(",100000",5);
						 SIM_CMD_CONT("\r",1);
						 HAL_Delay(10);
						 step++; break;

		case 11: step+=SIM_Check("DOWNLOAD");
							break;

		case 12: SIM_CMD(JSON.JsonString); step++; break;

		case 13: step+=SIM_Check("OK"); break;

		case 14: SIM_CMD(SIM_HTTP_POST); step++; break;

		case 15: SIM_Check("+HTTPACTION: 1");
					while(!strstr(RxBuf,"+HTTPACTION: 1,2"))
					{
						LED_HB(3,500);

						if(HAL_GetTick() - Time > GPRS_Timeout)
						{
							SIM_CMD(SIM_HTTP_TERMINATE);
							_Upload=0;
							step=-1;
							return 1;
						}
					}
					step++;

					break;


		case 16: SIM_CMD(SIM_HTTP_READ); step++; break;

		case 17: step+=SIM_Check("+HTTPREAD"); HAL_Delay(100); break;

		case 18: SIM_CMD(SIM_HTTP_TERMINATE); step++; break;

		case 19: step+=SIM_Check("OK"); break;
	}

	if(HAL_GetTick()-Time > GPRS_Timeout)
	{
		step=-1;
		_Upload=0;
		return 0;
	}

	else
	{
		if(step<20)
			return 0;
		else
		{
			step=-1;
			return 1;
		}
	}
}
 */
