/**
  ******************************************************************************
  * @file    test.c
  * @brief   测试模块管理实现
  * 
  * 统一管理各模块测试，提供：
  * - 测试模式切换
  * - 蓝牙指令解析
  * - 测试任务调度
  * 
  ******************************************************************************
  */

#include "test.h"
#include "test_led.h"
#include "test_key.h"
#include "test_motor.h"
#include "test_encoder.h"
#include "test_mpu6050.h"
#include "test_bluetooth.h"
#include "test_oled.h"
#include "test_balance.h"
#include "log.h"
#include "string.h"

static TestMode_t CurrentMode = TEST_NONE;

const char* TestModeStr[] = {
    "NONE",
    "LED",
    "KEY",
    "MOTOR",
    "ENCODER",
    "MPU6050",
    "BLUETOOTH",
    "OLED",
    "BALANCE",
    "ALL"
};

void Test_Init(void)
{
    LOGI("[TEST] Test system initializing...");
    
    Test_LED_Init();
    Test_Key_Init();
    Test_Motor_Init();
    Test_Encoder_Init();
    Test_MPU6050_Init();
    Test_Bluetooth_Init();
    Test_OLED_Init();
    Test_Balance_Init();
    
    LOGI("[TEST] Test system initialized successfully");
    LOGI("[TEST] Available commands:");
    LOGI("[TEST]   [test,led]      - LED test");
    LOGI("[TEST]   [test,key]      - Key test");
    LOGI("[TEST]   [test,motor]    - Motor test");
    LOGI("[TEST]   [test,encoder]  - Encoder test");
    LOGI("[TEST]   [test,mpu6050]  - MPU6050 test");
    LOGI("[TEST]   [test,bt]       - Bluetooth test");
    LOGI("[TEST]   [test,oled]     - OLED test");
    LOGI("[TEST]   [test,balance]  - Balance test");
    LOGI("[TEST]   [test,all]      - All module test");
    LOGI("[TEST]   [test,stop]     - Stop test");
}

void Test_SetMode(TestMode_t mode)
{
    if (CurrentMode == mode) return;
    
    LOGI("[TEST] Switching test mode: %s -> %s", 
         TestModeStr[CurrentMode], TestModeStr[mode]);
    
    CurrentMode = mode;
    
    switch (mode)
    {
        case TEST_NONE:
            LOGI("[TEST] Test mode: STOPPED");
            break;
        case TEST_LED:
            Test_LED_Start();
            break;
        case TEST_KEY:
            Test_Key_Start();
            break;
        case TEST_MOTOR:
            Test_Motor_Start();
            break;
        case TEST_ENCODER:
            Test_Encoder_Start();
            break;
        case TEST_MPU6050:
            Test_MPU6050_Start();
            break;
        case TEST_BLUETOOTH:
            Test_Bluetooth_Start();
            break;
        case TEST_OLED:
            Test_OLED_Start();
            break;
        case TEST_BALANCE:
            Test_Balance_Start();
            break;
        case TEST_ALL:
            Test_LED_Start();
            Test_Key_Start();
            Test_Motor_Start();
            Test_Encoder_Start();
            Test_MPU6050_Start();
            Test_Bluetooth_Start();
            Test_OLED_Start();
            Test_Balance_Start();
            break;
    }
}

TestMode_t Test_GetMode(void)
{
    return CurrentMode;
}

void Test_Process(void)
{
    switch (CurrentMode)
    {
        case TEST_LED:
            Test_LED_Process();
            break;
        case TEST_KEY:
            Test_Key_Process();
            break;
        case TEST_MOTOR:
            Test_Motor_Process();
            break;
        case TEST_ENCODER:
            Test_Encoder_Process();
            break;
        case TEST_MPU6050:
            Test_MPU6050_Process();
            break;
        case TEST_BLUETOOTH:
            Test_Bluetooth_Process();
            break;
        case TEST_OLED:
            Test_OLED_Process();
            break;
        case TEST_BALANCE:
            Test_Balance_Process();
            break;
        case TEST_ALL:
            Test_LED_Process();
            Test_Key_Process();
            Test_Motor_Process();
            Test_Encoder_Process();
            Test_MPU6050_Process();
            Test_Bluetooth_Process();
            Test_OLED_Process();
            Test_Balance_Process();
            break;
        default:
            break;
    }
}

void Test_HandleBluetooth(char *packet)
{
    if (packet == NULL || strlen(packet) == 0) return;
    
    LOGI("[TEST] Received command: [%s]", packet);
    
    if (strstr(packet, "test,led") != NULL)
    {
        Test_SetMode(TEST_LED);
    }
    else if (strstr(packet, "test,key") != NULL)
    {
        Test_SetMode(TEST_KEY);
    }
    else if (strstr(packet, "test,motor") != NULL)
    {
        Test_SetMode(TEST_MOTOR);
    }
    else if (strstr(packet, "test,encoder") != NULL)
    {
        Test_SetMode(TEST_ENCODER);
    }
    else if (strstr(packet, "test,mpu6050") != NULL)
    {
        Test_SetMode(TEST_MPU6050);
    }
    else if (strstr(packet, "test,bt") != NULL)
    {
        Test_SetMode(TEST_BLUETOOTH);
    }
    else if (strstr(packet, "test,oled") != NULL)
    {
        Test_SetMode(TEST_OLED);
    }
    else if (strstr(packet, "test,balance") != NULL)
    {
        Test_SetMode(TEST_BALANCE);
    }
    else if (strstr(packet, "test,all") != NULL)
    {
        Test_SetMode(TEST_ALL);
    }
    else if (strstr(packet, "test,stop") != NULL)
    {
        Test_SetMode(TEST_NONE);
    }
    else
    {
        LOGW("[TEST] Unknown command: [%s]", packet);
    }
}
