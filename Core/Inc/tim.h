/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    tim.h
  * @brief   This file contains all the function prototypes for
  *          the tim.c file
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
#ifndef __TIM_H__
#define __TIM_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */
#define PWM_CONFIG_COUNT    3U

extern const uint32_t pwm_freq_hz[PWM_CONFIG_COUNT];
extern const uint8_t  pwm_duty_pct[PWM_CONFIG_COUNT];
extern uint8_t pwm_config_index;
extern uint8_t pwm_configured;
/* USER CODE END Includes */

extern TIM_HandleTypeDef htim1;

/* USER CODE BEGIN Private defines */
extern TIM_HandleTypeDef htim14;
/* USER CODE END Private defines */

void MX_TIM1_Init(void);

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* USER CODE BEGIN Prototypes */
void MX_TIM14_Init(void);

/* PWM output on PA1 (TIM1_CH2) */
void PWM_Init(void);
void PWM_SetFrequency(uint32_t freq_hz);
void PWM_SetDuty(uint8_t duty_pct);
/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __TIM_H__ */

