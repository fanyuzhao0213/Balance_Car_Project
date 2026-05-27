/**
  ******************************************************************************
  * @file    balance_control.c
  * @brief   平衡车核心控制模块
  *
  * 本模块实现了两轮自平衡车的三层串级PID控制算法：
  * - 角度环：维持车身平衡
  * - 速度环：控制前进/后退速度
  * - 转向环：控制左右转向
  *
  * 控制周期说明：
  * - 1ms定时器中断：读取传感器数据，更新角度环
  * - 10ms (10*1ms)：执行角度PID计算，输出电机PWM
  * - 50ms (50*1ms)：读取编码器，更新速度环和转向环
  *
  ******************************************************************************
  */

#include "balance_control.h"
#include "bsp_motor.h"
#include "bsp_encoder.h"
#include "bsp_bluetooth.h"
#include "bsp_oled.h"
#include <math.h>
#include <string.h>
#include <stdlib.h>

/**
 * @brief 角度环PID控制器参数
 *
 * 角度环是平衡控制的核心，负责维持车身直立
 * - Kp: 比例系数，影响响应速度
 * - Ki: 积分系数，消除静态误差
 * - Kd: 微分系数，抑制振荡
 * - OutMax/OutMin: 输出限幅，防止电机过载
 * - OutOffset: 死区补偿，克服电机启动阻力
 * - ErrorIntMax/ErrorIntMin: 积分限幅，防止积分饱和
 */
PID_t AnglePID = {
    .Kp = 5,              // 角度环比例系数
    .Ki = 0.1,            // 角度环积分系数
    .Kd = 5,              // 角度环微分系数
    .OutMax = 100,        // 最大输出PWM
    .OutMin = -100,       // 最小输出PWM
    .OutOffset = 3,       // 电机死区补偿
    .ErrorIntMax = 600,   // 积分上限
    .ErrorIntMin = -600,  // 积分下限
};

/**
 * @brief 速度环PID控制器参数
 *
 * 速度环控制车辆前进/后退速度，其输出作为角度环的目标值
 */
PID_t SpeedPID = {
    .Kp = 2,              // 速度环比例系数
    .Ki = 0.05,           // 速度环积分系数
    .Kd = 0,              // 速度环微分系数（通常不需要）
    .OutMax = 20,         // 最大角度修正量
    .OutMin = -20,        // 最小角度修正量
    .ErrorIntMax = 150,   // 积分上限
    .ErrorIntMin = -150,  // 积分下限
};

/**
 * @brief 转向环PID控制器参数
 *
 * 转向环控制左右轮速度差，实现转向功能
 */
PID_t TurnPID = {
    .Kp = 4,              // 转向环比例系数
    .Ki = 3,              // 转向环积分系数
    .Kd = 0,              // 转向环微分系数
    .OutMax = 50,         // 最大转向差速
    .OutMin = -50,        // 最小转向差速
    .ErrorIntMax = 20,    // 积分上限
    .ErrorIntMin = -20,   // 积分下限
};

/**
 * @brief 互补滤波器实例，用于融合加速度计和陀螺仪数据
 */
ComplementaryFilter_t BalanceFilter;

/**
 * @brief 控制状态标志
 * - RunFlag: 运行标志，1表示平衡控制启动，0表示停止
 */
static uint8_t RunFlag = 0;

/**
 * @brief 电机PWM输出变量
 * - LeftPWM: 左电机PWM值
 * - RightPWM: 右电机PWM值
 * - AvePWM: 平均PWM（角度环输出）
 * - DifPWM: 差速PWM（转向环输出）
 */
int16_t LeftPWM = 0, RightPWM = 0;
static int16_t AvePWM = 0, DifPWM = 0;

/**
 * @brief 速度计算变量
 * - LeftSpeed: 左轮速度 (m/s)
 * - RightSpeed: 右轮速度 (m/s)
 * - AveSpeed: 平均速度
 * - DifSpeed: 速度差
 */
float LeftSpeed = 0, RightSpeed = 0;
static float AveSpeed = 0, DifSpeed = 0;

/**
 * @brief 平衡控制初始化函数
 *
 * 初始化互补滤波器和三个PID控制器
 */
void BalanceControl_Init(void)
{
    // 初始化互补滤波器，α=0.01表示陀螺仪权重更高
    ComplementaryFilter_Init(&BalanceFilter, 0.01);

    // 初始化三个PID控制器
    PID_Init(&AnglePID);
    PID_Init(&SpeedPID);
    PID_Init(&TurnPID);
}

/**
 * @brief 平衡控制主更新函数
 *
 * 该函数在1ms定时器中断中被调用，实现以下功能：
 * 1. 每10ms（10次调用）：读取传感器，计算角度，更新角度PID，输出电机PWM
 * 2. 每50ms（50次调用）：读取编码器，计算速度，更新速度环和转向环
 *
 * @param AX 加速度计X轴原始数据
 * @param AY 加速度计Y轴原始数据
 * @param AZ 加速度计Z轴原始数据
 * @param GX 陀螺仪X轴原始数据
 * @param GY 陀螺仪Y轴原始数据
 * @param GZ 陀螺仪Z轴原始数据
 */
void BalanceControl_Update(int16_t AX, int16_t AY, int16_t AZ, int16_t GX, int16_t GY, int16_t GZ)
{
    // 静态计数器，用于实现不同频率的控制周期
    static uint16_t Count0 = 0, Count1 = 0;

    // ==================== 10ms 周期处理 ====================
    // 角度环控制：读取传感器，计算角度，输出电机PWM
    Count0++;
    if (Count0 >= 10)  // 10 * 1ms = 10ms
    {
        Count0 = 0;

        /* ------------------- 步骤1: 计算加速度计角度 ------------------- */
        // 使用反正切函数计算倾斜角度
        // atan2(AX, AZ) 计算X轴和Z轴的夹角
        // 负号是因为安装方向导致的坐标系翻转
        float AngleAcc = -atan2((float)AX, (float)AZ) / 3.14159f * 180.0f;
        AngleAcc += 0.5f;  // 角度偏移补偿，根据实际安装调整

        /* ------------------- 步骤2: 计算陀螺仪角速度 ------------------- */
        // GY是陀螺仪Y轴数据，需要先校准偏移
        float GY_Calibrated = GY - 16;  // 陀螺仪零偏校准值
        // 转换为实际角速度：±32768对应±2000°/s
        float GyroRate = GY_Calibrated / 32768.0f * 2000.0f;

        /* ------------------- 步骤3: 互补滤波融合 ------------------- */
        // 将加速度计角度和陀螺仪角速度融合，得到更稳定的角度估计
        ComplementaryFilter_Update(&BalanceFilter, AngleAcc, GyroRate, 0.01f);

        /* ------------------- 步骤4: 安全保护 ------------------- */
        // 当倾斜角度超过±50°时，自动停止平衡控制
        if (BalanceFilter.Angle > 50 || BalanceFilter.Angle < -50)
        {
            RunFlag = 0;  // 停止平衡控制
        }

        /* ------------------- 步骤5: 角度环PID控制 ------------------- */
        if (RunFlag)
        {
            // 设置角度环的当前值为融合后的角度
            AnglePID.Actual = BalanceFilter.Angle;

            // 更新角度PID控制器
            PID_Update(&AnglePID);

            // 角度环输出作为电机基础PWM
            // 负号是因为电机安装方向导致的控制方向翻转
            AvePWM = -AnglePID.Out;

            /* ------------------- 步骤6: 计算左右轮PWM ------------------- */
            // 左轮PWM = 平均PWM + 差速PWM/2
            // 右轮PWM = 平均PWM - 差速PWM/2
            LeftPWM = AvePWM + DifPWM / 2;
            RightPWM = AvePWM - DifPWM / 2;

            /* ------------------- 步骤7: PWM限幅 ------------------- */
            // 确保PWM值在有效范围内
            if (LeftPWM > 100) LeftPWM = 100;
            if (LeftPWM < -100) LeftPWM = -100;
            if (RightPWM > 100) RightPWM = 100;
            if (RightPWM < -100) RightPWM = -100;

            /* ------------------- 步骤8: 输出到电机 ------------------- */
            Motor_SetPWM(1, LeftPWM);
            Motor_SetPWM(2, RightPWM);
        }
        else
        {
            // 未启动平衡控制，停止电机
            Motor_SetPWM(1, 0);
            Motor_SetPWM(2, 0);
        }
    }

    // ==================== 50ms 周期处理 ====================
    // 速度环和转向环控制：读取编码器，计算速度，更新PID
    Count1++;
    if (Count1 >= 50)  // 50 * 1ms = 50ms
    {
        Count1 = 0;

        /* ------------------- 步骤1: 读取编码器计算速度 ------------------- */
        // 编码器计数转速度公式：
        // 速度(m/s) = 脉冲数 / 每转脉冲数 / 时间(s) / 减速比
        // 44: 编码器每转脉冲数
        // 0.05: 时间间隔50ms = 0.05s
        // 9.27666: 减速比 * π * 轮子直径
        LeftSpeed = Encoder_Get(1) / 44.0f / 0.05f / 9.27666f;
        RightSpeed = Encoder_Get(2) / 44.0f / 0.05f / 9.27666f;

        // 计算平均速度和速度差
        AveSpeed = (LeftSpeed + RightSpeed) / 2.0f;
        DifSpeed = LeftSpeed - RightSpeed;

        /* ------------------- 步骤2: 速度环和转向环PID控制 ------------------- */
        if (RunFlag)
        {
            // 更新速度环PID
            SpeedPID.Actual = AveSpeed;
            PID_Update(&SpeedPID);
            // 速度环输出作为角度环的目标值（微调角度实现速度控制）
            AnglePID.Target = SpeedPID.Out;

            // 更新转向环PID
            TurnPID.Actual = DifSpeed;
            PID_Update(&TurnPID);
            // 转向环输出作为左右轮差速
            DifPWM = TurnPID.Out;
        }
    }
}

/**
 * @brief 设置平衡控制运行标志
 *
 * 启动或停止平衡控制，启动时会重新初始化PID控制器
 *
 * @param flag 1-启动平衡控制，0-停止平衡控制
 */
void BalanceControl_SetRunFlag(uint8_t flag)
{
    if (flag)
    {
        // 启动时重新初始化PID控制器，清除积分项
        PID_Init(&AnglePID);
        PID_Init(&SpeedPID);
        PID_Init(&TurnPID);
    }
    RunFlag = flag;
}

/**
 * @brief 获取平衡控制运行状态
 *
 * @return 当前运行标志值（1-运行中，0-停止）
 */
uint8_t BalanceControl_GetRunFlag(void)
{
    return RunFlag;
}

/**
 * @brief 蓝牙数据处理函数
 *
 * 解析蓝牙接收到的指令，支持：
 * 1. 滑块指令：修改PID参数
 * 2. 摇杆指令：控制速度和转向
 *
 * 数据包格式：
 * - 修改PID参数: [slider,参数名,值]
 *   示例: [slider,AngleKp,5.0]
 * - 遥控指令: [joystick,左右值,上下值]
 *   示例: [joystick,50,0] 表示前进
 */
void BalanceControl_HandleBluetooth(void)
{
    // 检查是否有新的蓝牙数据包
    if (BlueSerial_RxFlag == 1)
    {
        // 使用逗号分隔解析数据包
        char *Tag = strtok(BlueSerial_RxPacket, ",");

        // 判断指令类型
        if (strcmp(Tag, "slider") == 0)
        {
            // 解析参数名和参数值
            char *Name = strtok(NULL, ",");
            char *Value = strtok(NULL, ",");

            // 根据参数名更新对应的PID参数
            if (strcmp(Name, "AngleKp") == 0) AnglePID.Kp = atof(Value);
            else if (strcmp(Name, "AngleKi") == 0) AnglePID.Ki = atof(Value);
            else if (strcmp(Name, "AngleKd") == 0) AnglePID.Kd = atof(Value);
            else if (strcmp(Name, "SpeedKp") == 0) SpeedPID.Kp = atof(Value);
            else if (strcmp(Name, "SpeedKi") == 0) SpeedPID.Ki = atof(Value);
            else if (strcmp(Name, "SpeedKd") == 0) SpeedPID.Kd = atof(Value);
            else if (strcmp(Name, "TurnKp") == 0) TurnPID.Kp = atof(Value);
            else if (strcmp(Name, "TurnKi") == 0) TurnPID.Ki = atof(Value);
            else if (strcmp(Name, "TurnKd") == 0) TurnPID.Kd = atof(Value);
            else if (strcmp(Name, "Offset") == 0) AnglePID.OutOffset = atof(Value);
        }
        else if (strcmp(Tag, "joystick") == 0)
        {
            // 解析摇杆数据
            int8_t LV = atoi(strtok(NULL, ","));  // 左右方向 (-100~100)
            strtok(NULL, ",");                      // 跳过Y值（未使用）
            int8_t RH = atoi(strtok(NULL, ","));   // 上下方向 (-100~100)

            // 设置速度目标和转向目标
            SpeedPID.Target = LV / 25.0f;  // 转换为角度目标 (-4~4)
            TurnPID.Target = RH / 25.0f;   // 转换为差速目标 (-4~4)
        }

        // 清除接收标志，准备接收下一个数据包
        BlueSerial_RxFlag = 0;
    }
}

/**
 * @brief OLED显示函数
 *
 * 在OLED屏幕上实时显示：
 * - 角度环PID参数和状态
 * - 速度环PID参数和状态
 * - 转向环PID参数和状态
 */
void BalanceControl_ShowOLED(void)
{
    // 清除屏幕
    OLED_Clear();

    // ========== 左侧：角度环信息 ==========
    OLED_Printf(0, 0, OLED_6X8, "Angle");           // 标题
    OLED_Printf(0, 8, OLED_6X8, "P:%05.2f", AnglePID.Kp);      // 比例系数
    OLED_Printf(0, 16, OLED_6X8, "I:%05.2f", AnglePID.Ki);     // 积分系数
    OLED_Printf(0, 24, OLED_6X8, "D:%05.2f", AnglePID.Kd);     // 微分系数
    OLED_Printf(0, 32, OLED_6X8, "T:%+05.1f", AnglePID.Target); // 目标角度
    OLED_Printf(0, 40, OLED_6X8, "A:%+05.1f", BalanceFilter.Angle); // 当前角度
    OLED_Printf(0, 48, OLED_6X8, "O:%+05.0f", AnglePID.Out);   // PID输出

    // ========== 中间：速度环信息 ==========
    OLED_Printf(50, 0, OLED_6X8, "Speed");          // 标题
    OLED_Printf(50, 8, OLED_6X8, "%05.2f", SpeedPID.Kp);       // 比例系数
    OLED_Printf(50, 16, OLED_6X8, "%05.2f", SpeedPID.Ki);      // 积分系数
    OLED_Printf(50, 24, OLED_6X8, "%05.2f", SpeedPID.Kd);      // 微分系数
    OLED_Printf(50, 32, OLED_6X8, "%+05.1f", SpeedPID.Target); // 目标速度
    OLED_Printf(50, 40, OLED_6X8, "%+05.1f", AveSpeed);        // 当前速度
    OLED_Printf(50, 48, OLED_6X8, "%+05.0f", SpeedPID.Out);    // PID输出

    // ========== 右侧：转向环信息 ==========
    OLED_Printf(88, 0, OLED_6X8, "Turn");           // 标题
    OLED_Printf(88, 8, OLED_6X8, "%05.2f", TurnPID.Kp);        // 比例系数
    OLED_Printf(88, 16, OLED_6X8, "%05.2f", TurnPID.Ki);       // 积分系数
    OLED_Printf(88, 24, OLED_6X8, "%05.2f", TurnPID.Kd);       // 微分系数
    OLED_Printf(88, 32, OLED_6X8, "%+05.1f", TurnPID.Target);  // 目标差速
    OLED_Printf(88, 40, OLED_6X8, "%+05.1f", DifSpeed);        // 当前差速
    OLED_Printf(88, 48, OLED_6X8, "%+05.0f", TurnPID.Out);     // PID输出

    // 更新显示到屏幕
    OLED_Update();
}
