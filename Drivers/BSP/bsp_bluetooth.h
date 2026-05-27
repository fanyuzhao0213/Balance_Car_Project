#ifndef __BSP_BLUETOOTH_H
#define __BSP_BLUETOOTH_H

#include "stm32f1xx_hal.h"

extern char BlueSerial_RxPacket[100];
extern uint8_t BlueSerial_RxFlag;

void BlueSerial_Init(void);
void BlueSerial_SendByte(uint8_t Byte);
void BlueSerial_SendString(char *String);
void BlueSerial_Printf(char *format, ...);

#endif

