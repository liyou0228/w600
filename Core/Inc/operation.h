/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    operation.h
  * @brief   Application operation interface for W600.
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __OPERATION_H__
#define __OPERATION_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

void Ope_handle(void);

/* PWM output on PA1 (TIM1_CH2) */
void PWM_Init(void);
void PWM_SetFrequency(uint32_t freq_hz);
void PWM_SetDuty(uint8_t duty_pct);


#ifdef __cplusplus
}
#endif

#endif /* __OPERATION_H__ */
