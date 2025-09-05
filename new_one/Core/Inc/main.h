/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define BUZ_Pin GPIO_PIN_4
#define BUZ_GPIO_Port GPIOE
#define BAT_Bak_IN_Pin GPIO_PIN_5
#define BAT_Bak_IN_GPIO_Port GPIOE
#define MQ2_IN_Pin GPIO_PIN_0
#define MQ2_IN_GPIO_Port GPIOC
#define SD_CS_Pin GPIO_PIN_4
#define SD_CS_GPIO_Port GPIOA
#define SD_SCK_Pin GPIO_PIN_5
#define SD_SCK_GPIO_Port GPIOA
#define SD_MISO_Pin GPIO_PIN_6
#define SD_MISO_GPIO_Port GPIOA
#define SD_MOSI_Pin GPIO_PIN_7
#define SD_MOSI_GPIO_Port GPIOA
#define PISO_SH_2_Pin GPIO_PIN_4
#define PISO_SH_2_GPIO_Port GPIOC
#define PISO_DIN_2_Pin GPIO_PIN_5
#define PISO_DIN_2_GPIO_Port GPIOC
#define PISO_CLK_Pin GPIO_PIN_0
#define PISO_CLK_GPIO_Port GPIOB
#define PISO_SH_1_Pin GPIO_PIN_1
#define PISO_SH_1_GPIO_Port GPIOB
#define PISO_DIN_1_Pin GPIO_PIN_7
#define PISO_DIN_1_GPIO_Port GPIOE
#define PISO_CE_Pin GPIO_PIN_8
#define PISO_CE_GPIO_Port GPIOE
#define RFID_CS_Pin GPIO_PIN_12
#define RFID_CS_GPIO_Port GPIOE
#define RFID_RST_Pin GPIO_PIN_15
#define RFID_RST_GPIO_Port GPIOE
#define MCP_SCK_Pin GPIO_PIN_13
#define MCP_SCK_GPIO_Port GPIOB
#define MCP_MISO_Pin GPIO_PIN_14
#define MCP_MISO_GPIO_Port GPIOB
#define MCP_MOSI_Pin GPIO_PIN_15
#define MCP_MOSI_GPIO_Port GPIOB
#define SIPO_OUT_1_Pin GPIO_PIN_8
#define SIPO_OUT_1_GPIO_Port GPIOD
#define SIPO_LA_1_Pin GPIO_PIN_9
#define SIPO_LA_1_GPIO_Port GPIOD
#define SIPO_OUT_2_Pin GPIO_PIN_10
#define SIPO_OUT_2_GPIO_Port GPIOD
#define SIPO_LA_2_Pin GPIO_PIN_11
#define SIPO_LA_2_GPIO_Port GPIOD
#define SIPO_OUT_3_Pin GPIO_PIN_12
#define SIPO_OUT_3_GPIO_Port GPIOD
#define SIPO_LA_3_Pin GPIO_PIN_13
#define SIPO_LA_3_GPIO_Port GPIOD
#define SIPO_OUT_4_Pin GPIO_PIN_14
#define SIPO_OUT_4_GPIO_Port GPIOD
#define SIPO_LA_4_Pin GPIO_PIN_15
#define SIPO_LA_4_GPIO_Port GPIOD
#define SIM_RST_Pin GPIO_PIN_8
#define SIM_RST_GPIO_Port GPIOC
#define RE_485_Pin GPIO_PIN_15
#define RE_485_GPIO_Port GPIOA
#define DE_485_Pin GPIO_PIN_12
#define DE_485_GPIO_Port GPIOC
#define SIPO_RST_Pin GPIO_PIN_0
#define SIPO_RST_GPIO_Port GPIOD
#define SIPO_CLK_Pin GPIO_PIN_1
#define SIPO_CLK_GPIO_Port GPIOD
#define MCP_CS_8_Pin GPIO_PIN_3
#define MCP_CS_8_GPIO_Port GPIOD
#define MCP_CS_7_Pin GPIO_PIN_4
#define MCP_CS_7_GPIO_Port GPIOD
#define MCP_CS_6_Pin GPIO_PIN_5
#define MCP_CS_6_GPIO_Port GPIOD
#define MCP_CS_5_Pin GPIO_PIN_6
#define MCP_CS_5_GPIO_Port GPIOD
#define MCP_CS_4_Pin GPIO_PIN_7
#define MCP_CS_4_GPIO_Port GPIOD
#define MCP_CS_3_Pin GPIO_PIN_3
#define MCP_CS_3_GPIO_Port GPIOB
#define MCP_CS_2_Pin GPIO_PIN_4
#define MCP_CS_2_GPIO_Port GPIOB
#define MCP_CS_1_Pin GPIO_PIN_7
#define MCP_CS_1_GPIO_Port GPIOB
/* USER CODE BEGIN Private defines */
typedef enum {
	false,true
} bool;
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
