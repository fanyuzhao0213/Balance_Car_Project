#include "hal_uart.h"
#include <stdio.h>

void HAL_UART_SendByte(UART_HandleTypeDef *huart, uint8_t Byte)
{
    HAL_UART_Transmit(huart, &Byte, 1, HAL_MAX_DELAY);
}

void HAL_UART_SendString(UART_HandleTypeDef *huart, char *String)
{
    while (*String)
    {
        HAL_UART_SendByte(huart, *String++);
    }
}

void HAL_UART_Printf(UART_HandleTypeDef *huart, char *format, ...)
{
    char buffer[100];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    HAL_UART_SendString(huart, buffer);
}