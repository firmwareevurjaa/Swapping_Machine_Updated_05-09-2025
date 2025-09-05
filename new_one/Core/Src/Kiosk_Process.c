/*
 * FICS_A7672_GPS.c
 *
 *  Created on: Mar 30, 2022
 *      Author: Atm
 */

#include <Kiosk_Config.h>

#define FadeValue 5

extern char RxBuf[BUF_SIZE];
extern int Inco_SIM_Size;
extern _Bool PISO_DOOR_States[BAT_SLOTS];
extern _Bool DOOR_LED_UPDATE[], BatConnectFlag[];
extern BAT_Struct BatStruct[];
unsigned long LED_Update_Time[BAT_SLOTS];
int PSOC[BAT_SLOTS]={0};
_Bool FULL_CHG[BAT_SLOTS]={0};

_Bool LockOpenFlagLED[BAT_SLOTS];
unsigned long LockOpenLEDTimer[BAT_SLOTS];
extern _Bool LockStates[BAT_SLOTS];

int Lumi[BAT_SLOTS];
int LED_Const[BAT_SLOTS];

void DoorLED_UpdateFunction_Fade(void)
{
	uint8_t R,G,B;

	for(int i = 0 ; i < BAT_SLOTS ; i++)
	{
		 if(!BatConnectFlag[i]  && PISO_DOOR_States[i] == 0 && DoorClosedTime[i] <= 300000)
		 {
							        Set_Door_LED(i, 255, 0, 100, 255);  // Pink
							        WS2812_Door_Send(i);
							        continue;
		 }

		
	// char pbuf[250];  // Increase buffer size to accommodate more data
	// sprintf(pbuf, "\nRead piso pins : %d : %d ", i, PISO_DOOR_States[i]);
	// Serial_print(pbuf);

		if(LockStates[i]==1 || PISO_DOOR_States[i]==0)	
		{
			// Serial_print("\n led indication if condition");
			//Set_Door_LED(i, 0, 0, 255, 255);
			if(PISO_DOOR_States[i]==0) //push button is pressed
			{
				R=0;B=255;G=0;
			}
			else
			{
				if(BatConnectFlag[i])
				{
					R=100;G=255;B=0;
				}
				else
				{
					R=255;G=0;B=0;
				}
			}

			if(HAL_GetTick()-LockOpenLEDTimer[i] >= 500)
			{
			if(LockOpenFlagLED[i]==0)
			{
				Set_Door_LED(i, R, G, B, 255);
				LockOpenFlagLED[i]=1;
				LockOpenLEDTimer[i]=HAL_GetTick();
			}
			else
			{
				Set_Door_LED(i, 0, 0, 0, 255);
				LockOpenFlagLED[i]=0;
				LockOpenLEDTimer[i]=HAL_GetTick();
			}
			}
		}

//		else
//		{
//			Serial_print("\n led indication else condition");
//	if(BatConnectFlag[i])
	if(BatConnectFlag[i])
	{
//		Serial_print("\n led indication else condition then if");
//		char test[30];
//		sprintf(test, "\n Battery %d Voltage = %d ",i,(uint8_t)BatStruct[i].Voltage);
//		Serial_print(test);

// 		if ((uint8_t)BatStruct[i].Voltage < 45){
// 			PSOC[i] = 0;
// 		}
// 		else if ((uint8_t)BatStruct[i].Voltage >= 45 && (uint8_t)BatStruct[i].Voltage < 48){
// 			PSOC[i]=1;
// 		}
// 		else if ((uint8_t)BatStruct[i].Voltage >= 48 && (uint8_t)BatStruct[i].Voltage < 51){
// //			Serial_print("\n in orange indication");
// 			PSOC[i]=2;
// 		}
// 		else if ((uint8_t)BatStruct[i].Voltage >= 51 && (uint8_t)BatStruct[i].Voltage < 55){
// //			Serial_print("\n in yellow indication");
// 			PSOC[i]=3;
// 		}
// 		else if ((uint8_t)BatStruct[i].Voltage >= 55 && (uint8_t)BatStruct[i].Voltage < 56){
// //			Serial_print("\n in grean indication");
// 			PSOC[i]=4;
// 		}
// 		else if (BatStruct[i].Voltage >= 56.00 && BatStruct[i].Voltage <= 57.00 ){
// //			Serial_print("\n in test indication");

// 			PSOC[i]=4;

// 		}

// 		 if (BatStruct[i].Voltage != 58.00 && BatStruct[i].SOC==100 ){

// 		//				Serial_print("\n in blue indication");
// //							SSR_State(i,0);
// //							SIPO_Update();
// 							PSOC[i]=6;
// 						}
// 		else if (BatStruct[i].Voltage ==58.00  ){

// 		//				Serial_print("\n in blue indication");

// 						    PSOC[i]=5;
// 						}
// 		else if (BatStruct[i].Voltage > 58.00  ){

// 				//				Serial_print("\n in blue indication");
// 									SSR_State(i,0);
// 									SIPO_Update();
// 								    PSOC[i]=5;
// 								}

// //	 if(PSOC[i] != (BatStruct[i].SOC)/20)
// //	 {
// //		 DOOR_LED_UPDATE[i]=0;
// //		 PSOC[i]=(BatStruct[i].SOC)/20;
// //
// //		 if(BatStruct[i].SOC >= 95)
// //			 PSOC[i]=5;
// //		 else
// //			 FULL_CHG[i]=0;
// //	 }

		if((uint8_t)BatStruct[i].Voltage < 48)	PSOC[i]=2;
		else if((uint8_t)BatStruct[i].SOC < 61)	PSOC[i]=7;
		else if((uint8_t)BatStruct[i].SOC < 81)	PSOC[i]=3;
		else if((uint8_t)BatStruct[i].SOC < 91)	PSOC[i]=4;
		else if((uint8_t)BatStruct[i].SOC < 100)	PSOC[i] = 6;
		else if((uint8_t)BatStruct[i].SOC == 100)	PSOC[i] = 5;
		else	PSOC[i] = 0;
	}
	else
		{PSOC[i]=-1;}


	switch(PSOC[i])
	{
			case -1: Set_Door_LED(i, 255, 0, 0, 255);

					 break;

			case 0 : if(Lumi[i]<=0)
						LED_Const[i]=FadeValue;

					 else if(Lumi[i]>=255)
						LED_Const[i]=-1*FadeValue;

					 Lumi[i]+=LED_Const[i];

					 Set_Door_LED(i, 255, 0, 0, 255);
					 break;

			case 1 : if(Lumi[i]<=0)
						LED_Const[i]=FadeValue;

					else if(Lumi[i]>=255)
						LED_Const[i]=-1*FadeValue;

			 	 	 Lumi[i]+=LED_Const[i];

					 Set_Door_LED(i, 255, 50, 0, Lumi[i]);
					 break;

			case 2 : if(Lumi[i]<=0)
						LED_Const[i]=FadeValue;

			 	 	 else if(Lumi[i]>=255)
			 	 		LED_Const[i]=-1*FadeValue;

					 Lumi[i]+=LED_Const[i];

					 Set_Door_LED(i, 255, 120, 0, Lumi[i]);
					 break;

			case 3 : if(Lumi[i]<=0)
						LED_Const[i]=FadeValue;

					 else if(Lumi[i]>=255)
						 LED_Const[i]=-1*FadeValue;

					Lumi[i]+=LED_Const[i];

					Set_Door_LED(i, 255, 255, 0, Lumi[i]);
					break;

			case 4 : if(Lumi[i]<=0)
						LED_Const[i]=FadeValue;

					 else if(Lumi[i]>=255)
						 LED_Const[i]=-1*FadeValue;

					Lumi[i]+=LED_Const[i];

					Set_Door_LED(i, 0, 255, 0, Lumi[i]);
					break;

			case 5 :

					Set_Door_LED(i, 0, 0, 255, 255);
					break;
			case 6 : 

					Set_Door_LED(i, 0, 255, 0, 255);
					break;
			case 7 : 
					Set_Door_LED(i, 255, 255, 0, 255);
					break;

//			case 5 : if(!FULL_CHG[i])
//					 {
//						Set_Door_LED(i, 0, 255, 0, 255);
//						FULL_CHG[i]=1;
//					 }
//					 break;
			}
//		}

		WS2812_Door_Send(i);

	}
}


//void DoorLED_UpdateFunction_Blink(uint8_t Index)
//{
//	if(BatConnectFlag[Index])
//	{
//		if ((uint8_t)BatStruct[Index].Voltage < 45){
//			PSOC[Index] = 0;
//		}
//		else if ((uint8_t)BatStruct[Index].Voltage >= 45 && (uint8_t)BatStruct[Index].Voltage < 48){
//			PSOC[Index]=1;
//		}
//		else if ((uint8_t)BatStruct[Index].Voltage >= 48 && (uint8_t)BatStruct[Index].Voltage < 51){
//			PSOC[Index]=2;
//		}
//		else if ((uint8_t)BatStruct[Index].Voltage >= 51 && (uint8_t)BatStruct[Index].Voltage < 56){
//			PSOC[Index]=3;
//		}
//		else if ((uint8_t)BatStruct[Index].Voltage >= 56 && (uint8_t)BatStruct[Index].Voltage < 57){
//			PSOC[Index]=4;
//		}
//		else if ((uint8_t)BatStruct[Index].Voltage == 57 ){
//			PSOC[Index]=5;
//			SSR_State(Index,0);
//			SIPO_Update();
//		}


void DoorLED_UpdateFunction_Blink(uint8_t Index)
		{
			if(BatConnectFlag[Index])
			{
//				 if(!BatConnectFlag[Index] && PISO_DOOR_States[Index] == 0 && DoorClosedTime[Index] <= 300000)
//				    {
////				        Set_Door_LED(Index, 255, 105, 180, 255);  // Pink
////				        WS2812_Door_Send(Index);
//				        return;  // Skip other LED logic
//				    }
				if ((uint8_t)BatStruct[Index].Voltage < 45){
					PSOC[Index] = 0;
				}
				else if ((uint8_t)BatStruct[Index].Voltage >= 45 && (uint8_t)BatStruct[Index].Voltage < 48){
					PSOC[Index]=1;
				}
				else if ((uint8_t)BatStruct[Index].Voltage >= 48 && (uint8_t)BatStruct[Index].Voltage < 51){
					PSOC[Index]=2;
				}
				else if ((uint8_t)BatStruct[Index].Voltage >= 51 && (uint8_t)BatStruct[Index].Voltage < 55){
					PSOC[Index]=3;
				}
				else if ((uint8_t)BatStruct[Index].Voltage >= 55 && (uint8_t)BatStruct[Index].Voltage < 56){
					PSOC[Index]=4;
				}
				else if ((uint8_t)BatStruct[Index].Voltage >= 56 && (uint8_t)BatStruct[Index].Voltage < 57){
					PSOC[Index]=5;
				}
				else if (((uint8_t)BatStruct[Index].Voltage >= 57 && (uint8_t)BatStruct[Index].Voltage < 58)||((uint8_t)BatStruct[Index].SOC==100)){
					PSOC[Index]=5;
					SSR_State(Index,0);
					SIPO_Update();
				}
	}


	if(BatConnectFlag[Index] && (uint8_t)BatStruct[Index].Voltage < 57)
	if(HAL_GetTick() - LED_Update_Time[Index] > 1500)
	{
		Set_Door_LED(Index, 0, 0, 0, 0);
		WS2812_Door_Send(Index);

		if(HAL_GetTick() - LED_Update_Time[Index] > 1500 + 200*(6-PSOC[Index]))
		{
			DOOR_LED_UPDATE[Index]=0;
			LED_Update_Time[Index] = HAL_GetTick();
		}
	}

	if(!DOOR_LED_UPDATE[Index])
	{
		if(BatConnectFlag[Index])
		{
			switch(PSOC[Index])
			{
			case 0 : Set_Door_LED(Index, 255, 0, 0, 255);
					 break;

			case 1 : Set_Door_LED(Index, 220, 50, 0, 255);
					 break;

			case 2 : Set_Door_LED(Index, 200, 80, 0, 255);
					 break;

			case 3 : Set_Door_LED(Index, 50, 200, 0, 255);
					 break;

			case 4 : Set_Door_LED(Index, 0, 255, 0, 255);
					 break;

			case 5 :
					Set_Door_LED(Index, 0, 0, 255, 255);
					break;
//			case 5 : if(!FULL_CHG[Index])
//					 {
//						Set_Door_LED(Index, 0, 255, 0, 255);
//						FULL_CHG[Index]=1;
//					 }
//					 break;
			}

			LED_Update_Time[Index] = HAL_GetTick();
		}

		else
			Set_Door_LED(Index, 255, 0, 0, 255);

		WS2812_Door_Send(Index);

		DOOR_LED_UPDATE[Index]=1;
	}
}

float StringToFloat(char string[], int byt)
{
	int index=0, power=0;
	float Flt=0;

	for(int i = 0 ; i < byt ; i++)
	{
		if(string[i]=='.')
		{
			index=i;
			break;
		}
	}

	power=index-1;

	for(int i = 0 ; i < byt ; i++)
	{
		if(i!=index)
		{
		Flt+=(((int)string[i])-48)*pow(10,power);
		power--;
		}
	}
	return Flt;

}

long double DegreeToRadian(float Deg)
{
	return Deg/57.29577951;
}

int FloatToString(char str[], float flt)
{
	int flo;
	int size;

	flo=(flt-(int)flt)*100000;

	if(flt<100)
	size=sprintf(str,"%2d.%05d",(int)flt,flo);
	else
	size=sprintf(str,"%3d.%05d",(int)flt,flo);

	return size;

}

_Bool Get_String_ID(int index, char RES[], char stopChar)
{
	int ini=0;

	if(index==0)
	{
		while(RxBuf[ini]!=' ')
		{
			if(ini > Inco_SIM_Size)
				return 0;

		ini++;
		}

	ini++;

	int start=0;

	while(RxBuf[ini]!=stopChar)
	{
		if(ini > Inco_SIM_Size)
			return 0;

		RES[start]=RxBuf[ini];
		ini++;
		start++;
	}

	return 1;
	}

	else if(index > 0)
	{
		int count = 0;

		while(RxBuf[ini]!=' ')
		{
			if(ini > Inco_SIM_Size)
				return 0;
			ini++;
		}

		while(count<index)
		{
			if(ini > Inco_SIM_Size)
				return 0;

			if(RxBuf[ini]==',')
				count++;

			ini++;
		}

		int start=0;

		while(RxBuf[ini]!=stopChar||RxBuf[ini]!='\r')
		{
			RES[start]=RxBuf[ini];
			ini++;
			start++;

			if(ini > Inco_SIM_Size)
				return 0;
		}
		return 1;
	}

	return 0;
}


