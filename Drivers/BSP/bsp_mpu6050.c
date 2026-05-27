/**
  ******************************************************************************
  * @file    bsp_mpu6050.c
  * @brief   MPU6050六轴传感器驱动模块
  *
  * MPU6050是一款集成了3轴加速度计和3轴陀螺仪的六轴运动传感器。
  * 本模块实现与MPU6050的I2C通信，读取加速度和角速度数据。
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
  * 寄存器说明：
  * - 0x6B: PWR_MGMT_1 - 电源管理
  * - 0x19: SMPLRT_DIV - 采样率分频
  * - 0x1A: CONFIG - 低通滤波配置
  * - 0x1B: GYRO_CONFIG - 陀螺仪配置
  * - 0x1C: ACCEL_CONFIG - 加速度计配置
  * - 0x3B~0x48: 数据寄存器
  *
  ******************************************************************************
  */

#include "bsp_mpu6050.h"

extern I2C_HandleTypeDef hi2c2;  // 使用I2C2与MPU6050通信

// MPU6050寄存器地址定义
#define MPU6050_PWR_MGMT_1    0x6B    // 电源管理寄存器1
#define MPU6050_PWR_MGMT_2    0x6C    // 电源管理寄存器2
#define MPU6050_SMPLRT_DIV    0x19    // 采样率分频寄存器
#define MPU6050_CONFIG        0x1A    // 配置寄存器
#define MPU6050_GYRO_CONFIG   0x1B    // 陀螺仪配置寄存器
#define MPU6050_ACCEL_CONFIG  0x1C    // 加速度计配置寄存器
#define MPU6050_ACCEL_XOUT_H  0x3B    // 加速度计X轴高位数据寄存器
#define MPU6050_WHO_AM_I      0x75    // 设备识别寄存器

/**
 * @brief 向MPU6050写入单个寄存器
 *
 * @param RegAddr 寄存器地址
 * @param Data 要写入的数据
 */
void MPU6050_WriteReg(uint8_t RegAddr, uint8_t Data)
{
    uint8_t buffer[2] = {RegAddr, Data};

    // 通过I2C发送寄存器地址和数据
    HAL_I2C_Master_Transmit(&hi2c2, MPU6050_ADDR, buffer, 2, HAL_MAX_DELAY);
}

/**
 * @brief 从MPU6050读取单个寄存器
 *
 * @param RegAddr 寄存器地址
 * @return 读取的数据
 */
uint8_t MPU6050_ReadReg(uint8_t RegAddr)
{
    uint8_t Data;

    // 先发送寄存器地址
    HAL_I2C_Master_Transmit(&hi2c2, MPU6050_ADDR, &RegAddr, 1, HAL_MAX_DELAY);

    // 然后读取数据
    HAL_I2C_Master_Receive(&hi2c2, MPU6050_ADDR, &Data, 1, HAL_MAX_DELAY);

    return Data;
}

/**
 * @brief MPU6050初始化函数
 *
 * 配置MPU6050的工作模式和参数
 */
void MPU6050_Init(void)
{
    // 等待传感器上电稳定
    HAL_Delay(100);

    // 配置电源管理寄存器1：选择X轴陀螺仪作为时钟源
    MPU6050_WriteReg(MPU6050_PWR_MGMT_1, 0x01);

    // 配置电源管理寄存器2：禁用所有传感器待机模式
    MPU6050_WriteReg(MPU6050_PWR_MGMT_2, 0x00);

    // 配置采样率分频：采样率 = 8kHz / (1 + SMPLRT_DIV) = 1kHz
    MPU6050_WriteReg(MPU6050_SMPLRT_DIV, 0x07);

    // 配置低通滤波器：256Hz带宽（最大）
    MPU6050_WriteReg(MPU6050_CONFIG, 0x00);

    // 配置陀螺仪量程：±2000°/s (0x18)
    MPU6050_WriteReg(MPU6050_GYRO_CONFIG, 0x18);

    // 配置加速度计量程：±16g (0x18)
    MPU6050_WriteReg(MPU6050_ACCEL_CONFIG, 0x18);
}

/**
 * @brief 读取MPU6050传感器数据
 *
 * 读取加速度计和陀螺仪的6轴数据
 *
 * @param AccX 加速度计X轴数据指针
 * @param AccY 加速度计Y轴数据指针
 * @param AccZ 加速度计Z轴数据指针
 * @param GyroX 陀螺仪X轴数据指针
 * @param GyroY 陀螺仪Y轴数据指针
 * @param GyroZ 陀螺仪Z轴数据指针
 */
void MPU6050_ReadData(int16_t *AccX, int16_t *AccY, int16_t *AccZ,
                      int16_t *GyroX, int16_t *GyroY, int16_t *GyroZ)
{
    uint8_t buffer[14];  // 存储14字节传感器数据

    // 发送起始寄存器地址（加速度计X轴高位）
    HAL_I2C_Master_Transmit(&hi2c2, MPU6050_ADDR, (uint8_t[]){MPU6050_ACCEL_XOUT_H}, 1, HAL_MAX_DELAY);

    // 连续读取14字节数据
    // 数据顺序：ACCEL_XOUT_H, ACCEL_XOUT_L, ACCEL_YOUT_H, ACCEL_YOUT_L, ACCEL_ZOUT_H, ACCEL_ZOUT_L,
    //           TEMP_OUT_H, TEMP_OUT_L, GYRO_XOUT_H, GYRO_XOUT_L, GYRO_YOUT_H, GYRO_YOUT_L, GYRO_ZOUT_H, GYRO_ZOUT_L
    HAL_I2C_Master_Receive(&hi2c2, MPU6050_ADDR, buffer, 14, HAL_MAX_DELAY);

    // 将高字节和低字节组合成16位数据
    *AccX = (int16_t)((buffer[0] << 8) | buffer[1]);   // 加速度计X轴
    *AccY = (int16_t)((buffer[2] << 8) | buffer[3]);   // 加速度计Y轴
    *AccZ = (int16_t)((buffer[4] << 8) | buffer[5]);   // 加速度计Z轴
    *GyroX = (int16_t)((buffer[8] << 8) | buffer[9]);  // 陀螺仪X轴
    *GyroY = (int16_t)((buffer[10] << 8) | buffer[11]); // 陀螺仪Y轴
    *GyroZ = (int16_t)((buffer[12] << 8) | buffer[13]); // 陀螺仪Z轴
}
