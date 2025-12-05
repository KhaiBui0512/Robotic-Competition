/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "stm32f1xx_hal.h"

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

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define DCL1_A_Pin GPIO_PIN_4
#define DCL1_A_GPIO_Port GPIOA
#define DCL1_B_Pin GPIO_PIN_5
#define DCL1_B_GPIO_Port GPIOA
#define DCL2_A_Pin GPIO_PIN_6
#define DCL2_A_GPIO_Port GPIOA
#define DCL2_B_Pin GPIO_PIN_7
#define DCL2_B_GPIO_Port GPIOA
#define IQR_Pin GPIO_PIN_0
#define IQR_GPIO_Port GPIOB
#define IQR_EXTI_IRQn EXTI0_IRQn
#define CE_Pin GPIO_PIN_10
#define CE_GPIO_Port GPIOB
#define CNS_Pin GPIO_PIN_11
#define CNS_GPIO_Port GPIOB
#define DCR1_A_Pin GPIO_PIN_8
#define DCR1_A_GPIO_Port GPIOA
#define DCR1_B_Pin GPIO_PIN_9
#define DCR1_B_GPIO_Port GPIOA
#define DCR2_A_Pin GPIO_PIN_10
#define DCR2_A_GPIO_Port GPIOA
#define DCR2_B_Pin GPIO_PIN_11
#define DCR2_B_GPIO_Port GPIOA
#define Dir_Step_Pin GPIO_PIN_7
#define Dir_Step_GPIO_Port GPIOB
#define EN_Step_Pin GPIO_PIN_8
#define EN_Step_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */
extern SPI_HandleTypeDef hspi1;
extern SPI_HandleTypeDef hspi2;

extern TIM_HandleTypeDef htim1;
extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim4;

#define L1A_high HAL_GPIO_WritePin(DCL1_A_GPIO_Port, DCL1_A_Pin, 1);
#define L1A_low  HAL_GPIO_WritePin(DCL1_A_GPIO_Port, DCL1_A_Pin, 0);
#define L1B_high HAL_GPIO_WritePin(DCL1_B_GPIO_Port, DCL1_B_Pin, 1);
#define L1B_low  HAL_GPIO_WritePin(DCL1_B_GPIO_Port, DCL1_B_Pin, 0);

#define L2A_high HAL_GPIO_WritePin(DCL2_A_GPIO_Port, DCL2_A_Pin, 1);
#define L2A_low  HAL_GPIO_WritePin(DCL2_A_GPIO_Port, DCL2_A_Pin, 0);
#define L2B_high HAL_GPIO_WritePin(DCL2_B_GPIO_Port, DCL2_B_Pin, 1);
#define L2B_low  HAL_GPIO_WritePin(DCL2_B_GPIO_Port, DCL2_B_Pin, 0);

#define R1A_high HAL_GPIO_WritePin(DCR1_A_GPIO_Port, DCR1_A_Pin, 1);
#define R1A_low  HAL_GPIO_WritePin(DCR1_A_GPIO_Port, DCR1_A_Pin, 0);
#define R1B_high HAL_GPIO_WritePin(DCR1_B_GPIO_Port, DCR1_B_Pin, 1);
#define R1B_low  HAL_GPIO_WritePin(DCR1_B_GPIO_Port, DCR1_B_Pin, 0);

#define R2A_high HAL_GPIO_WritePin(DCR2_A_GPIO_Port, DCR2_A_Pin, 1);
#define R2A_low  HAL_GPIO_WritePin(DCR2_A_GPIO_Port, DCR2_A_Pin, 0);
#define R2B_high HAL_GPIO_WritePin(DCR2_B_GPIO_Port, DCR2_B_Pin, 1);
#define R2B_low  HAL_GPIO_WritePin(DCR2_B_GPIO_Port, DCR2_B_Pin, 0);

#define dir_low  HAL_GPIO_WritePin(Dir_Step_GPIO_Port, Dir_Step_Pin, 0);
#define dir_high HAL_GPIO_WritePin(Dir_Step_GPIO_Port, Dir_Step_Pin, 1);
#define en_low   HAL_GPIO_WritePin(EN_Step_GPIO_Port, EN_Step_Pin, 0);
#define en_high  HAL_GPIO_WritePin(EN_Step_GPIO_Port, EN_Step_Pin, 1);

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
