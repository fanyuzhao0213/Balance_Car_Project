/**
  ******************************************************************************
  * @file    test_led.c
  * @brief   LED测试模块
  * 
  * 测试功能：
  * - LED闪烁测试（验证GPIO输出功能）
  * - 流水灯效果
  * 
  * 测试方法：
  * - 自动运行流水灯效果
  * - RTT日志输出当前状态
  * 
  ******************************************************************************
  */

#include "test_led.h"
#include "bsp_led.h"
#include "log.h"
#include "stm32f1xx_hal.h"

static uint8_t LedStep = 0;
static uint32_t LedCount = 0;

#define LED_TEST_INTERVAL 200

void Test_LED_Init(void)
{
    LOGI("[LED] LED test module initialized");
}

void Test_LED_Start(void)
{
    LedStep = 0;
    LedCount = 0;
    LOGI("[LED] LED test started - Running LED pattern");
}

void Test_LED_Process(void)
{
    LedCount++;
    
    if (LedCount >= LED_TEST_INTERVAL)
    {
        LedCount = 0;
        LedStep++;
        
        if (LedStep > 3) LedStep = 0;
        
        LOG("[LED] LED Step %d", LedStep);
        
        switch (LedStep)
        {
            case 0:
                LED_ON();
                LOGI("[LED] LED ON");
                break;
            case 1:
                LED_OFF();
                LOGI("[LED] LED OFF");
                break;
            case 2:
                LED_Toggle();
                LOGI("[LED] LED Toggle -> ON");
                break;
            case 3:
                LED_Toggle();
                LOGI("[LED] LED Toggle -> OFF");
                break;
        }
    }
}
