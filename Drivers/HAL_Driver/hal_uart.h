#ifndef __HAL_UART_H
#define __HAL_UART_H

#include "stm32f1xx_hal.h"
#include <stdarg.h>

extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;

void HAL_UART_SendByte(UART_HandleTypeDef *huart, uint8_t Byte);
void HAL_UART_SendString(UART_HandleTypeDef *huart, char *String);
void HAL_UART_Printf(UART_HandleTypeDef *huart, char *format, ...);

#endif