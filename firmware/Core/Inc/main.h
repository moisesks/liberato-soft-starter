/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2020 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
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
#define LD1_Pin GPIO_PIN_13
#define LD1_GPIO_Port GPIOC
#define Det_Zero_Pin GPIO_PIN_0
#define Det_Zero_GPIO_Port GPIOA
#define Det_Zero_EXTI_IRQn EXTI0_IRQn
#define D4_Pin GPIO_PIN_0
#define D4_GPIO_Port GPIOB
#define D5_Pin GPIO_PIN_1
#define D5_GPIO_Port GPIOB
#define D6_Pin GPIO_PIN_10
#define D6_GPIO_Port GPIOB
#define D7_Pin GPIO_PIN_11
#define D7_GPIO_Port GPIOB
#define B3_Pin GPIO_PIN_12
#define B3_GPIO_Port GPIOB
#define B2_Pin GPIO_PIN_13
#define B2_GPIO_Port GPIOB
#define B1_Pin GPIO_PIN_14
#define B1_GPIO_Port GPIOB
#define B4_Pin GPIO_PIN_15
#define B4_GPIO_Port GPIOB
#define Out_Pwm_Pin GPIO_PIN_8
#define Out_Pwm_GPIO_Port GPIOA
#define B5_Pin GPIO_PIN_9
#define B5_GPIO_Port GPIOA
#define Break2_Pin GPIO_PIN_10
#define Break2_GPIO_Port GPIOA
#define Break1_Pin GPIO_PIN_11
#define Break1_GPIO_Port GPIOA
#define Sobre_corrente_Pin GPIO_PIN_5
#define Sobre_corrente_GPIO_Port GPIOB
#define ByPass_Pin GPIO_PIN_6
#define ByPass_GPIO_Port GPIOB
#define LCD_RS_Pin GPIO_PIN_8
#define LCD_RS_GPIO_Port GPIOB
#define LCD_EN_Pin GPIO_PIN_9
#define LCD_EN_GPIO_Port GPIOB
/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
