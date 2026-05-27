#ifndef __HAL_TIM_H
#define __HAL_TIM_H

#include "stm32f1xx_hal.h"

extern TIM_HandleTypeDef htim1;
extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim3;
extern TIM_HandleTypeDef htim4;

void HAL_TIM_SetCompare(TIM_HandleTypeDef *htim, uint32_t Channel, uint32_t Compare);
int16_t HAL_TIM_GetCounter(TIM_HandleTypeDef *htim);
void HAL_TIM_SetCounter(TIM_HandleTypeDef *htim, uint32_t Counter);

#endif