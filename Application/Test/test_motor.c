/**
  ******************************************************************************
  * @file    test_motor.c
  * @brief   电机测试模块
  * 
  * 测试功能：
  * - 电机方向控制验证
  * - PWM调速功能测试
  * - 占空比线性变化测试
  * 
  * 硬件连接：
  * - 电机1：IN1-PB12, IN2-PB13, PWM-PA0(TIM2_CH1)
  * - 电机2：IN1-PB14, IN2-PB15, PWM-PA1(TIM2_CH2)
  * 
  * 测试方法：
  * - 阶段1：电机1正转PWM递增 (0 -> 10000)
  * - 阶段2：电机1反转PWM递增 (0 -> -10000)
  * - 阶段3：电机2正转PWM递增 (0 -> 10000)
  * - 阶段4：电机2反转PWM递增 (0 -> -10000)
  * - 阶段5：双电机同时中速正转
  * - 阶段6：双电机停止
  * 
  * 警告：测试时请将车轮悬空！
  * 
  ******************************************************************************
  */

#include "test_motor.h"
#include "bsp_motor.h"
#include "log.h"
#include "stm32f1xx_hal.h"

typedef enum {
    MOTOR_STEP_STOP = 0,
    MOTOR_STEP_M1_FORWARD,
    MOTOR_STEP_M1_BACKWARD,
    MOTOR_STEP_M2_FORWARD,
    MOTOR_STEP_M2_BACKWARD,
    MOTOR_STEP_BOTH_FORWARD,
    MOTOR_STEP_BOTH_STOP
} MotorTestStep_t;

static MotorTestStep_t MotorStep = MOTOR_STEP_STOP;
static int16_t MotorPWM = 0;
static uint32_t MotorCount = 0;

#define MOTOR_TEST_INTERVAL 50
#define MOTOR_PWM_STEP 500
#define MOTOR_MAX_PWM 10000

void Test_Motor_Init(void)
{
    LOGI("[MOTOR] Motor test module initialized");
    LOGW("[MOTOR] WARNING: Please lift wheels before motor test!");
}

void Test_Motor_Start(void)
{
    MotorStep = MOTOR_STEP_STOP;
    MotorPWM = 0;
    MotorCount = 0;
    
    Motor_SetPWM(1, 0);
    Motor_SetPWM(2, 0);
    
    LOGI("[MOTOR] Motor test started");
    LOGI("[MOTOR] Test sequence:");
    LOGI("[MOTOR] 1. Motor1 forward (0->10000)");
    LOGI("[MOTOR] 2. Motor1 backward (0->-10000)");
    LOGI("[MOTOR] 3. Motor2 forward (0->10000)");
    LOGI("[MOTOR] 4. Motor2 backward (0->-10000)");
    LOGI("[MOTOR] 5. Both motors forward");
    LOGI("[MOTOR] 6. Stop");
}

void Test_Motor_Process(void)
{
    MotorCount++;
    
    if (MotorCount < MOTOR_TEST_INTERVAL) return;
    
    MotorCount = 0;
    
    switch (MotorStep)
    {
        case MOTOR_STEP_STOP:
            Motor_SetPWM(1, 0);
            Motor_SetPWM(2, 0);
            MotorStep = MOTOR_STEP_M1_FORWARD;
            MotorPWM = 0;
            LOGI("[MOTOR] Step 1: Motor1 forward test");
            break;
            
        case MOTOR_STEP_M1_FORWARD:
            MotorPWM += MOTOR_PWM_STEP;
            if (MotorPWM >= MOTOR_MAX_PWM)
            {
                MotorPWM = MOTOR_MAX_PWM;
                MotorStep = MOTOR_STEP_M1_BACKWARD;
                LOGI("[MOTOR] Step 2: Motor1 backward test");
            }
            Motor_SetPWM(1, MotorPWM);
            LOG("[MOTOR] Motor1 PWM: %d", MotorPWM);
            break;
            
        case MOTOR_STEP_M1_BACKWARD:
            MotorPWM -= MOTOR_PWM_STEP;
            if (MotorPWM <= -MOTOR_MAX_PWM)
            {
                MotorPWM = -MOTOR_MAX_PWM;
                MotorStep = MOTOR_STEP_M2_FORWARD;
                LOGI("[MOTOR] Step 3: Motor2 forward test");
            }
            Motor_SetPWM(1, MotorPWM);
            LOG("[MOTOR] Motor1 PWM: %d", MotorPWM);
            break;
            
        case MOTOR_STEP_M2_FORWARD:
            Motor_SetPWM(1, 0);
            MotorPWM += MOTOR_PWM_STEP;
            if (MotorPWM >= MOTOR_MAX_PWM)
            {
                MotorPWM = MOTOR_MAX_PWM;
                MotorStep = MOTOR_STEP_M2_BACKWARD;
                LOGI("[MOTOR] Step 4: Motor2 backward test");
            }
            Motor_SetPWM(2, MotorPWM);
            LOG("[MOTOR] Motor2 PWM: %d", MotorPWM);
            break;
            
        case MOTOR_STEP_M2_BACKWARD:
            MotorPWM -= MOTOR_PWM_STEP;
            if (MotorPWM <= -MOTOR_MAX_PWM)
            {
                MotorPWM = -MOTOR_MAX_PWM;
                MotorStep = MOTOR_STEP_BOTH_FORWARD;
                LOGI("[MOTOR] Step 5: Both motors forward");
            }
            Motor_SetPWM(2, MotorPWM);
            LOG("[MOTOR] Motor2 PWM: %d", MotorPWM);
            break;
            
        case MOTOR_STEP_BOTH_FORWARD:
            Motor_SetPWM(1, 5000);
            Motor_SetPWM(2, 5000);
            LOGI("[MOTOR] Both motors at 5000");
            MotorStep = MOTOR_STEP_BOTH_STOP;
            break;
            
        case MOTOR_STEP_BOTH_STOP:
            Motor_SetPWM(1, 0);
            Motor_SetPWM(2, 0);
            LOGI("[MOTOR] Test completed, motors stopped");
            MotorStep = MOTOR_STEP_STOP;
            break;
    }
}
