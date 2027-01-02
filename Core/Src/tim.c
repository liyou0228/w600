/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    tim.c
  * @brief   This file provides code for the configuration
  *          of the TIM instances.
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
/* Includes ------------------------------------------------------------------*/
#include "tim.h"

/* USER CODE BEGIN 0 */
/* PWM output on PA1 (TIM1_CH2), TIM1 kernel clock = 48 MHz */
#define PWM_TIM_CLK_HZ       48000000U
#define PWM_TIM_PERIOD_MAX   65536U
#define PWM_DEFAULT_FREQ_HZ  12000U
#define PWM_DEFAULT_DUTY_PCT 70U

static uint32_t pwm_current_freq_hz  = PWM_DEFAULT_FREQ_HZ;
static uint8_t  pwm_current_duty_pct = PWM_DEFAULT_DUTY_PCT;

const uint32_t pwm_freq_hz[PWM_CONFIG_COUNT]  = {15000U, 12000U, 25000U};
const uint8_t  pwm_duty_pct[PWM_CONFIG_COUNT] = {30U, 50U, 65U};
uint8_t pwm_config_index = 0U;
uint8_t pwm_configured = 0U;

/* Recalculate prescaler/auto-reload from the requested frequency and apply duty */
static void PWM_Apply(void)
{
  uint32_t psc    = 0U;
  uint32_t period = PWM_TIM_CLK_HZ / pwm_current_freq_hz;

  if (period == 0U)
  {
    period = 1U;
  }
  while (period > PWM_TIM_PERIOD_MAX)
  {
    psc++;
    period = PWM_TIM_CLK_HZ / (pwm_current_freq_hz * (psc + 1U));
  }

  __HAL_TIM_SET_PRESCALER(&htim1, psc);
  __HAL_TIM_SET_AUTORELOAD(&htim1, period - 1U);
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, (period * pwm_current_duty_pct) / 100U);

  /* Force an update so PSC/ARR take effect immediately */
  htim1.Instance->EGR = TIM_EGR_UG;
  __HAL_TIM_CLEAR_FLAG(&htim1, TIM_FLAG_UPDATE);
}

/**
  * @brief  Apply the default PWM settings (12 kHz, 70 %) on PA1 (TIM1_CH2).
  */
void PWM_Init(void)
{
  PWM_Apply();
}

/**
  * @brief  Set PWM output frequency on PA1 (TIM1_CH2).
  * @param  freq_hz: target frequency in Hz (1 Hz .. PWM_TIM_CLK_HZ)
  */
void PWM_SetFrequency(uint32_t freq_hz)
{
  if (freq_hz == 0U)
  {
    return;
  }
  pwm_current_freq_hz = freq_hz;
  PWM_Apply();
}

/**
  * @brief  Set PWM duty cycle on PA1 (TIM1_CH2), current frequency is kept.
  * @param  duty_pct: duty cycle in percent (0 .. 100)
  */
void PWM_SetDuty(uint8_t duty_pct)
{
  if (duty_pct > 100U)
  {
    duty_pct = 100U;
  }
  pwm_current_duty_pct = duty_pct;
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2,
                        (((uint32_t)htim1.Instance->ARR + 1U) * pwm_current_duty_pct) / 100U);
}

/* 10 ms time base for key scanning (TIM14, APB timer clock = 48 MHz) */
#define KEY_TIM_CLK_HZ   48000000U
#define KEY_TIM_PSC      (KEY_TIM_CLK_HZ / 1000000U)          /* 1 MHz counter */
#define KEY_TIM_PERIOD   (1000000U / 100U - 1U)               /* 100 Hz -> 10 ms */

TIM_HandleTypeDef htim14;

/* USER CODE END 0 */

TIM_HandleTypeDef htim1;

/* TIM1 init function */
void MX_TIM1_Init(void)
{

  /* USER CODE BEGIN TIM1_Init 0 */

  /* USER CODE END TIM1_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 0;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 65535;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_OC_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterOutputTrigger2 = TIM_TRGO2_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_TIMING;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_OC_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime = 0;
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.BreakFilter = 0;
  sBreakDeadTimeConfig.BreakAFMode = TIM_BREAK_AFMODE_INPUT;
  sBreakDeadTimeConfig.Break2State = TIM_BREAK2_DISABLE;
  sBreakDeadTimeConfig.Break2Polarity = TIM_BREAK2POLARITY_HIGH;
  sBreakDeadTimeConfig.Break2Filter = 0;
  sBreakDeadTimeConfig.Break2AFMode = TIM_BREAK_AFMODE_INPUT;
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&htim1, &sBreakDeadTimeConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */
  /* PA1 (TIM1_CH2) as PWM output: default 12 kHz, 70 % duty */
  {
    TIM_OC_InitTypeDef sPwmConfig = {0};

    sPwmConfig.OCMode = TIM_OCMODE_PWM1;
    sPwmConfig.Pulse = 0;
    sPwmConfig.OCPolarity = TIM_OCPOLARITY_HIGH;
    sPwmConfig.OCNPolarity = TIM_OCNPOLARITY_HIGH;
    sPwmConfig.OCFastMode = TIM_OCFAST_DISABLE;
    sPwmConfig.OCIdleState = TIM_OCIDLESTATE_RESET;
    sPwmConfig.OCNIdleState = TIM_OCNIDLESTATE_RESET;
    if (HAL_TIM_PWM_ConfigChannel(&htim1, &sPwmConfig, TIM_CHANNEL_2) != HAL_OK)
    {
      Error_Handler();
    }
    PWM_Init();
    if (HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2) != HAL_OK)
    {
      Error_Handler();
    }
  }
  /* USER CODE END TIM1_Init 2 */
  HAL_TIM_MspPostInit(&htim1);

}

void HAL_TIM_Base_MspInit(TIM_HandleTypeDef* tim_baseHandle)
{

  if(tim_baseHandle->Instance==TIM1)
  {
  /* USER CODE BEGIN TIM1_MspInit 0 */

  /* USER CODE END TIM1_MspInit 0 */
    /* TIM1 clock enable */
    __HAL_RCC_TIM1_CLK_ENABLE();
  /* USER CODE BEGIN TIM1_MspInit 1 */

  /* USER CODE END TIM1_MspInit 1 */
  }
  /* 10 ms key-scan time base */
  if (tim_baseHandle->Instance == TIM14)
  {
    __HAL_RCC_TIM14_CLK_ENABLE();

    HAL_NVIC_SetPriority(TIM14_IRQn, 1U, 0U);
    HAL_NVIC_EnableIRQ(TIM14_IRQn);
  }
}
void HAL_TIM_MspPostInit(TIM_HandleTypeDef* timHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(timHandle->Instance==TIM1)
  {
  /* USER CODE BEGIN TIM1_MspPostInit 0 */

  /* USER CODE END TIM1_MspPostInit 0 */

    __HAL_RCC_GPIOA_CLK_ENABLE();
    /**TIM1 GPIO Configuration
    PA1     ------> TIM1_CH2
    */
    GPIO_InitStruct.Pin = GPIO_PIN_1;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF5_TIM1;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* USER CODE BEGIN TIM1_MspPostInit 1 */

  /* USER CODE END TIM1_MspPostInit 1 */
  }

}

void HAL_TIM_Base_MspDeInit(TIM_HandleTypeDef* tim_baseHandle)
{

  if(tim_baseHandle->Instance==TIM1)
  {
  /* USER CODE BEGIN TIM1_MspDeInit 0 */

  /* USER CODE END TIM1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_TIM1_CLK_DISABLE();
  /* USER CODE BEGIN TIM1_MspDeInit 1 */

  /* USER CODE END TIM1_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */

/**
  * @brief  Configure TIM14 as a 10 ms periodic interrupt source (key scanning).
  */
void MX_TIM14_Init(void)
{
  TIM_ClockConfigTypeDef sClockSourceConfig = {0};

  htim14.Instance = TIM14;
  htim14.Init.Prescaler = KEY_TIM_PSC - 1U;
  htim14.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim14.Init.Period = KEY_TIM_PERIOD;
  htim14.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim14.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim14) != HAL_OK)
  {
    Error_Handler();
  }

  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim14, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE END 1 */
