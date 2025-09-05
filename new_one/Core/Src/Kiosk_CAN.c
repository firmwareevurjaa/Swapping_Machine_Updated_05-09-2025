/*
 * FICS_CAN.c
 *
 *  Created on: Apr 1, 2022
 *      Author: Atm
 */

#include <Kiosk_Config.h>

int NTC_Val=0;
float NTC_Temp[6]={0,0,0,0,0,0};
uint8_t valid_count =0;

extern BAT_Struct BatStruct[];

//uint8_t ChgMOSon[]={0,0xFF,0,0xFF,0,0,0,0};   //Charge MOS On/Off CAN Commands
uint8_t ChgMOSon[]={0,0,0,0,0,0,0,0};
uint8_t ChgMOSoff[]={0,0xFF,1,0xFE,0,0,0,0};

uint8_t DisChgMOSon[]={0,0xFF,0,0xFF,0,0,0,0};  //Discharge MOS On/Off CAN Commands
uint8_t DisChgMOSoff[]={1,0xFE,0,0xFF,0,0,0,0};

//
//int Get_CAN_Data(BAT_Struct *BAT, uint8_t Index, int BITR)
//{
//	static int addr = 0x100;
//    uCAN_MSG RxCAN;
//    unsigned long Time;
//    int16_t Cur;
//
//    MCP2515_Select(Index, BITR);
//
//    Time = HAL_GetTick();
//
//    while(addr!=0x199)
//    {
//    	Request_CAN_ID(addr);
//
//    	if(HAL_GetTick()-Time > CAN_REQ_TIMEOUT)
//    		return 0;
//
//    	if(CANSPI_Receive(&RxCAN))
//    	{
//    		if(RxCAN.frame.dlc>1)
//    		switch(RxCAN.frame.id)
//    		{
//    			case 0x100 : BAT->Voltage = (int16_t)RxCAN.frame.data[0]<<8|RxCAN.frame.data[1];
//
//    						 if((RxCAN.frame.data[2]>>7)&0x01)
//								 Cur = -1*(~((uint16_t)RxCAN.frame.data[2]<<8|RxCAN.frame.data[3]))-1;
//							 else
//								 Cur = (int16_t)RxCAN.frame.data[2]<<8|RxCAN.frame.data[3];
//
//    						 BAT->Voltage/=100.00;
//    						 BAT->Current=Cur/100.00;
//    						 addr=0x101;
//    						 break;
//
//    			case 0x101 : BAT->Cycles = (uint16_t)RxCAN.frame.data[2]<<8|RxCAN.frame.data[3];
//    						 BAT->SOC = (uint16_t)RxCAN.frame.data[4]<<8|RxCAN.frame.data[5];
//    						 addr=0x103;
//    						 break;
//
//    			case 0x103 : BAT->DMOS = RxCAN.frame.data[1]>>1 & 0x01;
//    						 BAT->CMOS = RxCAN.frame.data[1] & 0x01;
//    						 addr=0x104;
//    						 break;
//
//    			case 0x104 : BAT->NTC = RxCAN.frame.data[1];
//    						 addr=0x105;
//    						 break;
//
//    			case 0x105 : if(BAT->NTC <=3 )
//    						 {
//    							for(int i = 0 ; i < BAT->NTC ; i++)
//    								BAT->Temp[i]=((int16_t)RxCAN.frame.data[2*i]<<8|RxCAN.frame.data[2*i+1])/100.00;
//
//    							addr = 0x199;
//    						 }
//    										else
//    										{
//    											for(int i = 0 ; i < 3 ; i++)
//    												BAT->Temp[i]=((int16_t)RxCAN.frame.data[2*i]<<8|RxCAN.frame.data[2*i+1])/100.00;
//    										addr=0x106;
//
//    										}
//
//
//    										break;
//
//    			case 0x106 : if(NTC_Val>3)
//    										for(int i = 0 ; i < BAT->NTC-3 ; i++)
//    										BAT->Temp[i+3]=((int16_t)RxCAN.frame.data[2*i]<<8|RxCAN.frame.data[2*i+1])/100.00;
//    										addr=0x199;
//    										break;
//
//    			case 0x400 : BAT->LTime = HAL_GetTick();
//    							break;
//
//    			case 0x401 : BAT->LTime = HAL_GetTick();
//    						break;
//
//    		}
//    	}
//    }
//    addr=0x100;
//    return 1;
//
//}

//
int Get_CAN_Data(BAT_Struct *BAT, uint8_t Index, int BITR)
{
	static int addr = 0x100;
	uCAN_MSG RxCAN;
	unsigned long Time;
	int16_t Cur;

	MCP2515_Select(Index, BITR);
//	snprintf(buf,"Index :%d",Index);
//	Serial_print(buf);
	Time = HAL_GetTick();
//	Serial_print("CAN DATA FUNCTION\n");
	while(addr!=0x199)
	{
		Request_CAN_ID(addr);

		if(HAL_GetTick()-Time > CAN_REQ_TIMEOUT)
			return 0;

		if(CANSPI_Receive(&RxCAN))
		{
//			char pbuf[50];
//			sprintf(pbuf,"\nSTM >>req battery : %d, %d", (int16_t)RxCAN.frame.data[0]<<8|RxCAN.frame.data[1], (int16_t)RxCAN.frame.data[2]<<8|RxCAN.frame.data[3]);
//			sprintf(pbuf,"\nSTM >>req addr : %x,  frame : %x, 0 : %x, 1 : %x, 2 : %x, 3 : %x, 4 : %x, 5 : %x, 6 : %x, 7 : %x", addr, RxCAN.frame.id, RxCAN.frame.data[0], RxCAN.frame.data[1], RxCAN.frame.data[2], RxCAN.frame.data[3], RxCAN.frame.data[4], RxCAN.frame.data[5], RxCAN.frame.data[6], RxCAN.frame.data[7]);
//			Serial_print(pbuf);

			if(RxCAN.frame.dlc>1)
			{
				switch(RxCAN.frame.id)
				{
				case 0x100 : BAT->Voltage = (int16_t)RxCAN.frame.data[0]<<8|RxCAN.frame.data[1];

				if((RxCAN.frame.data[2]>>7)&0x01)
					Cur = -1*(~((uint16_t)RxCAN.frame.data[2]<<8|RxCAN.frame.data[3]))-1;
				else
					Cur = (int16_t)RxCAN.frame.data[2]<<8|RxCAN.frame.data[3];

				// sprintf(BAT->ID, "864180052948457");
				BAT->Voltage/=100.00;
				BAT->Current=Cur/100.00;
				BAT->CON_FLAG=1;

				Serial_print(BAT->Voltage);
				addr=0x101;
				break;

				case 0x101 : BAT->Cycles = (uint16_t)RxCAN.frame.data[2]<<8|RxCAN.frame.data[3];
				BAT->SOC = (uint16_t)RxCAN.frame.data[4]<<8|RxCAN.frame.data[5];

				addr=0x103;
				break;

				case 0x103 : BAT->DMOS = RxCAN.frame.data[1]>>1 & 0x01;
				BAT->CMOS = RxCAN.frame.data[1] & 0x01;

				addr=0x104;
				break;

				case 0x104 : BAT->NTC = RxCAN.frame.data[1];

				addr=0x105;
				break;

				case 0x105 : if(BAT->NTC <=3 )
				{
					for(int i = 0 ; i < BAT->NTC ; i++)
						BAT->Temp[i]=((int16_t)RxCAN.frame.data[2*i]<<8|RxCAN.frame.data[2*i+1])/100.00;

					addr = 0x199;
				}
				else
				{
					for(int i = 0 ; i < 3 ; i++)
						BAT->Temp[i]=((int16_t)RxCAN.frame.data[2*i]<<8|RxCAN.frame.data[2*i+1])/100.00;
					addr=0x106;

				}


				break;

				case 0x106 : if(NTC_Val>3)
					for(int i = 0 ; i < BAT->NTC-3 ; i++)
						BAT->Temp[i+3]=((int16_t)RxCAN.frame.data[2*i]<<8|RxCAN.frame.data[2*i+1])/100.00;

				addr=0x199;
				break;

				case 0x400 : BAT->LTime = HAL_GetTick();
							for(int i = 0 ; i < 8 ; i++)
							BAT->ID[i]=RxCAN.frame.data[i];
				break;

				case 0x401 : BAT->LTime = HAL_GetTick();

						for(int i = 0 ; i < 8 ; i++)
							BAT->ID[i+8]=RxCAN.frame.data[i];
				break;

				}
			}
		}
	}
	    // All required packets received?
//

	addr=0x100;
	return 1;
}


//-----------------------------------Added by Vinay 03/06/2025--------------------------------------------------------
//int Get_CAN_Data(BAT_Struct *BAT, uint8_t Index, int BITR)
//{
//    static int addr = 0x100;
//    uCAN_MSG RxCAN;
//    unsigned long Time;
//    int16_t Cur;
//
//    // Flags for tracking message receipt
//    bool got_0x100 = false;
//    bool got_0x101 = false;
//    bool got_0x103 = false;
//    bool got_0x104 = false;
//    bool got_0x105 = false;
//    bool got_0x106 = false;
//    bool got_0x400 = false;
//    bool got_0x401 = false;
//
//    BAT->CON_FLAG = 0;  // Reset connection flag
//
//    MCP2515_Select(Index, BITR);
//    Time = HAL_GetTick();
//
//    while (addr != 0x199)
//    {
//        Request_CAN_ID(addr);
//
//        if (HAL_GetTick() - Time > CAN_REQ_TIMEOUT)
//            return 0; // Timeout
//
//        if (CANSPI_Receive(&RxCAN))
//        {
//            if (RxCAN.frame.dlc > 1)
//            {
//                switch (RxCAN.frame.id)
//                {
//                case 0x100:
//                    BAT->Voltage = (int16_t)(RxCAN.frame.data[0] << 8 | RxCAN.frame.data[1]);
//
//                    if ((RxCAN.frame.data[2] >> 7) & 0x01)
//                        Cur = -1 * (~((uint16_t)RxCAN.frame.data[2] << 8 | RxCAN.frame.data[3])) - 1;
//                    else
//                        Cur = (int16_t)(RxCAN.frame.data[2] << 8 | RxCAN.frame.data[3]);
//
//                    BAT->Voltage /= 100.0;
//                    BAT->Current = Cur / 100.0;
//                    got_0x100 = true;
//                    addr = 0x101;
//                    break;
//
//                case 0x101:
//                    BAT->Cycles = (uint16_t)(RxCAN.frame.data[2] << 8 | RxCAN.frame.data[3]);
//                    BAT->SOC = (uint16_t)(RxCAN.frame.data[4] << 8 | RxCAN.frame.data[5]);
//                    got_0x101 = true;
//                    addr = 0x103;
//                    break;
//
//                case 0x103:
//                    BAT->DMOS = (RxCAN.frame.data[1] >> 1) & 0x01;
//                    BAT->CMOS = RxCAN.frame.data[1] & 0x01;
//                    got_0x103 = true;
//                    addr = 0x104;
//                    break;
//
//                case 0x104:
//                    BAT->NTC = RxCAN.frame.data[1];
//                    got_0x104 = true;
//                    addr = 0x105;
//                    break;
//
//                case 0x105:
//                    if (BAT->NTC <= 3)
//                    {
//                        for (int i = 0; i < BAT->NTC; i++)
//                            BAT->Temp[i] = ((int16_t)(RxCAN.frame.data[2 * i] << 8 | RxCAN.frame.data[2 * i + 1])) / 100.0;
//                        addr = 0x199;
//                        got_0x105 = true;
//                    }
//                    else
//                    {
//                        for (int i = 0; i < 3; i++)
//                            BAT->Temp[i] = ((int16_t)(RxCAN.frame.data[2 * i] << 8 | RxCAN.frame.data[2 * i + 1])) / 100.0;
//                        addr = 0x106;
//                        got_0x105 = true;
//                    }
//                    break;
//
//                case 0x106:
//                    if (BAT->NTC > 3)
//                    {
//                        for (int i = 0; i < BAT->NTC - 3; i++)
//                            BAT->Temp[i + 3] = ((int16_t)(RxCAN.frame.data[2 * i] << 8 | RxCAN.frame.data[2 * i + 1])) / 100.0;
//                    }
//                    got_0x106 = true;
//                    addr = 0x199;
//                    break;
//
//                case 0x400:
//                    BAT->LTime = HAL_GetTick();
//                    for (int i = 0; i < 8; i++)
//                        BAT->ID[i] = RxCAN.frame.data[i];
//                    got_0x400 = true;
//                    addr = 0x401;
//                    break;
//
//                case 0x401:
//                    BAT->LTime = HAL_GetTick();
//                    for (int i = 0; i < 8; i++)
//                        BAT->ID[i + 8] = RxCAN.frame.data[i];
//                    got_0x401 = true;
//                    addr = 0x199;
//                    break;
//                }
//            }
//        }
//    }
//
//    // All required packets received?
//    int received_count = 0;
//    if (got_0x100) received_count++;
//    if (got_0x101) received_count++;
//    if (got_0x103) received_count++;
//    if (got_0x104) received_count++;
//    if (got_0x105) received_count++;
//    if (got_0x106) received_count++;
//    if (got_0x400) received_count++;
//    if (got_0x401) received_count++;
//
//    // Consider device connected only if major data + ID received
//    if (received_count >= 2)
//    {
//        BAT->CON_FLAG = 1;
//    }
//    else
//    {
//
//        BAT->CON_FLAG = 0;
//    }
//
//    addr = 0x100;
//    return 1;
//}

// ------------------------------------------------------------------------------------------------------------


_Bool Sense_CAN_Bus(BAT_Struct *Bat, int index, unsigned int BITR)
{
	uCAN_MSG RxCAN;
	unsigned long Time;
	_Bool ID_Valid=0;

	MCP2515_Select(index, BITR);
	Time = HAL_GetTick();

	Bat->CON_FLAG=0;
	Bat->Current=0;
	Bat->Cycles=0;
	Bat->SOC=0;
	Bat->Voltage=0;

	Request_CAN_ID(0x199);

	for(int i = 0 ; i < 2 ; i++)
	{
		if(CANSPI_Receive(&RxCAN))
		{
			if(RxCAN.frame.id == 0x400)
				for(int i = 0 ; i < 8 ; i++)
						Bat->ID[i]=RxCAN.frame.data[i];

			if(RxCAN.frame.id == 0x401)
			for(int i = 0 ; i < 8 ; i++)
						Bat->ID[i+8]=RxCAN.frame.data[i];

			int count = 0;

			if(Bat->ID[0]=='B')
				for(int i = 1 ; i < 16 ; i++)
					if(Bat->ID[i]>='0' && Bat->ID[i]<='9')
						count++;
					else
						{
						Bat->CON_FLAG=0;
						return 0;
						}
			if(count==15)
				{
				Bat->CON_FLAG=1;
				return 1;
				}
			else
				Bat->CON_FLAG=0;
		}

		else
		{
			Bat->CON_FLAG=0;
			return 0;
		}
	}
	return 0;


}

void CAN_Takeover_CMD(int index, int BITR)
{
	MCP2515_Select(index, BITR);
	Request_CAN_ID(0x199);
}

void Request_CAN_ID(int ADDR)
{
	uCAN_MSG txMessage;

	txMessage.frame.idType = dSTANDARD_CAN_MSG_ID_2_0B;
	txMessage.frame.id = ADDR;
	txMessage.frame.dlc = 1;
	txMessage.frame.data[0] = 0x5A;

	CANSPI_Transmit(&txMessage);
}

/*
 * Function to set Charge MOS state
 */
void ChargeMOS(int index, int BITR, _Bool State)
{
	uCAN_MSG txMessage;

	MCP2515_Select(index, BITR);

	txMessage.frame.idType = dSTANDARD_CAN_MSG_ID_2_0B;
//	txMessage.frame.id = 0x12D;
	txMessage.frame.id = 0x18DA0140;
    txMessage.frame.dlc = 8;
	if(State==0)
	{
		for(int i = 0 ; i < 8 ; i++)
			txMessage.frame.data[i]=ChgMOSoff[i];
		Serial_print("\nSTM >> CMOS OFF");
	}
	else if(State==1)
	{
		for(int i = 0 ; i < 8 ; i++)
			txMessage.frame.data[i]=ChgMOSon[i];
		Serial_print("\nSTM >> CMOS ON");
	}

	CANSPI_Transmit(&txMessage);
}

/*
 * Function to set Discharge MOS state
 */
void DischargeMOS(int index, int BITR, _Bool State)
{
	uCAN_MSG txMessage;

	MCP2515_Select(index, BITR);

	txMessage.frame.idType = dSTANDARD_CAN_MSG_ID_2_0B;
	txMessage.frame.id = 0x12D;
	txMessage.frame.dlc = 8;

	if(State==0)
	{
		for(int i = 0 ; i < 8 ; i++)
			txMessage.frame.data[i]=DisChgMOSoff[i];
		Serial_print("\nSTM >> DMOS OFF");
	}
	else if(State==1)
	{
		for(int i = 0 ; i < 8 ; i++)
			txMessage.frame.data[i]=DisChgMOSon[i];
		Serial_print("\nSTM >> DMOS ON");
	}

	CANSPI_Transmit(&txMessage);
}

