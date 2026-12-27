/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    key.c
  * @brief   Key scan on PA3 / PA5 / PA6, called from the 10 ms TIM14 interrupt.
  *          Keys are active low (pressed = 0), internal pull-up enabled.
  ******************************************************************************
  */
/* USER CODE END Header */

#include "key.h"
#include "tim.h"
#include "gpio.h"
#include <stdio.h>


#define KEY_COUNT           3U
#define KEY_DEBOUNCE_TICKS  2U   /* 2 x 10 ms = 20 ms stable time */

static const uint16_t key_pins[KEY_COUNT]  = {GPIO_PIN_3, GPIO_PIN_5, GPIO_PIN_6};
static const uint8_t  key_codes[KEY_COUNT] = {KEY_POWER, KEY_SENS, KEY_RESET};

static uint8_t key_counters[KEY_COUNT];        /* debounce counters            */
static uint8_t key_pressed[KEY_COUNT];         /* debounced state, 1 = down    */
static volatile uint8_t key_event = KEY_NONE;  /* last pressed key, read/clear */





void Key_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOA_CLK_ENABLE();
  GPIO_InitStruct.Pin = GPIO_PIN_3 | GPIO_PIN_5 | GPIO_PIN_6;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

/**
  * @brief  Sample the three keys, must be called every 10 ms (from TIM14 ISR).
  */
void Key_Scan10ms(void)
{
  uint8_t i;
  uint8_t pressed;

  for (i = 0U; i < KEY_COUNT; i++)
  {
    pressed = (HAL_GPIO_ReadPin(GPIOA, key_pins[i]) == GPIO_PIN_RESET) ? 1U : 0U;

    if (pressed == key_pressed[i])
    {
      key_counters[i] = 0U;
      continue;
    }

    if (key_counters[i] < KEY_DEBOUNCE_TICKS)
    {
      key_counters[i]++;
    }

    if (key_counters[i] >= KEY_DEBOUNCE_TICKS)
    {
      key_counters[i] = 0U;
      key_pressed[i]  = pressed;
      if (pressed != 0U)
      {
        key_event = key_codes[i];   /* new press -> latch key value */
      }
    }
  }
}

/**
  * @brief  Get the last pressed key and clear the pending event.
  * @retval KEY_NONE if no key was pressed since the last call.
  */
uint8_t Key_GetValue(void)
{
  uint8_t value = key_event;

  key_event = KEY_NONE;
  return value;
}

void Key_handle(void)
{
    uint8_t  key;

    /* Report the key latched by the 10 ms scan (KEY_NONE if no new press) */
    key = Key_GetValue();
    switch (key)
    {
      case KEY_POWER:
        /* POWER key: raise PA2 (PW_EN) and keep it latched high */
        HAL_GPIO_WritePin(PW_EN_GPIO_Port, PW_EN_Pin, GPIO_PIN_SET);
        printf("KEY=POWER  PW_EN=HIGH\r\n");
        break;
      case KEY_SENS:
        pwm_config_index++;
        if (pwm_config_index >= PWM_CONFIG_COUNT)
        {
          pwm_config_index = 0U;
        }
        s.pwm_freq_hz = pwm_freq_hz[pwm_config_index];//updated frequency
        s.pwm_duty = pwm_duty_pct[pwm_config_index];//updated duty
        pwm_configured = 0U;
//        PWM_SetFrequency(pwm_freq_hz[pwm_config_index]);
 //       PWM_SetDuty(pwm_duty_pct[pwm_config_index]);
 //       printf("KEY=SENS  PWM=%luHz  %u%%\r\n",
 //              pwm_freq_hz[pwm_config_index], pwm_duty_pct[pwm_config_index]);
        break;
      case KEY_RESET:
        printf("KEY=RESET\r\n");
        break;
      default:
        break;
    }
}
