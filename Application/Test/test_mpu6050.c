/**
  ******************************************************************************
  * @file    test_mpu6050.c
  * @brief   MPU6050传感器测试模块
  * 
  * 测试功能：
  * - I2C通信验证
  * - 加速度计数据读取
  * - 陀螺仪数据读取
  * - 传感器数据有效性检查
  * 
  * 硬件连接：
  * - I2C2: SCL-PB10, SDA-PB11
  * - 传感器地址：0xD0（AD0引脚接地）
  * 
  * 传感器配置：
  * - 采样率：1kHz
  * - 陀螺仪量程：±2000°/s
  * - 加速度计量程：±16g
  * 
  * 数据说明：
  * - 加速度计：静止时Z轴约16384（1g），X/Y轴约0
  * - 陀螺仪：静止时各轴约0（允许±20漂移）
  * - 角度：Pitch = atan2(AX, AZ) * 180/π
  * 
  * 测试方法：
  * - 实时显示6轴原始数据
  * - 计算并显示倾角
  * - 标记异常数据
  * 
  ******************************************************************************
  */

#include "test_mpu6050.h"
#include "bsp_mpu6050.h"
#include "log.h"
#include "stm32f1xx_hal.h"
#include "math.h"

#define MPU6050_TEST_INTERVAL 100

static int16_t AX, AY, AZ, GX, GY, GZ;
static float Angle;
static uint32_t MPUCount = 0;

void Test_MPU6050_Init(void)
{
    LOGI("[MPU6050] MPU6050 test module initialized");
}

void Test_MPU6050_Start(void)
{
    MPUCount = 0;
    
    MPU6050_Init();
    HAL_Delay(100);
    
    uint8_t who_am_i = MPU6050_ReadReg(0x75);
    LOGI("[MPU6050] MPU6050 test started");
    LOGI("[MPU6050] WHO_AM_I: 0x%02X (expected: 0x68)", who_am_i);
    
    if (who_am_i != 0x68)
    {
        LOGE("[MPU6050] ERROR: MPU6050 not found!");
        return;
    }
    
    LOGI("[MPU6050] Sensor configuration:");
    LOGI("[MPU6050]   Gyro range: ±2000°/s");
    LOGI("[MPU6050]   Accel range: ±16g");
    LOGI("[MPU6050]   Sample rate: 1kHz");
}

void Test_MPU6050_Process(void)
{
    MPUCount++;
    
    if (MPUCount >= MPU6050_TEST_INTERVAL)
    {
        MPUCount = 0;
        
        MPU6050_ReadData(&AX, &AY, &AZ, &GX, &GY, &GZ);
        
        Angle = atan2((float)AX, (float)AZ) * 180.0f / 3.14159f;
        
        LOG("[MPU6050] Accel(X/Y/Z): %6d %6d %6d", AX, AY, AZ);
        LOG("[MPU6050] Gyro (X/Y/Z): %6d %6d %6d", GX, GY, GZ);
        LOGI("[MPU6050] Angle: %.2f°", Angle);
        
        if (AZ < 8000 || AZ > 24000)
        {
            LOGW("[MPU6050] WARNING: Z-axis acceleration abnormal!");
        }
        
        if (GX < -2000 || GX > 2000)
        {
            LOGW("[MPU6050] WARNING: X-axis gyro abnormal!");
        }
    }
}
