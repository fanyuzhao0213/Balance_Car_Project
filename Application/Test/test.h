/**
  ******************************************************************************
  * @file    test.h
  * @brief   测试模块管理头文件
  * 
  * 测试模块统一管理接口，支持：
  * - 各模块独立测试
  * - 蓝牙切换测试模式
  * - 统一初始化和调度
  * 
  * 测试模式列表：
  * - TEST_NONE:       关闭测试模式
  * - TEST_LED:        LED测试
  * - TEST_KEY:        按键测试
  * - TEST_MOTOR:      电机测试
  * - TEST_ENCODER:    编码器测试
  * - TEST_MPU6050:    MPU6050传感器测试
  * - TEST_BLUETOOTH:  蓝牙通信测试
  * - TEST_OLED:       OLED显示测试
  * - TEST_BALANCE:    平衡控制测试
  * - TEST_ALL:        全部模块测试
  * 
  * 蓝牙控制指令：
  * - [test,led]       切换到LED测试
  * - [test,key]       切换到按键测试
  * - [test,motor]     切换到电机测试
  * - [test,encoder]   切换到编码器测试
  * - [test,mpu6050]   切换到MPU6050测试
  * - [test,bt]        切换到蓝牙测试
  * - [test,oled]      切换到OLED测试
  * - [test,balance]   切换到平衡控制测试
  * - [test,all]       切换到全部测试
  * - [test,stop]      停止测试
  * 
  ******************************************************************************
  */

#ifndef __TEST_H
#define __TEST_H

#include "stm32f1xx_hal.h"

typedef enum {
    TEST_NONE = 0,
    TEST_LED,
    TEST_KEY,
    TEST_MOTOR,
    TEST_ENCODER,
    TEST_MPU6050,
    TEST_BLUETOOTH,
    TEST_OLED,
    TEST_BALANCE,
    TEST_ALL
} TestMode_t;

void Test_Init(void);
void Test_SetMode(TestMode_t mode);
TestMode_t Test_GetMode(void);
void Test_Process(void);
void Test_HandleBluetooth(char *packet);

#endif
