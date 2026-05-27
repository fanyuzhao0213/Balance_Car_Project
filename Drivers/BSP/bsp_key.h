#ifndef __BSP_KEY_H
#define __BSP_KEY_H

#include "stm32f1xx_hal.h"

#define KEY1_PIN    GPIO_PIN_1
#define KEY1_PORT   GPIOB
#define KEY2_PIN    GPIO_PIN_0
#define KEY2_PORT   GPIOB
#define KEY3_PIN    GPIO_PIN_5
#define KEY3_PORT   GPIOA
#define KEY4_PIN    GPIO_PIN_4
#define KEY4_PORT   GPIOA

void Key_Init(void);
uint8_t Key_GetState(void);
uint8_t Key_GetNum(void);
void Key_Tick(void);


#endif



