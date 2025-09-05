/*
 * FICS.h
 *
 *  Created on: Mar 25, 2022
 *      Author: Atm
 */

#ifndef INC_KIOSK_CONFIG_H_
#define INC_KIOSK_CONFIG_H_

#include "main.h"
#include "string.h"
#include "stdio.h"
#include "CANSPI.h"
#include "MCP2515.h"
#include "A7672_AT.h"

#define FICS_ID "K111"
#define username "F!CSlogin"
#define password "EVUrjaa2022"

#define KIOSK_VER 0
#define R_MODE 0

#define SERIAL_DEBUG 1  // Set -> View Serial Data on Terminal (USART1)
#define SERIAL_DUMP 0	// Set -> View Serial Data from MODEM on Terminal (USART1)
#define SHOW_JSON 1     // Set -> View Serial Data on Terminal (USART1)
//#define OFFLINE_MODE 0	// Set -> Start Machine in offline mode without MODEM dependency
#define BAT_SLOTS 8		// Specify total battery slots
#define MANUAL_SWAP 0

#define SLOT_TEMP_UPPER 45
#define SLOT_TEMP_LOWER 40

#define Chargers_Delay 100
#define Solenoids_Delay 150

#define SmokeThreshold 700

#define RFID_RESET_PERIOD 60000*10
#define UPLOAD_PERIOD 20000
#define SIM_ReCheckTime 60000
#define CAN_Period 2000
#define Temp_Period 500

#define CAN_BITRATE 500
#define CAN_SENSE_Timeout 1000

#define SPI_Timeout 100

#define SIPO_OUTPUTS 32
#define DOOR_IN 8
#define BATT_IN 8

#define BUF_SIZE 120

#define SIM_Command_Delay 200  	//Command Delay for Transmission
#define Terminal_Print_Delay 10
#define TIMEINFO_TIMEOUT 1000

#define SOLENOID_MAX_TIMEOUT 10000
#define DOOR_MAX_TIMEOUT 10000
#define BAT_RECONNECT_TIMEOUT 10000

#define MODEM_STATE_TIMEOUT 1500
#define ATREADY_TIMEOUT 8000
#define NET_REG_TIMEOUT 6000
#define GPS_INIT_Timeout 15000
#define AT_RESP_TIMEOUT 1000

#define SIM_INIT_TIMEOUT 10000
#define GPS_INIT_Timeout 15000
#define HTTP_INIT_TIMEOUT 5000
#define HTTP_POST_TIMEOUT 30000
#define HTTP_DATA_TIMEOUT 25000
#define HTTP_RESP_TIMEOUT 15000

#define HTTP_TIMEOUT 20000

#define GENERAL_TIMEOUT 1000
#define GPRS_Timeout 10000
#define SIM_GetTime_TIMEOUT 5000
#define LOOP_TIMEOUT 5000
#define SMS_Check_Period 5000
#define INIT_WAIT 10000
#define CREG_TIMEOUT 5000
#define CGACT_TIMEOUT 3000
#define GEN_TIMEOUT 2000
#define GPS_Offset_Radius_Min  20
#define GPS_Offset_Radius_Max  150
#define RETRANS_DELAY 500

#define CAN_REQ_TIMEOUT 2000
#define CAN_TIMEOUT 2000
#define CAN_Bat_Sense_Timeout 50
#define CAN_CONNECT_TIMEOUT 1500

#define JSON_SIZE 512
#define BUF_SIZE 120      						//Receive and Storage Buffer Size
#define TBUF_SIZE 30

#define SIM_Command_Delay_cont 50

#define USART_TIMEOUT 100
#define MAX_SMS_BUF 10

extern uint32_t DoorClosedTime[BAT_SLOTS];

typedef struct RESP_INFO{
	int RespIndex;
	char GateStateRec[BAT_SLOTS];
	//char GateStateReq[BAT_SLOTS]={"0","0","1","0"};
}RESP_Struct;

typedef struct SMS_INFO{             //Strcuture to store incoming SMS Data
	int Index;							//Index in memory
	char Mem[2];								//Selected memory bank
	char Sender[13];						//Sender's Contact Number
	char SMS_Data[20];					//Data in SMS Body
	int SMS_Size;
	_Bool VALID;
}SMS_Struct;

//typedef struct BAT_INFO{
//	_Bool CON_FLAG;
//	uint8_t SOC;
//	int Voltage;
//	float Current;
//	int Cycles;
//	int Temp[6];
//	char ID[16];
//	unsigned long LTime;
//	int maximum;
//	int NTC;
//	_Bool DMOS, CMOS;
//
//}BAT_Struct;

//-----------------------------Added by Vinay-------------------------------------
#define MAX_CELLS 16  // Adjust if your battery has a different number of cells
//
typedef struct BAT_INFO {
    _Bool CON_FLAG;           // Battery connection flag
    uint8_t SOC;              // State of Charge
    int Voltage;              // Voltage in mV or V (based on use)
    float Current;            // Current in A
    int Cycles;               // Cycle count
    int Temp[6];              // Temperatures: [0]=BMS, [1..4]=cells, [5]=spare
    int BMS_Temp;             // Redundant field for convenience (same as Temp[0])
    int CellVoltage[MAX_CELLS];  // Individual cell voltages (mV)
    int SOH;                  // State of Health (%)
    int Energy_Wh;            // Total energy delivered or capacity (Wh)
    int Capacity_Ah;          // Battery capacity (Ah)
    unsigned long LTime;      // Last communication time (ms)
    int maximum;              // Possibly max allowed current or temperature
    int NTC;                  // Temperature sensor status
    _Bool DMOS, CMOS;         // Power switches control
    uint32_t State;           // General state flags
    uint32_t Error1, Error2;  // Error status registers
    char ID[16];              // Battery unique identifier
} BAT_Struct;

//----------------------------------------------------------------
typedef struct GPS_DATA
{
	char LAT[10];
	char LON[10];

	long double LAT_f, LON_f;
	long double LAT_Rad;
	long double LON_Rad;
	long double Speed;

	//long double Last_Dist;
}GPS_Struct;

typedef struct TIME_DATA
{
	char DD[2];
	char MM[2];
	char YYYY[4];
	char HH[2];
	char MIN[2];
	char SS[2];

	char TimeString[22];
}TIME_Struct;


typedef struct JSON_OBJ
{
	int size;
	char JsonString[JSON_SIZE];
}JSON_Struct;

/*
 *
 */
uint8_t SIM_Get_IMEI(char * imei);
uint8_t SIM_Get_CSQ(char csq[]);
_Bool SIM_Init(void);
_Bool SIM_Restart(void);
void PWRGPIO_EN(int press_dly);

void UART_Start_IT(void);
int SIM_CMD(uint8_t cmd[]);
void SIM_CMD_CONT(uint8_t cmd[], int byt);
void Serial_print(char prt[]);
void Serial_Buffer_Out(char buf[], int len);
void ClearSIM_Buf(void);
void ClearBuffer(char Buf[]);
int SIM_Check(char buf[]);
void Serial_print_val(int n);
_Bool SIM_RESP(char resp[], uint16_t tmout);
_Bool SIM_RESP2(char resp1[], char resp2[], uint16_t tmout);
_Bool SIM_RESP3(char resp1[], char resp2[], char resp3[], unsigned long tmout);
void SIM_CLR(void);


long double CalculateDistance(GPS_Struct *GPS_New, GPS_Struct *GPS_Prev);
void Generate_GPS_SMS(GPS_Struct gps,TIME_Struct time, char msg[]);
float StringToFloat(char string[], int byt);
long double DegreeToRadian(float Deg);
int FloatToString(char str[],float flt);
_Bool Get_String_ID(int index, char RES[], char stopChar);


_Bool GPRS_Start(char URL[], JSON_Struct JSON);
_Bool GPRS_Init(char URL[]);
_Bool GPRS_Upload(JSON_Struct JSON);
_Bool GPRS_Terminate();

void CreateJsonString(struct JSON_OBJ *json);
void AddJsonKeyValue(struct JSON_OBJ *json, char label[], int value);
void AddJsonKeyFloat(struct JSON_OBJ *json, char label[], float value, int res);
void AddJsonKeyString(struct JSON_OBJ *json, char label[], char value[], int16_t byt);
void SerializeJson_OLD(struct JSON_OBJ *json);
void SerializeJson_NEW(struct JSON_OBJ *json, BAT_Struct *Bat[]);
void EndJsonString(struct JSON_OBJ *json);

float Get_Temp(I2C_HandleTypeDef *I2C, uint8_t Index);
int ConfigureMCP9808(I2C_HandleTypeDef *I2C, uint8_t Index, uint8_t Res);

void SIPO_Update(void);

int Get_CAN_Data(BAT_Struct *BAT, uint8_t Index, int BITR);
_Bool Sense_CAN_Bus(BAT_Struct *Bat, int index, unsigned int BITR);
void CAN_Takeover_CMD(int index, int BITR);
void Request_CAN_ID(int ADDR);
void Respond_CAN_ID(int ADDR, uint8_t ACK);
void ChargeMOS(int index, int BITR, _Bool State);
void DischargeMOS(int index, int BITR, _Bool State);

#endif /* INC_KIOSK_CONFIG_H_ */
