/**
  ******************************************************************************
  * @file    bsp_motor.c
  * @brief   电机驱动模块
  *
  * 本模块实现对两个直流电机的方向和速度控制：
  * - 使用GPIO控制电机方向（IN1/IN2引脚）
  * - 使用TIM2产生PWM信号控制电机转速
  *
  * 硬件连接：
  * - 电机1：IN1-PB12, IN2-PB13, PWM-PA0(TIM2_CH1)
  * - 电机2：IN1-PB14, IN2-PB15, PWM-PA1(TIM2_CH2)
  *
  * PWM配置：
  * - 定时器：TIM2
  * - 频率：约1098Hz (72MHz / (0+1) / (65535+1))
  * - 分辨率：16位 (0~65535)
  *
  ******************************************************************************
  */

#include "bsp_motor.h"
#include "hal_tim.h"

extern TIM_HandleTypeDef htim2;

/**
 * @brief 电机初始化函数
 *
 * 初始化电机控制引脚和PWM输出
 */
void Motor_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // 使能GPIOB时钟
    __HAL_RCC_GPIOB_CLK_ENABLE();

    // 配置电机方向控制引脚为推挽输出
    GPIO_InitStruct.Pin = MOTOR1_IN1_PIN | MOTOR1_IN2_PIN | MOTOR2_IN1_PIN | MOTOR2_IN2_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;  // 推挽输出模式
    GPIO_InitStruct.Pull = GPIO_NOPULL;          // 无上拉下拉
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW; // 低速输出
    HAL_GPIO_Init(MOTOR1_PORT, &GPIO_InitStruct);

    // 启动TIM2的PWM输出通道
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);  // 电机1 PWM
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);  // 电机2 PWM
}

/**
 * @brief 设置电机PWM值
 *
 * 通过设置IN1/IN2引脚状态控制电机方向，通过PWM占空比控制转速
 *
 * @param MotorNum 电机编号（1或2）
 * @param PWM PWM值（-65535~65535），正数正转，负数反转
 */
void Motor_SetPWM(uint8_t MotorNum, int16_t PWM)
{
    if (MotorNum == 1)  // 控制电机1
    {
        if (PWM >= 0)   // 正转
        {
            HAL_GPIO_WritePin(MOTOR1_PORT, MOTOR1_IN1_PIN, GPIO_PIN_SET);   // IN1=1
            HAL_GPIO_WritePin(MOTOR1_PORT, MOTOR1_IN2_PIN, GPIO_PIN_RESET); // IN2=0
            __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, PWM);              // 设置PWM占空比
        }
        else            // 反转
        {
            HAL_GPIO_WritePin(MOTOR1_PORT, MOTOR1_IN1_PIN, GPIO_PIN_RESET); // IN1=0
            HAL_GPIO_WritePin(MOTOR1_PORT, MOTOR1_IN2_PIN, GPIO_PIN_SET);   // IN2=1
            __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, -PWM);             // 取绝对值设置PWM
        }
    }
    else if (MotorNum == 2)  // 控制电机2
    {
        if (PWM >= 0)   // 正转
        {
            HAL_GPIO_WritePin(MOTOR2_PORT, MOTOR2_IN1_PIN, GPIO_PIN_RESET); // IN1=0
            HAL_GPIO_WritePin(MOTOR2_PORT, MOTOR2_IN2_PIN, GPIO_PIN_SET);   // IN2=1
            __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, PWM);              // 设置PWM占空比
        }
        else            // 反转
        {
            HAL_GPIO_WritePin(MOTOR2_PORT, MOTOR2_IN1_PIN, GPIO_PIN_SET);   // IN1=1
            HAL_GPIO_WritePin(MOTOR2_PORT, MOTOR2_IN2_PIN, GPIO_PIN_RESET); // IN2=0
            __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, -PWM);             // 取绝对值设置PWM
        }
    }
}
