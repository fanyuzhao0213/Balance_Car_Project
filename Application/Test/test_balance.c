/**
  ******************************************************************************
  * @file    test_balance.c
  * @brief   平衡控制测试模块
  *
  * 测试功能：
  * - 传感器数据验证
  * - 互补滤波效果观察
  * - PID参数影响测试
  * - 平衡状态监控
  *
  * 测试方法：
  * - 实时显示角度、角速度
  * - 显示各环PID输出
  * - 显示电机PWM
  * - 记录关键事件（启动、停止、超限）
  *
  * 注意事项：
  * - 测试时请扶住车辆防止摔倒
  * - 角度超限时系统会自动停止
  * - 建议先单独测试传感器再测试平衡
  *
  ******************************************************************************
  */

#include "test_balance.h"
#include "balance_control.h"
#include "bsp_motor.h"
#include "log.h"
#include "stm32f1xx_hal.h"

#define BALANCE_TEST_INTERVAL 200

extern float LeftSpeed;
extern float RightSpeed;
extern int16_t LeftPWM;
extern int16_t RightPWM;
extern int16_t AX, AY, AZ, GX, GY, GZ;
extern PID_t AnglePID;
extern PID_t SpeedPID;
extern PID_t TurnPID;
extern ComplementaryFilter_t BalanceFilter;

static uint32_t BalanceCount = 0;
static uint8_t LastRunFlag = 0;

void Test_Balance_Init(void)
{
    LOGI("[BALANCE] Balance control test module initialized");
}

void Test_Balance_Start(void)
{
    BalanceCount = 0;
    LastRunFlag = 0;

    LOGI("[BALANCE] Balance control test started");
    LOGI("[BALANCE] IMPORTANT: Hold the car before starting!");
    LOGI("[BALANCE] Use KEY1 to toggle balance control");
    LOGI("[BALANCE] PID params can be adjusted via Bluetooth");
}

void Test_Balance_Process(void)
{
    BalanceCount++;

    if (BalanceCount >= BALANCE_TEST_INTERVAL)
    {
        BalanceCount = 0;

        uint8_t RunFlag = BalanceControl_GetRunFlag();

        if (RunFlag != LastRunFlag)
        {
            if (RunFlag)
            {
                LOGI("[BALANCE] === BALANCE CONTROL ENABLED ===");
            }
            else
            {
                LOGI("[BALANCE] === BALANCE CONTROL DISABLED ===");
            }
            LastRunFlag = RunFlag;
        }

        float Angle = BalanceFilter.Angle;
        LOG("[BALANCE] Angle: %7.2f | Run: %d", Angle, RunFlag);

        if (RunFlag)
        {
            LOG("[BALANCE] Accel(X/Y/Z): %6d %6d %6d", AX, AY, AZ);
            LOG("[BALANCE] Gyro (X/Y/Z): %6d %6d %6d", GX, GY, GZ);
            LOG("[BALANCE] Speed(L/R): %7.2f %7.2f", LeftSpeed, RightSpeed);
            LOG("[BALANCE] PWM(L/R): %6d %6d", LeftPWM, RightPWM);

            LOG("[BALANCE] PID Angle: Kp=%.2f, Ki=%.2f, Kd=%.2f, Out=%.2f",
                AnglePID.Kp, AnglePID.Ki, AnglePID.Kd, AnglePID.Out);
            LOG("[BALANCE] PID Speed: Kp=%.2f, Ki=%.2f, Kd=%.2f, Out=%.2f",
                SpeedPID.Kp, SpeedPID.Ki, SpeedPID.Kd, SpeedPID.Out);
            LOG("[BALANCE] PID Turn:  Kp=%.2f, Ki=%.2f, Kd=%.2f, Out=%.2f",
                TurnPID.Kp, TurnPID.Ki, TurnPID.Kd, TurnPID.Out);
        }

        if (Angle > 45 || Angle < -45)
        {
            LOGE("[BALANCE] DANGER: Angle exceeded 45 degrees!");
            LOGE("[BALANCE] Automatic shutdown triggered");
        }
    }
}
