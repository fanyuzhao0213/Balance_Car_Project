#include "hal_tim.h"

void HAL_TIM_SetCompare(TIM_HandleTypeDef *htim, uint32_t Channel, uint32_t Compare)
{
    __HAL_TIM_SET_COMPARE(htim, Channel, Compare);
}

int16_t HAL_TIM_GetCounter(TIM_HandleTypeDef *htim)
{
    return __HAL_TIM_GET_COUNTER(htim);
}

void HAL_TIM_SetCounter(TIM_HandleTypeDef *htim, uint32_t Counter)
{
    __HAL_TIM_SET_COUNTER(htim, Counter);
}