/**
  ******************************************************************************
  * @file    bsp_encoder.c
  * @brief   编码器驱动模块
  * 
  * 本模块实现对两个电机编码器的读取，用于速度反馈控制。
  * 
  * 编码器工作原理：
  * - 电机转动时，编码器输出脉冲信号
  * - 使用定时器的编码器模式自动计数脉冲数
  * - 通过单位时间内的脉冲数计算电机转速
  * 
  * 硬件连接：
  * - 编码器1：CH1-PA6(TIM3_CH1), CH2-PA7(TIM3_CH2)
  * - 编码器2：CH1-PB6(TIM4_CH1), CH2-PB7(TIM4_CH2)
  * 
  * 编码器模式配置：
  * - TIM3/TIM4配置为编码器模式TI12
  * - 计数范围：0~65535（16位自动重装）
  * 
  ******************************************************************************
  */

#include "bsp_encoder.h"

extern TIM_HandleTypeDef htim3;  // 编码器1使用TIM3
extern TIM_HandleTypeDef htim4;  // 编码器2使用TIM4

/**
 * @brief 编码器初始化函数
 * 
 * 启动定时器的编码器模式，开始计数
 */
void Encoder_Init(void)
{
    // 启动TIM3编码器模式，捕获CH1和CH2通道
    HAL_TIM_Encoder_Start(&htim3, TIM_CHANNEL_ALL);
    
    // 启动TIM4编码器模式，捕获CH1和CH2通道
    HAL_TIM_Encoder_Start(&htim4, TIM_CHANNEL_ALL);
}

/**
 * @brief 获取编码器计数值
 * 
 * 读取当前编码器计数值并清零计数器，用于计算单位时间内的脉冲数
 * 
 * @param MotorNum 电机编号（1或2）
 * @return 当前编码器计数值
 */
int16_t Encoder_Get(uint8_t MotorNum)
{
    int16_t temp;
    
    if (MotorNum == 1)  // 读取电机1编码器
    {
        // 读取TIM3计数器当前值
        temp = __HAL_TIM_GET_COUNTER(&htim3);
        
        // 清零计数器，准备下一次计数
        __HAL_TIM_SET_COUNTER(&htim3, 0);
        
        return temp;
    }
    else if (MotorNum == 2)  // 读取电机2编码器
    {
        // 读取TIM4计数器当前值
        temp = __HAL_TIM_GET_COUNTER(&htim4);
        
        // 清零计数器，准备下一次计数
        __HAL_TIM_SET_COUNTER(&htim4, 0);
        
        return temp;
    }
    
    return 0;
}
