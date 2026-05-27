/**
  ******************************************************************************
  * @file    test_bluetooth.c
  * @brief   蓝牙测试模块
  * 
  * 测试功能：
  * - 蓝牙串口发送测试
  * - 蓝牙接收数据解析
  * - 回环测试（收到什么发回什么）
  * 
  * 硬件连接：
  * - USART2: TX-PA2, RX-PA3
  * - 蓝牙模块：HC-05或HC-06
  * - 波特率：9600
  * 
  * 测试方法：
  * 1. 发送测试：自动发送测试数据
  * 2. 接收测试：发送任意数据，观察回显
  * 3. 丢包测试：发送连续编号数据包
  * 
  * 测试指令：
  * - [bt,send]      - 触发发送测试
  * - [bt,echo]      - 开启回传模式
  * - [bt,info]      - 发送设备信息
  * 
  ******************************************************************************
  */

#include "test_bluetooth.h"
#include "bsp_bluetooth.h"
#include "log.h"
#include "stm32f1xx_hal.h"
#include "string.h"

extern char BlueSerial_RxPacket[100];
extern uint8_t BlueSerial_RxFlag;

typedef enum {
    BT_TEST_IDLE = 0,
    BT_TEST_SENDING,
    BT_TEST_ECHO
} BluetoothTestState_t;

static BluetoothTestState_t BtState = BT_TEST_IDLE;
static uint32_t BtSendCount = 0;
static uint32_t BtRecvCount = 0;
static uint32_t BtCount = 0;

void Test_Bluetooth_Init(void)
{
    LOGI("[BT] Bluetooth test module initialized");
}

void Test_Bluetooth_Start(void)
{
    BtState = BT_TEST_IDLE;
    BtSendCount = 0;
    BtRecvCount = 0;
    BtCount = 0;
    
    LOGI("[BT] Bluetooth test started");
    LOGI("[BT] Test commands:");
    LOGI("[BT]   [bt,send] - Send test data");
    LOGI("[BT]   [bt,echo] - Enable echo mode");
    LOGI("[BT]   [bt,info] - Send device info");
    LOGI("[BT]   Any other data will be echoed back");
    
    BlueSerial_Printf("[BT] Bluetooth ready\r\n");
}

void Test_Bluetooth_Process(void)
{
    BtCount++;
    
    if (BlueSerial_RxFlag)
    {
        BlueSerial_RxFlag = 0;
        BtRecvCount++;
        
        LOGI("[BT] Received #%d: [%s]", BtRecvCount, BlueSerial_RxPacket);
        
        if (strstr(BlueSerial_RxPacket, "bt,send") != NULL)
        {
            BtState = BT_TEST_SENDING;
            BtSendCount = 0;
            LOGI("[BT] Send test mode activated");
        }
        else if (strstr(BlueSerial_RxPacket, "bt,echo") != NULL)
        {
            BtState = BT_TEST_ECHO;
            LOGI("[BT] Echo mode activated");
        }
        else if (strstr(BlueSerial_RxPacket, "bt,info") != NULL)
        {
            BlueSerial_Printf("[BT] Device: STM32F103 Balance Car\r\n");
            BlueSerial_Printf("[BT] Date: %s %s\r\n", __DATE__, __TIME__);
            LOGI("[BT] Device info sent");
        }
        else
        {
            if (BtState == BT_TEST_ECHO)
            {
                BlueSerial_Printf("[BT] Echo: %s\r\n", BlueSerial_RxPacket);
            }
        }
    }
    
    if (BtState == BT_TEST_SENDING && BtCount >= 100)
    {
        BtCount = 0;
        BtSendCount++;
        
        BlueSerial_Printf("[BT] Test #%d\r\n", BtSendCount);
        LOGI("[BT] Sent #%d", BtSendCount);
        
        if (BtSendCount >= 10)
        {
            BtState = BT_TEST_IDLE;
            LOGI("[BT] Send test completed");
        }
    }
    
    if (BtCount % 500 == 0 && BtState == BT_TEST_IDLE)
    {
        LOG("[BT] Status: Rx=%d, State=%d", BtRecvCount, BtState);
    }
}
