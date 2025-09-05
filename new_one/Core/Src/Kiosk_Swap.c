/*
 * Kiosk_Swap.c
 *
 *  Created on: May 7, 2022
 *      Author: Atm
 */

#include <Kiosk_Config.h>

uint8_t Swap_Stage=0;
//int8_t solenoid_open_time;
int8_t Open_Slot = -1;
uint8_t Max_SOC=0;

_Bool  Bat_Disc_DoorClose=0;
_Bool Solenoid_Flag[BAT_SLOTS]={0};

extern _Bool PISO_DOOR_States[DOOR_IN];
extern _Bool LockStates[];

extern uint8_t PISO_BAT_States[BATT_IN];
extern BAT_Struct BatStruct[];
extern _Bool BatConnectFlag[];
extern char RFID_Data[];
extern LockOpenLEDTimer[];
char nbuf[50];
char debugBuf[50];
//char debugBuf[128];
uint8_t Door_Open_Count;
uint32_t DoorClosedTime[BAT_SLOTS] = {0};


extern char PBatID[BAT_SLOTS][16];

unsigned long SolenoidTimer, DoorTimer, BatteryRemoveTimer;

uint8_t Swap_Function(void)
{

	Door_Open_Count = 0;

	switch(Swap_Stage)
	{
	case 0:

	    for(int i = 0 ; i < BAT_SLOTS ; i++)
	    {
//	         🔹 Add status summary for each bay before handling
	        sprintf(debugBuf, "Bay %d >> Door: %s | Battery: %s",
	                i+1,
	                PISO_DOOR_States[i] ? "Open" : "Closed",
	                BatConnectFlag[i] ? "Connected" : "Not Connected");
	        Serial_print(debugBuf);
	        Serial_print("\n");
	        if(PISO_DOOR_States[i] == 1)
	            Door_Open_Count++;

	        if(BatConnectFlag[i] == 1)
	        {
	            if(PISO_DOOR_States[i] == 0)
	            {
	                if (BatStruct[i].SOC <= 99)
	                {
	                    SSR_State(i, 1);
//	                    DoorLED_UpdateFunction_Fade();
//	                    ChargeMOS(i,500,0);
//	                    ChargeMOS(i,500,0);

//	                    sprintf(debugBuf, "\nSTM >> SSR ON (Normal) for Bay: %d, Battery Max: %.2f", i+1, BatStruct[i].maximum);
//	                    Serial_print(debugBuf);
	                }

	            }
	            else
	            {
	                SSR_State(i, 0);
//	                sprintf(debugBuf, "\nSTM >> SSR OFF: Battery connected, Door open, Bay: %d", i+1);
//	                Serial_print(debugBuf);

	                DIASABLE_SINGLE_CAN(i);

	            }

	            DoorClosedTime[i] = 0;
	        }
	        else  // Battery is not connected
	        {
	            if(PISO_DOOR_States[i] == 0)  // Door is locked
	            {
	                DoorClosedTime[i] += 1000;

	                if(DoorClosedTime[i] <= 300000)  // Within 5 minutes
	                {
	                    SSR_State(i, 1);
//	                    sprintf(debugBuf, "\nSTM >> SSR ON (Fallback) for Bay: %d, Time: %lu ms", i+1, DoorClosedTime[i]);
//	                    Serial_print(debugBuf);
//	                    DoorLED_UpdateFunction_Fade();

	                }
	                else
	                {
	                    SSR_State(i, 0);
//	                    sprintf(debugBuf, "\nSTM >> SSR OFF: >5 min door closed, no battery, Bay: %d", i+1);
//	                    Serial_print(debugBuf);

	                }
	            }
	            else  // Door is open
	            {
	                DoorClosedTime[i] = 0;
	                SSR_State(i, 0);
//	                sprintf(debugBuf, "\nSTM >> SSR OFF: Door open & No battery, Bay: %d", i+1);
//	                Serial_print(debugBuf);
	            }


	        }
	    }
	    SIPO_Update();

	    if(Door_Open_Count != 0)
	        Buzzer(Door_Open_Count, 1000);
	    else
	        Buzzer_OFF();

	    Bat_Disc_DoorClose = 0;
	    break;



	case 1 : for(int i = 0 ; i < BAT_SLOTS ; i++)
	{
		if(BatConnectFlag[i])
		{
			if((uint8_t)BatStruct[i].Voltage > 56)
			{
				Max_SOC = 95;
				Open_Slot = i;
				Swap_Stage = 2;
			}
		}
	}

	if(Max_SOC < 90)
	{
		Open_Slot = -1;
		Swap_Stage = 0;
		if(SERIAL_DEBUG)
			Serial_print("\nSTM >> No Swappable Battery Found...");
	}
	break;

	case 2 :
		if(!Solenoid_Flag[Open_Slot])
		{
			Solenoid_State(Open_Slot,0);
			Solenoid_Flag[Open_Slot]=1;
			SSR_State(Open_Slot,0);
			SIPO_Update();
			if(SERIAL_DEBUG)
			{
				sprintf(nbuf, "\nSTM >> Solenoid Lock Open for Bay : %d", Open_Slot+1);
				Serial_print(nbuf);
			}
			SolenoidTimer=HAL_GetTick();
		}

		if(Solenoid_Flag[Open_Slot])
		{
			if(PISO_DOOR_States[Open_Slot]==1)
			{
				DoorTimer = HAL_GetTick();
				Solenoid_State(Open_Slot,1);
				SIPO_Update();
				Solenoid_Flag[Open_Slot]=0;
				Swap_Stage=3;

				if(SERIAL_DEBUG)
				{
					sprintf(nbuf, "\nSTM >> Door Open Event on Bay : %d", Open_Slot+1);
					Serial_print(nbuf);
				}
				Buzzer_OFF();
			}

			if(HAL_GetTick() - SolenoidTimer > SOLENOID_MAX_TIMEOUT)
			{
				Solenoid_State(Open_Slot,1);
				SIPO_Update();
				Solenoid_Flag[Open_Slot]=0;
				Swap_Stage=0;

				if(SERIAL_DEBUG)
				{
					sprintf(nbuf, "\nSTM >> Solenoid Lock Timeout for Bay : %d", Open_Slot+1);
					Serial_print(nbuf);
					Serial_print("\nSTM >> Swapping Failed");
				}
				Buzzer_OFF();
			}
			else
			{
				Buzzer(1, 3000);
			}
		}
		break;

	case 3 : 	 if(HAL_GetTick()-DoorTimer > DOOR_MAX_TIMEOUT)
	{
		Buzzer(3,1000);
	}

	else
		Buzzer_OFF();

	if(PISO_DOOR_States[Open_Slot]==0)
	{
		if(SERIAL_DEBUG)
		{
			sprintf(nbuf,"\nSTM >> Bay %d Door Closed... Swap Interrupted...",Open_Slot+1);
			Serial_print(nbuf);
		}
		Swap_Stage=0;
	}

	if(BatConnectFlag[Open_Slot]==0)
	{
		Swap_Stage=4;
		Buzzer_OFF();
		BatteryRemoveTimer = HAL_GetTick();
	}
	break;

	case 4 : 	if(HAL_GetTick() - BatteryRemoveTimer > BAT_RECONNECT_TIMEOUT && Bat_Disc_DoorClose==0)
		Buzzer(1,2000);

	if(BatConnectFlag[Open_Slot]==1)
	{
		int counter=0;

		for(int i = 1 ; i < 16 ; i++)
			if(BatStruct[Open_Slot].ID[i]==PBatID[Open_Slot][i])
				counter++;

		if(counter<15)
		{
			Buzzer_OFF();
			Swap_Stage=5;
			DoorTimer=HAL_GetTick();
			if(SERIAL_DEBUG)
				Serial_print("\nSTM >> New Battery Detected... Please Close Bay Door..");
		}
		else
		{
			Buzzer_OFF();
			Swap_Stage=5;
			DoorTimer=HAL_GetTick();
			if(SERIAL_DEBUG)
				Serial_print("\nSTM >> Old Battery Reinserted... Swapping Fail...Please Close Bay Door");
		}
	}

	if(PISO_DOOR_States[Open_Slot]==0)
	{
		Bat_Disc_DoorClose=1;

		if(SERIAL_DEBUG)
			Serial_print("\nSTM >> Bay Door Closed without Battery Insertion...");

		Buzzer(3,500);
	}
	break;

	case 5 :  if(PISO_DOOR_States[Open_Slot]==0)
	{
		Swap_Stage = 0;
		memset(RFID_Data,'\0',16);
		if(SERIAL_DEBUG)
			Serial_print("\nSTM >> Door Closed OK");
	}
	if(HAL_GetTick() - DoorTimer > DOOR_MAX_TIMEOUT)
	{
		Buzzer(3,1000);
	}
	else
		Buzzer_OFF();
	break;

	case 10 : 	  if(SERIAL_DEBUG)
		Serial_print("\nSTM >> Master Key Detected... Opening All Gates..");

	for(int i = 0 ; i < BAT_SLOTS ; i++)
	{
//		ChargeMOS(i,500,0);
		Door_Open_Count++;
		Solenoid_State(i,0);
		SSR_State(i,0);
		HAL_Delay(Solenoids_Delay);
		SIPO_Update();
		if(SERIAL_DEBUG)
		{
			sprintf(nbuf, "\nSTM >> Solenoid Lock Open for Bay : %d", i+1);
			Serial_print(nbuf);
		}
	}



	Swap_Stage = 11;
	SolenoidTimer = HAL_GetTick();

	break;

	case 11 :

		for(int i = 0 ; i < BAT_SLOTS ; i++)
	{
		Solenoid_State(i, 1);
		if(PISO_DOOR_States[i]==1 || LockStates[i]==1)
			Door_Open_Count++;
	}

	if(Door_Open_Count==0)
	{
		Swap_Stage=0;
		for(int i = 0 ; i < BAT_SLOTS ; i++)
			LockOpenLEDTimer[i]=0;
	}

	else
	{
		if(HAL_GetTick() - SolenoidTimer > 60000)
			Buzzer(1,3000);
		else
			Buzzer_OFF();
	}

	break;

	case 20 : 
	uint8_t max_index = 10;
	int max_vol = 0;
	int max_soc = 0;

	for(int i = 0 ; i < BAT_SLOTS ; i++)
	{
		if(BatStruct[i].CON_FLAG)
		{
			if(BatStruct[i].SOC > max_soc && BatStruct[i].Voltage > 51 && BatStruct[i].SOC > 95)
			{
				max_vol = BatStruct[i].Voltage;
				max_soc = BatStruct[i].SOC;
				max_index = i;
			}
		}
	}
	if(max_index < 8)
	{
		Solenoid_State(max_index, 0);
		SIPO_Update();
		sprintf(nbuf, "\nSTM >> Solenoid Lock Open for Bay : %d, max vol : %d, max soc : %d", max_index+1, max_vol, max_soc);
		HAL_Delay(1000);
		Solenoid_State(max_index, 1);

		Serial_print(nbuf);
	}
	else
	{
		Serial_print("\nNo bat detected");
	}
	SIPO_Update();
	Swap_Stage=0;
	break;
	}


	return Swap_Stage;

}
