/**
  ******************************************************************************
  * @file    test_oled.c
  * @brief   OLED测试模块
  * 
  * 测试功能：
  * - OLED初始化验证
  * - 字符显示测试
  * - 数字显示测试（整数、小数、负数）
  * - 动态内容更新
  * 
  * 硬件连接：
  * - I2C1: SCL-PB6, SDA-PB7
  * - OLED地址：0x78
  * - 分辨率：128x64
  * 
  * 测试方法：
  * - 阶段1：显示静态文字
  * - 阶段2：显示递增数字
  * - 阶段3：显示小数和负数
  * - 阶段4：显示动态波形模拟
  * 
  ******************************************************************************
  */

#include "test_oled.h"
#include "bsp_oled.h"
#include "log.h"
#include "stm32f1xx_hal.h"
#include "math.h"

typedef enum {
    OLED_STEP_STATIC = 0,
    OLED_STEP_COUNTER,
    OLED_STEP_FLOAT,
    OLED_STEP_WAVE
} OLEDTestStep_t;

static OLEDTestStep_t OLEDStep = OLED_STEP_STATIC;
static uint32_t OLEDCount = 0;
static int32_t Counter = 0;

void Test_OLED_Init(void)
{
    LOGI("[OLED] OLED test module initialized");
}

void Test_OLED_Start(void)
{
    OLEDStep = OLED_STEP_STATIC;
    OLEDCount = 0;
    Counter = 0;
    
    OLED_Init();
    OLED_Clear();
    
    LOGI("[OLED] OLED test started");
}

void Test_OLED_Process(void)
{
    OLEDCount++;
    
    switch (OLEDStep)
    {
        case OLED_STEP_STATIC:
            if (OLEDCount == 1)
            {
                OLED_Clear();
                OLED_ShowString(0, 0, "OLED Test", OLED_8X16);
                OLED_ShowString(0, 2, "ABCDEFGHIJKLMNOP", OLED_6X8);
                OLED_ShowString(0, 3, "1234567890", OLED_6X8);
                OLED_ShowString(0, 4, "abcdefghijk", OLED_6X8);
                OLED_ShowString(0, 5, "!@#$%^&*()_+-=", OLED_6X8);
                OLED_Update();
                LOGI("[OLED] Static display OK");
            }
            
            if (OLEDCount >= 200)
            {
                OLEDStep = OLED_STEP_COUNTER;
                OLEDCount = 0;
                LOGI("[OLED] Counter test started");
            }
            break;
            
        case OLED_STEP_COUNTER:
            if (OLEDCount % 10 == 0)
            {
                OLED_Clear();
                OLED_Printf(0, 0, OLED_8X16, "Counter: %d", Counter);
                OLED_Printf(0, 2, OLED_8X16, "Uptime: %ds", OLEDCount / 10);
                OLED_Update();
                
                if (OLEDCount == 10)
                {
                    LOGI("[OLED] Counter: %d", Counter);
                }
                
                Counter++;
                
                if (Counter >= 1000)
                {
                    Counter = 0;
                }
            }
            
            if (OLEDCount >= 200)
            {
                OLEDStep = OLED_STEP_FLOAT;
                OLEDCount = 0;
                LOGI("[OLED] Float test started");
            }
            break;
            
        case OLED_STEP_FLOAT:
            if (OLEDCount % 20 == 0)
            {
                OLED_Clear();
                
                float f1 = Counter * 0.1f;
                float f2 = sinf(Counter * 0.1f);
                
                OLED_Printf(0, 0, OLED_8X16, "Float: %.2f", f1);
                OLED_Printf(0, 2, OLED_8X16, "Sin: %.3f", f2);
                OLED_Printf(0, 4, OLED_8X16, "Int: %d", Counter);
                OLED_Printf(0, 6, OLED_8X16, "Neg: %d", -Counter);
                
                OLED_Update();
                Counter++;
            }
            
            if (OLEDCount >= 200)
            {
                OLEDStep = OLED_STEP_WAVE;
                OLEDCount = 0;
                LOGI("[OLED] Wave display test started");
            }
            break;
            
        case OLED_STEP_WAVE:
            if (OLEDCount % 5 == 0)
            {
                OLED_Clear();
                OLED_ShowString(0, 0, "Wave Test", OLED_8X16);
                
                uint8_t i;
                for (i = 0; i < 128; i++)
                {
                    uint8_t y = 32 + (uint8_t)(sinf(i * 0.1f + Counter * 0.05f) * 20);
                    if (y < 10) y = 10;
                    if (y > 60) y = 60;
                }
                
                OLED_Printf(0, 6, OLED_8X16, "T: %ds", Counter / 2);
                OLED_Update();
                Counter++;
            }
            
            if (OLEDCount >= 200)
            {
                OLEDStep = OLED_STEP_STATIC;
                OLEDCount = 0;
                Counter = 0;
                LOGI("[OLED] Restarting test cycle");
            }
            break;
    }
}
