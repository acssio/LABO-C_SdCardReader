/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#include "stm32f7xx_hal.h"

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
#define DC_LCD_Pin GPIO_PIN_8
#define DC_LCD_GPIO_Port GPIOB
#define JOY_UP_Pin GPIO_PIN_9
#define JOY_UP_GPIO_Port GPIOB
#define uSD_Detect_Pin GPIO_PIN_13
#define uSD_Detect_GPIO_Port GPIOC
#define JOY_LEFT_Pin GPIO_PIN_7
#define JOY_LEFT_GPIO_Port GPIOF
#define nCS_LCD_Pin GPIO_PIN_6
#define nCS_LCD_GPIO_Port GPIOF
#define JOY_RIGHT_Pin GPIO_PIN_10
#define JOY_RIGHT_GPIO_Port GPIOF
#define nRST_LCD_Pin GPIO_PIN_9
#define nRST_LCD_GPIO_Port GPIOF
#define JOY_DOWN_Pin GPIO_PIN_0
#define JOY_DOWN_GPIO_Port GPIOA
#define JOY_CENTER_Pin GPIO_PIN_14
#define JOY_CENTER_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
