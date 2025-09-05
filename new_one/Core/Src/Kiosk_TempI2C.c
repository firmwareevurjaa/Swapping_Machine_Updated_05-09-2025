/*
 * FICS_I2C_Temp.c
 *
 *  Created on: Mar 31, 2022
 *      Author: Atm
 */

#include <Kiosk_Config.h>

#define MOVING_AVG_WINDOW_SIZE 10
#define TMP 16

extern uint8_t TempIndex;
extern float Temperature[16];
extern I2C_HandleTypeDef hi2c2, hi2c3;
extern _Bool TSenF[16];
extern unsigned long Temperature_Time;
volatile _Bool TempReqFlag=0;

uint8_t RxTemp[2];

float moving_average_filter(float x) {
    static float buffer[TMP][MOVING_AVG_WINDOW_SIZE] = {0};
    static uint8_t index[TMP] = {0};
    float sum = 0;

    // Add the new measurement to the buffer and update the index
    buffer[TempIndex][index[TempIndex]++] = x;
    if (index[TempIndex] >= MOVING_AVG_WINDOW_SIZE) {
        index[TempIndex] = 0;
    }

    // Compute the sum of the values in the buffer
    for (uint8_t i = 0; i < MOVING_AVG_WINDOW_SIZE; i++) {
        sum += buffer[TempIndex][i];
    }

    // Return the average of the values in the buffer
    return sum / MOVING_AVG_WINDOW_SIZE;
}

int ConfigureMCP9808(I2C_HandleTypeDef *I2C, uint8_t Index, uint8_t Res)
{
  uint8_t Tx[3];
  Tx[0] = 0x01;
  Tx[1] = 0x00;
  Tx[2] = 0x00;

  uint8_t ADDR = (0x18|Index) << 1;

  if( HAL_I2C_Master_Transmit(I2C, ADDR, Tx, 3, HAL_MAX_DELAY)!=HAL_OK)
  {
	  return 0;
  }
  else
  {
	  Tx[0] = 0x08;
	  Tx[1] = Res;
	  HAL_I2C_Master_Transmit(I2C, ADDR, Tx, 2, HAL_MAX_DELAY);

	  return 1;
  }
}

void ReadTempIT(uint8_t Index)
{
	uint8_t ADDR;

	if(Index<8)
	{
		ADDR = (0x18|Index) << 1;
		HAL_I2C_Mem_Read_IT(&hi2c2, ADDR, 0x05, 1, RxTemp, 2);
	}

	else
	{
		ADDR = (0x18|Index-8) << 1;
		HAL_I2C_Mem_Read_IT(&hi2c3, ADDR, 0x05, 1, RxTemp, 2);
	}


}

void HAL_I2C_MemRxCpltCallback(I2C_HandleTypeDef *I2C)
{
	float temp;

	Temperature_Time = HAL_GetTick();

	RxTemp[0] &= 0x1F;

	if( (RxTemp[0] & 0x10) == 0x10)
	{
		RxTemp[0] &= 0x0F;
		temp = (256 - RxTemp[0]*16 - RxTemp[1]/16.0);
	}

	else{
		temp = (RxTemp[0]*16 + RxTemp[1]/16.0);
	}

		Temperature[TempIndex] = moving_average_filter(temp);

		TempReqFlag=0;

		TempIndex++;
		if(TempIndex>=16)
			TempIndex=0;
}

float Get_Temp(I2C_HandleTypeDef *I2C, uint8_t Index)
{
	uint8_t Tx[3], Rx[2];
	float temp;
	uint8_t ADDR;
	ADDR = (0x18|Index) << 1;

	Tx[0]=0x05;

	HAL_I2C_Master_Transmit(I2C, ADDR, Tx, 1, HAL_MAX_DELAY);

	HAL_I2C_Master_Receive(I2C, ADDR, Rx, 2, HAL_MAX_DELAY);

	Rx[0] &= 0x1F;

	if( (Rx[0] & 0x10) == 0x10)
	{
		Rx[0] &= 0x0F;
		temp = (256 - Rx[0]*16 - Rx[1]/16.0);
	}

	else
		temp = (Rx[0]*16 + Rx[1]/16.0);

if((int)temp!=127||(int)temp!=255)
	return temp;
else
	return 0;

}

