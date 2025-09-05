/*
 * FICS_JSON_Lib.c
 *
 *  Created on: Mar 30, 2022
 *      Author: Atm
 */

#include <Kiosk_Config.h>

extern char IMEI[16], CSQ[2];
extern GPS_Struct GPS_Data;
extern TIME_Struct TIME_Data;
extern _Bool PISO_DOOR_States[];
extern int Soc[8], Current, Load_Status, Cycles;
extern float Voltage, maximum;

extern _Bool LockStates[];
extern RESP_Struct RespAPI;;
extern _Bool ModeStatus;
extern _Bool AppDoorOpenReq, RFID_Request;
extern char UID_Send[];

char Mode_Status[]="00";

void CreateJsonString(JSON_Struct *json)
{
	json->size=0;
	memset(json->JsonString,'\0',JSON_SIZE);

	strcpy(json->JsonString, "{\n");
	json->size=2;
}

void AddJsonKeyValue(JSON_Struct *json, char label[], int value)
{
	char String[5];
	int temp=value;
	uint8_t size=0;

	size=sprintf(String, "%d", value);

	if(json->size > 2)
		strncat(json->JsonString, ",\n",2);

	strncat(json->JsonString, "\"",1);
	strncat(json->JsonString, label, strlen(label));
	strncat(json->JsonString, "\":",2);
	strncat(json->JsonString, String, size);

	if(json->size > 2)
		json->size=json->size+strlen(label)+size+5;
	else
		json->size=json->size+strlen(label)+size+4;
}

void AddJsonKeyFloat(JSON_Struct *json, char label[], float value, int res)
{
	char String[10];
	uint8_t size=0;

	size=FloatToString(String,value);

	if(json->size > 2)
		strncat(json->JsonString, ",\n",2);

	strncat(json->JsonString, "\"",1);
	strncat(json->JsonString, label, strlen(label));
	strncat(json->JsonString, "\":",2);
	strncat(json->JsonString, String, size);

	if(json->size > 2)
		json->size=json->size+strlen(label)+size+5;
	else
		json->size=json->size+strlen(label)+size+4;
}

void AddJsonKeyString(JSON_Struct *json, char label[], char value[], int16_t byt)
{
	if(json->size > 2)
		strncat(json->JsonString, ",\n",2);

	strncat(json->JsonString, "\"",1);
	strncat(json->JsonString, label, strlen(label));
	strncat(json->JsonString, "\":\"",3);
	strncat(json->JsonString, value, byt);
	strncat(json->JsonString,"\"",1);

	if(json->size > 2)
		json->size=json->size+strlen(label)+byt+7;
	else
		json->size=json->size+strlen(label)+byt+6;
}

void EndJsonString(JSON_Struct *json)
{
	strncat(json->JsonString,"\n}\r",3);

	json->size+=2;
}

void SerializeNormalJson(JSON_Struct *json, BAT_Struct Bat[])
{
	char outs[100],slot[8],buf[3];
	int size;
	char temp_id[16];

	CreateJsonString(json);
	AddJsonKeyString(json,"kioskId",IMEI,16);

	for(int i = 0 ; i < 8 ; i++)
	{
		if(strlen(Bat[i].ID))
		sprintf(temp_id,"%s",Bat[i].ID);
		else
		sprintf(temp_id,"%d",i+1);

		sprintf(slot,"slot_%d",i+1);

		if(Bat[i].CON_FLAG)
		{
			sprintf(outs, "B%s_%03d_%02d_V", temp_id, Bat[i].SOC, Bat[i].Voltage);
			AddJsonKeyString(json,slot,outs,25);
		}
		else
		{
			AddJsonKeyString(json,slot,"Empty-Slot_000",14);
		}
	}
	EndJsonString(json);
}

//void SerializeNormalJson(JSON_Struct *json, BAT_Struct Bat[])
//{
//	char outs[30],slot[6],buf[3],buf2[2];
//	int size;
//
//	CreateJsonString(json);
//	AddJsonKeyString(json,"kioskId",IMEI,16);
//
//	for(int i = 0 ; i < 6 ; i++)
//	{
//		sprintf(slot,"slot_%d",i+1);
//
//		if(Bat[i].CON_FLAG)
//		{
//	sprintf(buf,"%03d",Bat[i].SOC);
//
//	sprintf(buf2,"%02d",(int)Bat[i].Voltage);
//
//	outs[16]='_';
//	outs[17]=buf[0];
//	outs[18]=buf[1];
//	outs[19]=buf[2];
//	outs[20]='_';
//	outs[21]=buf2[0];
//	outs[22]=buf2[1];
//
//
//	AddJsonKeyString(json,slot,outs,30);
//		}
//		else
//		{
//			AddJsonKeyString(json,slot,"Empty-Slot_000_00",18);
//		}
//	}
//	EndJsonString(json);
//}

void SerializeRFIDJson(JSON_Struct *json, char RFID[])
{
	char GateStat[BAT_SLOTS];
	char DrvID[20];
	int size;

	CreateJsonString(json);
	AddJsonKeyString(json,"kioskId",IMEI,16);

	for(int i = 0 ; i < BAT_SLOTS ; i++)
	{
		if(PISO_DOOR_States[i]==1)
			GateStat[i]='1';
		else
			GateStat[i]='0';
	}
	if(AppDoorOpenReq)
	{
		AddJsonKeyString(json,"Gate_Status",RespAPI.GateStateRec,BAT_SLOTS);
	}
	else
		AddJsonKeyString(json,"Gate_Status",GateStat,BAT_SLOTS);

	if(RFID_Request)
	{
		size = sprintf(DrvID,"0x%02x,0x%02x,0x%02x,0x%02x",UID_Send[0], UID_Send[1], UID_Send[2], UID_Send[3]);
		AddJsonKeyString(json,"Swap_Status",DrvID, size);
	}
	else
		AddJsonKeyString(json,"Swap_Status","0",1);

	EndJsonString(json);
}

int ParseIntJSON(char label[], char JSON[])
{
	char* pos;
	int point=0;
	int digits=0;
	int retVal=0;
	char DigitAr[10];

	pos=strstr(JSON,label);
	point= pos ? pos - JSON : -1;

	if(point==-1)
		return 0;

	while(JSON[point]!=':')
	{
		point++;
		if(point>=strlen(JSON))
			break;
	}

	while(JSON[point]!=','||JSON[point]!='}'||JSON[point]!='\"')
	{
		if(JSON[point]>='0' && JSON[point]<='9')
		{
			DigitAr[digits]=JSON[point];
			digits++;
		}
		point++;

		if(point>=strlen(JSON)||JSON[point]==',')
		{
			break;
		}
	}

	for(int i = 0 ; i < digits ; i++)
	{
		retVal+=(int)(DigitAr[i]-48)*(pow(10,digits-i-1));
	}

	return retVal;
}


_Bool ParseStrJSON(char label[], char JSON[], char Ret[])
{
	char* pos;
	int point=0;
	int ind=0;

	pos=strstr(JSON,label);
	point= pos ? pos - JSON : -1;

	if(point==-1)
		return 0;

	while(JSON[point]!=':')
	{
		point++;
		if(point>=strlen(JSON))
			break;
	}
	while(JSON[point]!='\"')
	{
		point++;
		if(point>=strlen(JSON))
			break;
	}

	point++;

	while(JSON[point]!='\"')
	{
		Ret[ind]=JSON[point];
		point++;
		ind++;

		if(point>=strlen(JSON))
			break;
	}

	return 1;
}
