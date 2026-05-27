#ifndef __BSP_MOTOR_H
#define __BSP_MOTOR_H

#include "stm32f1xx_hal.h"

#define MOTOR1_IN1_PIN    GPIO_PIN_12
#define MOTOR1_IN2_PIN    GPIO_PIN_13
#define MOTOR1_PORT       GPIOB

#define MOTOR2_IN1_PIN    GPIO_PIN_14
#define MOTOR2_IN2_PIN    GPIO_PIN_15
#define MOTOR2_PORT       GPIOB

void Motor_Init(void);
void Motor_SetPWM(uint8_t MotorNum, int16_t PWM);

#endif





