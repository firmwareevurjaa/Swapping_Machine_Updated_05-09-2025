/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2022 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */

/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "can.h"
#include "dma.h"
#include "i2c.h"
#include "iwdg.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <Kiosk_Config.h>

#define FICS_NORM_URL "https://app.evurjaa.com/fics/normalcommunication"
#define FICS_RESP_URL "https://app.evurjaa.com/fics/applicationApi"
#define FICS_STAT_URL "https://api-qa.evurjaa.com/showdata"

//#define FICS_NORM_URL "https://app-qa.evurjaa.com/fics/normalcommunicationapi"
//#define FICS_RESP_URL "https://app.evurjaa.com/can/batterystatus?batteryId="
//#define FICS_STAT_URL "https://app-qa.evurjaa.com/showdata"
//#define FICS_NORM_URL "https://evtest.free.beeceptor.com/evu"

#define UPLOAD_FAIL_LIMIT 10

#define SIM_NETWORK_RETRIES 5
#define SD_ENABLE 0

int OFFLINE_MODE = 0;

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uCAN_MSG txMessage;
uCAN_MSG rxMessage;
int BDR=500;

JSON_Struct JSON_OUT;
//GPS_Struct GPS_Data, GPS_New;
TIME_Struct TIME_Data, TIME_Last;
BAT_Struct BatStruct[BAT_SLOTS];
RESP_Struct RespAPI;

float Temperature[16];
float Slot_Temperature[BAT_SLOTS];
float Charger_Temperature[BAT_SLOTS];
_Bool TSenF[16];
uint8_t TempIndex=0;
extern volatile _Bool TempReqFlag;

uint8_t Rxt[2];

long double Last_Dist=0;

extern int SMS_Count;
extern int _FixGPS;
extern char CSQ[2], IMEI[16];

u_char RFID_Data[16];
char HTTP_RESP[500];

_Bool SIM_STATE=0, SIM_MODE=0, GNSS_MODE=0, HTTP_MODE=0, HTTP_CON_MODE=0, UPLOAD_STATUS=0, RFID_STAT=0;
_Bool BatConnectFlag[BAT_SLOTS], BFanFlag[BAT_SLOTS];
uint8_t BatCount=0;

int NORM_Status, RFID_Status, RESP_Status;

int can_idx=0;
int B_Index=0;
//
uint8_t PrevSOC[BAT_SLOTS];

_Bool SYS_LED=0, SmokeAlarm;
_Bool DOOR_LED_UPDATE[BAT_SLOTS]={0};

unsigned long Lperiod, Temperature_Time;

extern _Bool PISO_DOOR_States[];
extern int Swap_Stage;

_Bool Loop_Complete,  UpdateDB_Request=0;
uint8_t RFID_Request=0;
_Bool AppDoorOpenReq;
//
//int Smoke_Value;
int MODEM_STATE=0;

uint8_t UIDx[4], UID_Send[4];

// uint8_t MasterIDex[4]={0x43,0x73,0xc0,0x15};
//uint8_t MasterIDex[4]={01,0xC0,0x37,0x2D};/*amit*/
// uint8_t MasterIDex[4]={01,0x7B,0x14,0x2D};/*amit*/
//uint8_t MasterID[4]={ 0x73,0xed,0x6d,0xa4}; /*"1st PCB v1.2.1" Master Card*/
//uint8_t MasterID[4]={ 0x73,0xed,0x6d,0xa4}; /*"EV Urjaa" Master Card*/
//uint8_t MasterID[4]={0x73,0x70,0x83,0xa4}; /*OG Master Card*/
// uint8_t MasterID[4]={0xf3,0x11,0x63,0x02}; /*Satnam ji's Master Card*/
// uint8_t MasterID[4]={0x51,0x6B,0x40,0x2D}; /*Amit testing Master Card*/
uint8_t MasterIDex[4]={0x01,0x7b,0x14,0x2d}; //Navlakha
uint8_t MasterIDex1[4]={0x01,0xc0,0x37,0x2d};
uint8_t MasterID[4]={0x51,0x6b,0x40,0x2d}; //navlakha
uint8_t MasterID1[4]={0x02,0x3f,0x4a,0x4e};


char PBatID[BAT_SLOTS][16];
uint8_t RFID_ReqCountFail=0;
char GateStateReq[6]={'0','0','1','0','0','0'};
uint8_t m=1;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */
	unsigned long Time;
	unsigned long UploadTimeDB, UploadTimeResp, CAN_Time, Temp_Time, GPS_Time, RF_Time, Lptime, RFID_ResetTime;

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_SPI1_Init();
  MX_UART4_Init();
  MX_USART2_UART_Init();
  MX_CAN2_Init();
  MX_SPI2_Init();
  MX_USART1_UART_Init();
  MX_USART3_UART_Init();
  MX_USART6_UART_Init();
  MX_TIM10_Init();
  MX_IWDG_Init();
  MX_I2C1_Init();
  MX_I2C2_Init();
  MX_TIM1_Init();
  MX_I2C3_Init();
  MX_ADC1_Init();
  /* USER CODE BEGIN 2 */

	if(SERIAL_DEBUG)
		if(OFFLINE_MODE)
			Serial_print("\nSTM >> Kiosk Initiating in Offline Mode");
		else
			Serial_print("\nSTM >> Kiosk Initiating in Online Mode... Ensure Network Connectivity");

	//Start timer 10 for ns delay function
	HAL_TIM_Base_Start(&htim10);

	// HAL_ADCEx_Calibration_Start(&hadc1);

	//Reset all peripherals to POR state
	for(int i = 0 ; i < BAT_SLOTS ; i++)
	{
		Battery_Fan_State(i,0);
		Solenoid_State(i,1);
		Charger_Fan_State(i,0);
	}
	SIPO_Update();

	for(int i = 0 ; i < BAT_SLOTS ; i++)
	{
		Battery_Fan_State(i,1);
		Solenoid_State(i,1);
		Charger_Fan_State(i,1);
	}
	SIPO_Update();

	//MFRC522 RST and CS enable
	HAL_GPIO_WritePin(RFID_RST_GPIO_Port, RFID_RST_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(RFID_CS_GPIO_Port, RFID_CS_Pin, GPIO_PIN_RESET);

	//Disable all MCP2515 on SPI
	DISABLE_CAN();

	//Initialize MFRC522
	MFRC522_Init();

	//Set UART1 and UART6 Idle interrupts
	UART_Start_IT();
	WDT_Reset();

	Serial_print("\n *************** EV-URJAA Firmware 1.5 *************** \n");
	Print_Reset_Cause();


	if(OFFLINE_MODE)
		PWRGPIO_EN(4000);

	SIM_Get_IMEI(IMEI);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
	while (1)
	{
		if(!MODEM_STATE && !OFFLINE_MODE)
		{
			MODEM_STATE = MODEM_InitNonBlock();
		}



		//Poll MFRC522 for new RFID card inputs
		if(HAL_GetTick() - RF_Time > 1000)
		{
			//RFID_STAT = RFID_Serve(RFID_Data, UIDx);
			RFID_STAT = RFID_UID(UIDx);
			RF_Time = HAL_GetTick();
		}

		//#######################################################################

//
//		if(RFID_STAT && (Swap_Stage==0||Swap_Stage==11))
//		{
//			int match=0, match_P=0;
//			char prt[100];
//
//			sprintf(prt, "\nRFID UID : 0x%02x|0x%02x|0x%02x|0x%02x", UIDx[0], UIDx[1], UIDx[2], UIDx[3]);
//			Serial_print(prt);
//
//			for(int i = 0 ; i < 4 ; i++)
//			{
//				if(UIDx[i]==MasterID[i] || UIDx[i]==MasterID1[i] )
//					match++;
//
//				if(UIDx[i]==MasterIDex[i] || UIDx[i]==MasterIDex1[i] )
//					match_P++;
//			}
//
//			if(match_P!=4 && match!=4)
//			{
//				memcpy(UID_Send, UIDx, 4);
//				memset(RFID_Data,'\0',16);
//				memset(UIDx,'\0',4);
//				RFID_Request=1;
//				Serial_print("\nDriver UID");
//			}
//
//			if(match==4)
//			{
//				Swap_Stage=10;
//				memset(RFID_Data,'\0',16);
//				memset(UIDx,'\0',4);
//				match=0;
//				Serial_print("\nUID Match Master");
//			}
//
//			if(match_P==4)
//			{
//				Swap_Stage=20;
//				memset(RFID_Data,'\0',16);
//				memset(UIDx,'\0',4);
//				match_P=0;
//				Serial_print("\nUID Match Pilot");
//			}
//			RFID_STAT=0;
//		}

		if (RFID_STAT)
		{
		    char k[50];
		    sprintf(k, "\nSwap_stage : %d", Swap_Stage);
		    Serial_print(k);
		}

		if (RFID_STAT && (Swap_Stage == 0 || Swap_Stage == 11))
		{
		    char prt[100];
		    sprintf(prt, "\nRFID UID : 0x%02x|0x%02x|0x%02x|0x%02x",
		            UIDx[0], UIDx[1], UIDx[2], UIDx[3]);
		    Serial_print(prt);

		    int matchM = 1, matchM1 = 1, matchP = 1, matchP1 = 1;

		    for (int i = 0; i < 4; i++) {
		        if (UIDx[i] != MasterID[i])   matchM  = 0;
		        if (UIDx[i] != MasterID1[i])  matchM1 = 0;
		        if (UIDx[i] != MasterIDex[i]) matchP  = 0;
		        if (UIDx[i] != MasterIDex1[i])matchP1 = 0;
		    }

		    if (matchM || matchM1) {
		        Swap_Stage = 10;
		        Serial_print("\nUID Match Master");
		    }
		    else if (matchP || matchP1) {
		        Swap_Stage = 20;
		        Serial_print("\nUID Match Pilot");
		    }
		    else {
		        memcpy(UID_Send, UIDx, 4);
		        RFID_Request = 1;
		        Serial_print("\nDriver UID");
		    }

		    // Common cleanup
		    memset(RFID_Data, 0, sizeof(RFID_Data));
		    memset(UIDx, 0, sizeof(UIDx));
		    RFID_STAT = 0;
		}

		//################################################################

		Swap_Function();

		for(int i = 0 ; i < BAT_SLOTS ; i++)
		{
			if(BatConnectFlag[i] == 1)
			{
				if(BatStruct[i].Voltage > 0)
				{
			    	Battery_Fan_State(i,0);
				}

			}
			else{
				Battery_Fan_State(i,1);
			}

			SIPO_Update();
		}


//---------------------------------------------Commented by Vinay-------------------------------------------------------------------

		if(B_Index > 7)
		{
		   B_Index = 0;
		}
		if(Get_CAN_Data(&BatStruct[B_Index], B_Index, CAN_BITRATE))
		{
		    char pbuf[250];  // Declare only once, with max needed size

		    Serial_print("CAN DATA OK\n");
//		    sprintf(pbuf,"\nSTM >> Battery Detected in Bay : %d ID :B %d, vol : %d, soc : %d, temp : %d",
//		            B_Index+1, B_Index+1, BatStruct[B_Index].Voltage, BatStruct[B_Index].SOC, BatStruct[B_Index].NTC);
//		    Serial_print(pbuf);

		    if(BatStruct[B_Index].CON_FLAG)
		    {
		        BatConnectFlag[B_Index] = 1;
		        DoorLED_UpdateFunction_Fade();
		        DOOR_LED_UPDATE[B_Index]=0;
		        Battery_Fan_State(B_Index, 0);
		    }
//
//		    Serial_print("CAN DATA OUTER LOOP OK\n");
		    sprintf(pbuf, "\nSTM >> Battery Detected:\n"
		            "index: %d\n"
		            "ID: %s\n"
		            "Voltage: %d V\n"
		            "SOC: %d %%\n"
		            "Current: %.2f A\n"
		            "Cycles: %d\n"
		            "Temps: %d, %d, %d, %d, %d, %d\n"
		            "LTime: %lu ms\n"
		            "Max: %d\n"
		            "NTC: %d\n"
		            "DMOS: %s\n"
		            "CMOS: %s\n"
		            "CON_FLAG: %s\n",
		            B_Index+1,
		            BatStruct[B_Index].ID,
		            BatStruct[B_Index].Voltage,
		            BatStruct[B_Index].SOC,
		            BatStruct[B_Index].Current,
		            BatStruct[B_Index].Cycles,
		            BatStruct[B_Index].Temp[0],
		            BatStruct[B_Index].Temp[1],
		            BatStruct[B_Index].Temp[2],
		            BatStruct[B_Index].Temp[3],
		            BatStruct[B_Index].Temp[4],
		            BatStruct[B_Index].Temp[5],
		            BatStruct[B_Index].LTime,
		            BatStruct[B_Index].maximum,
		            BatStruct[B_Index].NTC,
		            BatStruct[B_Index].DMOS ? "ON" : "OFF",
		            BatStruct[B_Index].CMOS ? "ON" : "OFF",
		            BatStruct[B_Index].CON_FLAG ? "True" : "False");

		    Serial_print(pbuf);
		    BatStruct[B_Index].LTime = HAL_GetTick();
		}
//		DoorLED_UpdateFunction_Blink(B_Index);
						//		Serial_print("\n going in led indication function");
						DoorLED_UpdateFunction_Fade();

//		if(BatStruct[B_Index].CON_FLAG)
//		{
		if(BatConnectFlag[B_Index])
		{
		    if(HAL_GetTick() - BatStruct[B_Index].LTime > CAN_CONNECT_TIMEOUT)
		    {
		        Serial_print("Flag set to false\n");
		        BatStruct[B_Index].CON_FLAG = 0;
		        BatConnectFlag[B_Index] = 0;
		        DOOR_LED_UPDATE[B_Index] = 0;

		        memcpy(PBatID[B_Index], BatStruct[B_Index].ID, 16);

		        if(SERIAL_DEBUG)
		        {
		            char pbuf[250]; // or reuse the above if scope allows
		            sprintf(pbuf,"\nSTM >> Battery DISCONNECTED in Bay : %d : %s", B_Index+1, BatStruct[B_Index].ID);
		            Serial_print(pbuf);
		            Battery_Fan_State(B_Index, 1);
		        }

		        memset(BatStruct[B_Index].ID, '\0', 16);
		    }
		}
//		}

  B_Index++;

		Read_PISO_Data();

		if(HAL_GetTick() - RFID_ResetTime > RFID_RESET_PERIOD)
		{
			MFRC522_Init();
			Serial_print("\nSTM >> RFID Reset");
			RFID_ResetTime = HAL_GetTick();
		}

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
//-----------------------------------------------------------------------------Commented by Vinay----------------------------------------------------------------------------
		if(MODEM_STATE==1)
		{

			if((HAL_GetTick() - UploadTimeResp > 5000 && !UpdateDB_Request)||AppDoorOpenReq)
			{
				RESP_Status = HTTP_LOOP(2, FICS_RESP_URL, HTTP_RESP, &JSON_OUT);
				Serial_print(RESP_Status);
				Serial_print(HTTP_RESP);

				if(RESP_Status == 1)
				{
					Serial_print("\nSTM >> Response API Success!");
					UploadTimeResp = HAL_GetTick();
					RespAPI.RespIndex = ParseIntJSON("Response",HTTP_RESP);

					if(RespAPI.RespIndex==3)
						ParseStrJSON("Gate_Status", HTTP_RESP, RespAPI.GateStateRec);

					else if(RespAPI.RespIndex==0)
						memset(RespAPI.GateStateRec, '\0', 6);

					if(AppDoorOpenReq==1)
						AppDoorOpenReq=0;

					else if(RFID_Request)
					{
						RFID_Request=0;
						memset(UID_Send,'\0',4);
					}
					for(int i = 0 ; i < BAT_SLOTS ; i++)
					{
						if(RespAPI.GateStateRec[i]=='1')
						{
							AppDoorOpenReq=1;
							Solenoid_State(i,0);
						}
						else
						{
							Solenoid_State(i,1);
						}
					}
					SIPO_Update();
					memset(HTTP_RESP, '\0', 256);
				}
				else if(RESP_Status == -1)
				{
					if(RFID_Request)
					{
						RFID_ReqCountFail++;

						if(RFID_ReqCountFail >=3 )
						{
							RFID_ReqCountFail=0;
							memset(UID_Send, '\0', 4);
							RFID_Request=0;
						}
					}

					UploadTimeResp = HAL_GetTick();

					memset(HTTP_RESP, '\0', 256);

				}
			}

			if(UpdateDB_Request && HAL_GetTick() - UploadTimeDB > 5000)
			{

				NORM_Status = HTTP_LOOP(1, FICS_NORM_URL, HTTP_RESP, &JSON_OUT);

				Serial_print(NORM_Status);

				Serial_print(HTTP_RESP);


				if(NORM_Status==1)
				{
					Serial_print("\nSTM >> Post Success!");
					UploadTimeDB = HAL_GetTick();
					UpdateDB_Request = 0;												//update to 0
					memset(HTTP_RESP, '\0', 256);
				}
				else if(NORM_Status == -1)
				{
					Serial_print("\nSTM >> Post Failed...");
					UploadTimeDB = HAL_GetTick();
					memset(HTTP_RESP, '\0', 256);
				}

			}

		}
		WDT_Reset();

	}
  /* USER CODE END 3 */
}
void Print_Reset_Cause(void) {
    if (__HAL_RCC_GET_FLAG(RCC_FLAG_IWDGRST)) {
        Serial_print("Reset Cause: Independent Watchdog\n");
    }
    if (__HAL_RCC_GET_FLAG(RCC_FLAG_WWDGRST)) {
        Serial_print("Reset Cause: Window Watchdog\n");
    }
    if (__HAL_RCC_GET_FLAG(RCC_FLAG_PORRST)) {
        Serial_print("Reset Cause: Power-on Reset\n");
    }
    if (__HAL_RCC_GET_FLAG(RCC_FLAG_SFTRST)) {
        Serial_print("Reset Cause: Software Reset\n");
    }
    if (__HAL_RCC_GET_FLAG(RCC_FLAG_BORRST)) {
        Serial_print("Reset Cause: Brown-Out Reset\n");
    }
    if (__HAL_RCC_GET_FLAG(RCC_FLAG_PINRST)) {
        Serial_print("Reset Cause: NRST Pin Reset\n");
    }

    __HAL_RCC_CLEAR_RESET_FLAGS(); // Clear all reset flags after reading
}
/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI|RCC_OSCILLATORTYPE_LSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
	/* User can add his own implementation to report the HAL error return state */
	__disable_irq();
	while (1)
	{
	}
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
	/* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
