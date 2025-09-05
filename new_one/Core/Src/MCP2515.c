/*
 * MCP2515.c
 *
 *  Created on: Mar 28, 2022
 *      Author: Atm
 */

#include "MCP2515.h"
#include "CANSPI.h"

/* Pin 설정에 맞게 수정필요. Modify below items for your SPI configurations */
extern SPI_HandleTypeDef        hspi2;

GPIO_TypeDef * MCP_CS_Port;
uint16_t MCP_CS_Pin;

uint16_t CSPIN[]={MCP_CS_1_Pin, MCP_CS_2_Pin, MCP_CS_3_Pin, MCP_CS_4_Pin, MCP_CS_5_Pin, MCP_CS_6_Pin, MCP_CS_7_Pin, MCP_CS_8_Pin};
GPIO_TypeDef * CSPIN_Port[]={MCP_CS_1_GPIO_Port, MCP_CS_2_GPIO_Port, MCP_CS_3_GPIO_Port, MCP_CS_4_GPIO_Port, MCP_CS_5_GPIO_Port, MCP_CS_6_GPIO_Port, MCP_CS_7_GPIO_Port, MCP_CS_8_GPIO_Port};

#define SPI_CAN                 &hspi2
#define SPI_TIMEOUT             10

/* Prototypes */
static void SPI_Tx(uint8_t data);
static void SPI_TxBuffer(uint8_t *buffer, uint8_t length);
static uint8_t SPI_Rx(void);
static void SPI_RxBuffer(uint8_t *buffer, uint8_t length);

/* MCP2515 초기화 */

void DISABLE_CAN(void)
{
	for(int i = 0 ; i < 8 ; i++)
		HAL_GPIO_WritePin(CSPIN_Port[i], CSPIN[i], 1);
}

void DIASABLE_SINGLE_CAN(int index){

	HAL_GPIO_WritePin(CSPIN_Port[index], CSPIN[index], 1);

}


void MCP2515_Select(uint8_t Index, uint16_t baud)
{
	 MCP_CS_Port = CSPIN_Port[Index];
	 MCP_CS_Pin = CSPIN[Index];

	 CANSPI_Initialize(baud);

}

void MCP2515_CS_HIGH()
{
	HAL_GPIO_WritePin(MCP_CS_Port,MCP_CS_Pin, GPIO_PIN_SET);
}

void MCP2515_CS_LOW()
{
	HAL_GPIO_WritePin(MCP_CS_Port,MCP_CS_Pin, GPIO_PIN_RESET);
}

bool MCP2515_Initialize(void)
{
  MCP2515_CS_HIGH();

  uint8_t loop = 10;

  do {
    if(HAL_SPI_GetState(SPI_CAN) == HAL_SPI_STATE_READY)
      return true;

    loop--;
  } while(loop > 0);

  return false;
}


bool MCP2515_SetConfigMode(void)
{

  MCP2515_WriteByte(MCP2515_CANCTRL, 0x80);

  uint8_t loop = 10;

  do {
    if((MCP2515_ReadByte(MCP2515_CANSTAT) & 0xE0) == 0x80)
      return true;

    loop--;
  } while(loop > 0);

  return false;
}


bool MCP2515_SetNormalMode(void)
{

  MCP2515_WriteByte(MCP2515_CANCTRL, 0x00);

  uint8_t loop = 10;

  do {
    if((MCP2515_ReadByte(MCP2515_CANSTAT) & 0xE0) == 0x00)
      return true;

    loop--;
  } while(loop > 0);

  return false;
}


bool MCP2515_SetSleepMode(void)
{

  MCP2515_WriteByte(MCP2515_CANCTRL, 0x20);

  uint8_t loop = 10;

  do {

    if((MCP2515_ReadByte(MCP2515_CANSTAT) & 0xE0) == 0x20)
      return true;

    loop--;
  } while(loop > 0);

  return false;
}


void MCP2515_Reset(void)
{
  MCP2515_CS_LOW();

  SPI_Tx(MCP2515_RESET);

  MCP2515_CS_HIGH();
}


uint8_t MCP2515_ReadByte (uint8_t address)
{
  uint8_t retVal;

  MCP2515_CS_LOW();

  SPI_Tx(MCP2515_READ);
  SPI_Tx(address);
  retVal = SPI_Rx();

  MCP2515_CS_HIGH();

  return retVal;
}


void MCP2515_ReadRxSequence(uint8_t instruction, uint8_t *data, uint8_t length)
{
  MCP2515_CS_LOW();

  SPI_Tx(instruction);
  SPI_RxBuffer(data, length);

  MCP2515_CS_HIGH();
}


void MCP2515_WriteByte(uint8_t address, uint8_t data)
{
  MCP2515_CS_LOW();

  SPI_Tx(MCP2515_WRITE);
  SPI_Tx(address);
  SPI_Tx(data);

  MCP2515_CS_HIGH();
}


void MCP2515_WriteByteSequence(uint8_t startAddress, uint8_t endAddress, uint8_t *data)
{
  MCP2515_CS_LOW();

  SPI_Tx(MCP2515_WRITE);
  SPI_Tx(startAddress);
  SPI_TxBuffer(data, (endAddress - startAddress + 1));

  MCP2515_CS_HIGH();
}


void MCP2515_LoadTxSequence(uint8_t instruction, uint8_t *idReg, uint8_t dlc, uint8_t *data)
{
  MCP2515_CS_LOW();

  SPI_Tx(instruction);
  SPI_TxBuffer(idReg, 4);
  SPI_Tx(dlc);
  SPI_TxBuffer(data, dlc);

  MCP2515_CS_HIGH();
}


void MCP2515_LoadTxBuffer(uint8_t instruction, uint8_t data)
{
  MCP2515_CS_LOW();

  SPI_Tx(instruction);
  SPI_Tx(data);

  MCP2515_CS_HIGH();
}


void MCP2515_RequestToSend(uint8_t instruction)
{
  MCP2515_CS_LOW();

  SPI_Tx(instruction);

  MCP2515_CS_HIGH();
}


uint8_t MCP2515_ReadStatus(void)
{
  uint8_t retVal;

  MCP2515_CS_LOW();

  SPI_Tx(MCP2515_READ_STATUS);
  retVal = SPI_Rx();

  MCP2515_CS_HIGH();

  return retVal;
}


uint8_t MCP2515_GetRxStatus(void)
{
  uint8_t retVal;

  MCP2515_CS_LOW();

  SPI_Tx(MCP2515_RX_STATUS);
  retVal = SPI_Rx();

  MCP2515_CS_HIGH();

  return retVal;
}


void MCP2515_BitModify(uint8_t address, uint8_t mask, uint8_t data)
{
  MCP2515_CS_LOW();

  SPI_Tx(MCP2515_BIT_MOD);
  SPI_Tx(address);
  SPI_Tx(mask);
  SPI_Tx(data);

  MCP2515_CS_HIGH();
}


static void SPI_Tx(uint8_t data)
{
  HAL_SPI_Transmit(SPI_CAN, &data, 1, SPI_TIMEOUT);
}


static void SPI_TxBuffer(uint8_t *buffer, uint8_t length)
{
  HAL_SPI_Transmit(SPI_CAN, buffer, length, SPI_TIMEOUT);
}


static uint8_t SPI_Rx(void)
{
  uint8_t retVal;
  HAL_SPI_Receive(SPI_CAN, &retVal, 1, SPI_TIMEOUT);
  return retVal;
}


static void SPI_RxBuffer(uint8_t *buffer, uint8_t length)
{
  HAL_SPI_Receive(SPI_CAN, buffer, length, SPI_TIMEOUT);
}

