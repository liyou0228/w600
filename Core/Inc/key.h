/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    key.h
  * @brief   Key scan interface: PA3 / PA5 / PA6, sampled every 10 ms.
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __KEY_H__
#define __KEY_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

/* Key values returned by Key_GetValue() */
#define KEY_NONE   0U
#define KEY_POWER  1U   /* PA3 */
#define KEY_SENS   2U   /* PA5 */
#define KEY_RESET  3U   /* PA6 */

void Key_Init(void);
void Key_Scan10ms(void);
uint8_t Key_GetValue(void);
void Key_handle(void);



#ifdef __cplusplus
}
#endif

#endif /* __KEY_H__ */
