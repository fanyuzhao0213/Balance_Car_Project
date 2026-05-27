/**
  ******************************************************************************
  * @file    bsp_bluetooth.c
  * @brief   蓝牙串口驱动模块
  *
  * 本模块实现蓝牙串口通信功能，支持：
  * - 数据发送（字节、字符串、格式化输出）
  * - 中断方式接收数据
  * - 数据包解析（支持滑块指令和摇杆指令）
  *
  * 硬件连接：
  * - USART2: TX-PA2, RX-PA3
  * - 蓝牙模块：HC-05或HC-06
  * - 波特率：9600
  *
  * 通信协议：
  * - 数据包格式：[指令类型,参数1,参数2,...]
  * - 滑块指令：[slider,参数名,值]
  * - 摇杆指令：[joystick,左右值,上下值]
  *
  * 示例：
  * - 修改PID参数: [slider,AngleKp,5.0]
  * - 遥控前进: [joystick,50,0]
  * - 遥控左转: [joystick,0,-30]
  *
  ******************************************************************************
  */

#include "bsp_bluetooth.h"
#include <stdarg.h>
#include <stdio.h>

extern UART_HandleTypeDef huart2;  // 使用USART2与蓝牙通信

// 全局变量：接收缓冲区和接收标志
char BlueSerial_RxPacket[100];  // 存储接收到的数据包
uint8_t BlueSerial_RxFlag = 0;   // 接收完成标志（1表示有新数据）

/**
 * @brief 蓝牙串口初始化函数
 *
 * 配置蓝牙串口为中断接收模式
 */
void BlueSerial_Init(void)
{
    // 启动USART2中断接收，每次接收1字节
    // 数据会存储到BlueSerial_RxPacket数组中
    HAL_UART_Receive_IT(&huart2, (uint8_t *)BlueSerial_RxPacket, 1);
}

/**
 * @brief 发送单个字节
 *
 * @param Byte 要发送的字节
 */
void BlueSerial_SendByte(uint8_t Byte)
{
    // 阻塞方式发送单个字节
    HAL_UART_Transmit(&huart2, &Byte, 1, HAL_MAX_DELAY);
}

/**
 * @brief 发送字符串
 *
 * @param String 要发送的字符串指针
 */
void BlueSerial_SendString(char *String)
{
    // 逐个字节发送字符串
    while (*String)
    {
        BlueSerial_SendByte(*String++);
    }
}

/**
 * @brief 格式化输出函数
 *
 * 支持printf风格的格式化输出
 *
 * @param format 格式化字符串
 * @param ... 可变参数
 */
void BlueSerial_Printf(char *format, ...)
{
    char buffer[100];  // 临时缓冲区
    va_list args;      // 可变参数列表

    // 初始化可变参数列表
    va_start(args, format);

    // 将格式化内容写入缓冲区
    vsnprintf(buffer, sizeof(buffer), format, args);

    // 结束可变参数列表
    va_end(args);

    // 发送格式化后的字符串
    BlueSerial_SendString(buffer);
}

/**
 * @brief USART2接收中断回调函数
 *
 * 当接收到一个字节时，由HAL库自动调用此函数
 * 实现数据包的解析：
 * - 以'['开始，以']'结束
 * - 数据存储在BlueSerial_RxPacket中
 * - 接收完成后设置BlueSerial_RxFlag标志
 *
 * @param huart UART句柄
 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    // 静态变量：接收状态和缓冲区指针
    static uint8_t RxState = 0;   // 接收状态：0-等待开始，1-接收数据
    static uint8_t pRxPacket = 0; // 当前缓冲区位置

    // 判断是否是USART2的中断
    if (huart->Instance == USART2)
    {
        // 获取当前接收到的字节
        uint8_t RxData = BlueSerial_RxPacket[pRxPacket];

        // 状态机解析数据包
        if (RxState == 0)  // 等待数据包开始
        {
            // 如果收到'['且没有未处理的数据
            if (RxData == '[' && BlueSerial_RxFlag == 0)
            {
                RxState = 1;          // 进入接收数据状态
                pRxPacket = 0;        // 重置缓冲区指针
            }
        }
        else if (RxState == 1)  // 接收数据中
        {
            if (RxData == ']')  // 数据包结束
            {
                RxState = 0;                        // 回到等待状态
                BlueSerial_RxPacket[pRxPacket] = '\0'; // 添加字符串结束符
                BlueSerial_RxFlag = 1;               // 设置接收完成标志
            }
            else  // 继续接收数据
            {
                BlueSerial_RxPacket[pRxPacket] = RxData;  // 存储数据
                pRxPacket++;                              // 移动指针
            }
        }

        // 重新启动中断接收，等待下一个字节
        HAL_UART_Receive_IT(&huart2, (uint8_t *)&BlueSerial_RxPacket[pRxPacket], 1);
    }
}
