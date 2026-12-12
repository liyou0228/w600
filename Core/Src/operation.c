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

    if (pwm_configured == 0U)
    {
      PWM_SetFrequency(pwm_freq_hz[pwm_config_index]);
      PWM_SetDuty(pwm_duty_pct[pwm_config_index]);
      printf("PWM=%luHz  %u%%\r\n",
             pwm_freq_hz[pwm_config_index], pwm_duty_pct[pwm_config_index]);
      pwm_configured = 1U;
    }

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

