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
#define IRQ_Pin GPIO_PIN_1
#define IRQ_GPIO_Port GPIOB
#define IRQ_EXTI_IRQn EXTI1_IRQn
#define NSS_Pin GPIO_PIN_8
#define NSS_GPIO_Port GPIOA
#define CNS_Pin GPIO_PIN_9
#define CNS_GPIO_Port GPIOA
#define CE_Pin GPIO_PIN_10
#define CE_GPIO_Port GPIOA

/* USER CODE BEGIN Private defines */
extern ADC_HandleTypeDef hadc2;
//extern UART_HandleTypeDef huart1;
extern SPI_HandleTypeDef hspi1;
extern SPI_HandleTypeDef hspi2;

extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim3;
extern TIM_HandleTypeDef htim4;

extern uint8_t data_adc[5];
extern void ADC_Select_Channel(uint32_t channel);
extern void Read_sensor(void);
extern void Follow_Line(void);
extern uint8_t left_motor_speed;
extern uint8_t right_motor_speed;

#define NSS_low  HAL_GPIO_WritePin(NSS_GPIO_Port, NSS_Pin, 0);
#define NSS_high HAL_GPIO_WritePin(NSS_GPIO_Port, NSS_Pin, 1);
void Send_Slave(uint8_t * data, uint8_t leng);
void handle_data_in( uint8_t *data_nrf, uint8_t *data_slave);
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
