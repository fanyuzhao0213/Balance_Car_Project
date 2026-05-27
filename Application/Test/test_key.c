/**
  ******************************************************************************
  * @file    test_key.c
  * @brief   按键测试模块
  * 
  * 测试功能：
  * - 检测4个按键的按下状态
  * - 按键消抖验证
  * - 记录按键按下次数
  * 
  * 硬件连接：
  * - KEY1: PB1
  * - KEY2: PB0
  * - KEY3: PA5
  * - KEY4: PA4
  * 
  * 测试方法：
  * - 实时检测按键状态
  * - 打印按键按下/释放日志
  * - 显示按键按下次数
  * 
  ******************************************************************************
  */

#include "test_key.h"
#include "bsp_key.h"
#include "log.h"
#include "stm32f1xx_hal.h"

static uint8_t LastKeyState = 0;
static uint8_t KeyPressCount[4] = {0, 0, 0, 0};

void Test_Key_Init(void)
{
    LOGI("[KEY] Key test module initialized");
}

void Test_Key_Start(void)
{
    LastKeyState = 0;
    KeyPressCount[0] = KeyPressCount[1] = KeyPressCount[2] = KeyPressCount[3] = 0;
    LOGI("[KEY] Key test started - Press any key to test");
    LOGI("[KEY] KEY1=PB1, KEY2=PB0, KEY3=PA5, KEY4=PA4");
}

void Test_Key_Process(void)
{
    uint8_t KeyState = Key_GetState();
    
    if (KeyState != LastKeyState)
    {
        if (KeyState & 0x01)
        {
            KeyPressCount[0]++;
            LOGI("[KEY] KEY1 pressed! Count: %d", KeyPressCount[0]);
        }
        if (KeyState & 0x02)
        {
            KeyPressCount[1]++;
            LOGI("[KEY] KEY2 pressed! Count: %d", KeyPressCount[1]);
        }
        if (KeyState & 0x04)
        {
            KeyPressCount[2]++;
            LOGI("[KEY] KEY3 pressed! Count: %d", KeyPressCount[2]);
        }
        if (KeyState & 0x08)
        {
            KeyPressCount[3]++;
            LOGI("[KEY] KEY4 pressed! Count: %d", KeyPressCount[3]);
        }
        
        LOG("[KEY] State: 0x%02X | Counts: %d %d %d %d",
            KeyState, KeyPressCount[0], KeyPressCount[1], 
            KeyPressCount[2], KeyPressCount[3]);
        
        LastKeyState = KeyState;
    }
}
