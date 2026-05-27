/**
  ******************************************************************************
  * @file    filter.c
  * @brief   互补滤波器实现模块
  * 
  * 互补滤波器用于融合加速度计和陀螺仪数据，获得更稳定的角度估计。
  * 
  * 加速度计可以测量重力方向，从而计算出倾斜角度，但容易受到振动干扰；
  * 陀螺仪可以测量角速度，积分后得到角度，但存在漂移问题。
  * 
  * 互补滤波器通过加权融合两者的优点：
  * - 低频分量：信任加速度计（稳定）
  * - 高频分量：信任陀螺仪（响应快）
  * 
  * 融合公式：
  * Angle = α * AngleAcc + (1-α) * (Angle + GyroRate * dt)
  * 
  * 其中：
  * - α: 加速度计权重（通常取0.01~0.1）
  * - AngleAcc: 加速度计计算的角度
  * - GyroRate: 陀螺仪角速度
  * - dt: 时间间隔
  * 
  ******************************************************************************
  */

#include "filter.h"
#include <math.h>

/**
 * @brief 互补滤波器初始化函数
 * 
 * @param filter 滤波器结构体指针
 * @param alpha 加速度计权重系数（0~1）
 */
void ComplementaryFilter_Init(ComplementaryFilter_t *filter, float alpha)
{
    filter->AngleAcc = 0;   // 加速度计角度清零
    filter->AngleGyro = 0;  // 陀螺仪角度清零
    filter->Angle = 0;      // 融合后的角度清零
    filter->Alpha = alpha;  // 设置权重系数
}

/**
 * @brief 互补滤波器更新函数
 * 
 * 执行一次滤波计算，融合加速度计角度和陀螺仪角速度
 * 
 * @param filter 滤波器结构体指针
 * @param acc_angle 加速度计计算的角度（度）
 * @param gyro_data 陀螺仪角速度（度/秒）
 * @param dt 时间间隔（秒）
 * @return 融合后的角度值（度）
 */
float ComplementaryFilter_Update(ComplementaryFilter_t *filter, float acc_angle, float gyro_data, float dt)
{
    // 保存加速度计角度
    filter->AngleAcc = acc_angle;
    
    // 根据陀螺仪角速度预测角度：上次角度 + 角速度 * 时间间隔
    filter->AngleGyro = filter->Angle + gyro_data * dt;
    
    // 互补滤波融合：
    // α * 加速度计角度（低频稳定） + (1-α) * 陀螺仪角度（高频响应）
    filter->Angle = filter->Alpha * filter->AngleAcc + (1 - filter->Alpha) * filter->AngleGyro;
    
    // 返回融合后的角度
    return filter->Angle;
}
