#ifndef __HAL_GPIO_H
#define __HAL_GPIO_H

#include "stm32f1xx_hal.h"

void HAL_GPIO_SetPin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
void HAL_GPIO_ResetPin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
uint8_t HAL_GPIO_ReadPin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);

#endif