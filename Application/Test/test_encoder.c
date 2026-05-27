/**
  ******************************************************************************
  * @file    test_encoder.c
  * @brief   编码器测试模块
  * 
  * 测试功能：
  * - 编码器计数功能验证
  * - 电机速度计算
  * - 方向检测
  * 
  * 硬件连接：
  * - 编码器1：CH1-PA6(TIM3_CH1), CH2-PA7(TIM3_CH2)
  * - 编码器2：CH1-PB6(TIM4_CH1), CH2-PB7(TIM4_CH2)
  * 
  * 编码器参数：
  * - 每转脉冲数：44（ gearbox ratio 1:44）
  * - 计数模式：TI12（双通道上升下降沿都计数）
  * - 分辨率： quadrature mode（4倍频）
  * 
  * 测试方法：
  * - 手动转动电机轴
  * - 观察RTT日志输出的计数值
  * - 正向转动计数值增加，反向减少
  * 
  ******************************************************************************
  */

#include "test_encoder.h"
#include "bsp_encoder.h"
#include "log.h"
#include "stm32f1xx_hal.h"

#define ENCODER_TEST_INTERVAL 100

static int16_t Encoder1Value = 0;
static int16_t Encoder2Value = 0;
static uint32_t EncoderCount = 0;

void Test_Encoder_Init(void)
{
    LOGI("[ENCODER] Encoder test module initialized");
}

void Test_Encoder_Start(void)
{
    Encoder1Value = 0;
    Encoder2Value = 0;
    EncoderCount = 0;
    
    LOGI("[ENCODER] Encoder test started");
    LOGI("[ENCODER] Rotate motor shafts manually to test");
    LOGI("[ENCODER] Positive rotation increases count");
    LOGI("[ENCODER] Negative rotation decreases count");
}

void Test_Encoder_Process(void)
{
    EncoderCount++;
    
    if (EncoderCount >= ENCODER_TEST_INTERVAL)
    {
        EncoderCount = 0;
        
        Encoder1Value = Encoder_Get(1);
        Encoder2Value = Encoder_Get(2);
        
        LOG("[ENCODER] Encoder1: %6d | Encoder2: %6d", 
            Encoder1Value, Encoder2Value);
    }
}
