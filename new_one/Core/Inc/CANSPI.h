/*
 * CANSPI.h
 *
 *  Created on: Mar 28, 2022
 *      Author: Atm
 */
#ifndef __CAN_SPI_H
#define	__CAN_SPI_H

#include "main.h"

typedef union {
  struct {
    uint8_t idType;
    uint32_t id;
    uint8_t dlc;
    uint8_t rtr;  // added by vinay
    uint8_t data[8];
  } frame;
} uCAN_MSG;

#define dSTANDARD_CAN_MSG_ID_2_0B 1
#define dEXTENDED_CAN_MSG_ID_2_0B 2


bool CANSPI_Initialize(uint16_t baud);
void CANSPI_Sleep(void);
uint8_t CANSPI_Transmit(uCAN_MSG *tempCanMsg);
uint8_t CANSPI_Receive(uCAN_MSG *tempCanMsg);
uint8_t CANSPI_messagesInBuffer(void);
uint8_t CANSPI_isBussOff(void);
uint8_t CANSPI_isRxErrorPassive(void);
uint8_t CANSPI_isTxErrorPassive(void);

#endif	/* __CAN_SPI_H */
