/**
  ******************************************************************************
  * @file    operation.c
  * @brief   Application operation functions for W600.
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "operation.h"
#include "adc.h"
#include "tim.h"
#include <stdio.h>

/* Battery voltage divider on PA0: pin voltage = VBAT * 1/4 */
#define RES_UP   10000U
#define RES_DOWN 10000U
#define VBAT_DIVIDER_RATIO ((RES_UP + RES_DOWN) / RES_DOWN)

/* Sampling periods (adjustable) */
#define PA4_SAMPLE_PERIOD_MS   200U
#define PA0_SAMPLE_PERIOD_MS   30000U

/* PWM output on PA1 (TIM1_CH2), TIM1 kernel clock = 48 MHz */
#define PWM_TIM_CLK_HZ       48000000U
#define PWM_TIM_PERIOD_MAX   65536U
#define PWM_DEFAULT_FREQ_HZ  12000U
#define PWM_DEFAULT_DUTY_PCT 70U

static uint32_t pwm_freq_hz  = PWM_DEFAULT_FREQ_HZ;
static uint8_t  pwm_duty_pct = PWM_DEFAULT_DUTY_PCT;

/* Recalculate prescaler/auto-reload from the requested frequency and apply duty */
static void PWM_Apply(void)
{
  uint32_t psc    = 0U;
  uint32_t period = PWM_TIM_CLK_HZ / pwm_freq_hz;

  if (period == 0U)
  {
    period = 1U;
  }
  while (period > PWM_TIM_PERIOD_MAX)
  {
    psc++;
    period = PWM_TIM_CLK_HZ / (pwm_freq_hz * (psc + 1U));
  }

  __HAL_TIM_SET_PRESCALER(&htim1, psc);
  __HAL_TIM_SET_AUTORELOAD(&htim1, period - 1U);
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, (period * pwm_duty_pct) / 100U);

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
  pwm_freq_hz = freq_hz;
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
  pwm_duty_pct = duty_pct;
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2,
                        (((uint32_t)htim1.Instance->ARR + 1U) * pwm_duty_pct) / 100U);
}

/* Sampling state machine */
typedef enum
{
  OPE_STATE_WAIT = 0,
  OPE_STATE_SAMPLE_PA4,
  OPE_STATE_SAMPLE_PA0
} Ope_State;

void Ope_handle(void)
{
    static Ope_State state = OPE_STATE_WAIT;
    static uint32_t pa4_last_ms = 0U;
    static uint32_t pa0_last_ms = 0U;
    uint32_t adc_raw;
    uint32_t vbat_raw;
    uint32_t now = HAL_GetTick();

    switch (state)
    {
      case OPE_STATE_WAIT:
        if ((now - pa4_last_ms) >= PA4_SAMPLE_PERIOD_MS)
        {
          pa4_last_ms = now;
          state = OPE_STATE_SAMPLE_PA4;
        }
        else if ((now - pa0_last_ms) >= PA0_SAMPLE_PERIOD_MS)
        {
          pa0_last_ms = now;
          state = OPE_STATE_SAMPLE_PA0;
        }
        break;

      case OPE_STATE_SAMPLE_PA4:
        adc_raw = ADC1_ReadFiltered();
        printf("ADC=%4lu  %4lu mV\r\n", adc_raw, (adc_raw * 3300U + 2047U) / 4095U);
        state = OPE_STATE_WAIT;
        break;

      case OPE_STATE_SAMPLE_PA0:
        vbat_raw = ADC1_ReadBatteryRaw();
        printf("-------------VBAT=%4lu  %5lu mV\r\n", vbat_raw,
               (vbat_raw * (3300U * VBAT_DIVIDER_RATIO) + 2047U) / 4095U);
        state = OPE_STATE_WAIT;
        break;

      default:
        state = OPE_STATE_WAIT;
        break;
    }
}

