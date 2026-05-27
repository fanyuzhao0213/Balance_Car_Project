/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  *
  * 平衡车项目主程序入口文件
  *
  * 程序结构：
  * 1. HAL库初始化
  * 2. 系统时钟配置（72MHz）
  * 3. 外设初始化（GPIO、I2C、TIM、UART）
  * 4. 自定义驱动初始化
  * 5. 主循环（按键处理、蓝牙通信、OLED显示）
  * 6. 定时器中断（传感器读取、平衡控制）
  *
  * 控制架构：
  * - 角度环：维持车身平衡（10ms周期）
  * - 速度环：控制前进/后退（50ms周期）
  * - 转向环：控制左右转向（50ms周期）
  *
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "i2c.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
#include "bsp_led.h"
#include "bsp_key.h"
#include "bsp_motor.h"
#include "bsp_encoder.h"
#include "bsp_mpu6050.h"
#include "bsp_oled.h"
#include "bsp_bluetooth.h"
#include "balance_control.h"

/* Test mode configuration */
#define ENABLE_TEST_MODE    1       // 1=启用测试模式, 0=禁用测试模式
#define ENABLE_RTT_LOG      1       // 1=启用RTT日志, 0=禁用RTT日志

#if ENABLE_TEST_MODE
#include "test.h"
#endif

#if ENABLE_RTT_LOG
#include "log.h"
#endif

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
/**
 * @brief 传感器原始数据变量
 *
 * 存储MPU6050读取的6轴数据：
 * - AX/AY/AZ: 加速度计数据
 * - GX/GY/GZ: 陀螺仪数据
 */
int16_t AX, AY, AZ, GX, GY, GZ;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();       // GPIO初始化
  MX_I2C1_Init();       // I2C1初始化（OLED）
  MX_I2C2_Init();       // I2C2初始化（MPU6050）
  MX_TIM1_Init();       // TIM1初始化（1ms中断）
  MX_TIM2_Init();       // TIM2初始化（PWM输出）
  MX_TIM3_Init();       // TIM3初始化（编码器1）
  MX_TIM4_Init();       // TIM4初始化（编码器2）
  MX_USART1_UART_Init(); // USART1初始化
  MX_USART2_UART_Init(); // USART2初始化（蓝牙）

  /* USER CODE BEGIN 2 */
  /* ------------------- 自定义驱动初始化 ------------------- */
  LED_Init();              // LED指示灯初始化
  Key_Init();              // 按键初始化
  Motor_Init();            // 电机驱动初始化
  Encoder_Init();          // 编码器初始化
  MPU6050_Init();          // MPU6050传感器初始化
  OLED_Init();             // OLED显示屏初始化
  BlueSerial_Init();       // 蓝牙串口初始化
  BalanceControl_Init();   // 平衡控制初始化

  /* ------------------- 测试模块初始化 ------------------- */
#if ENABLE_TEST_MODE
  Test_Init();             // 测试模块初始化
#endif

#if ENABLE_RTT_LOG
  LOG_CLEAR();
  LOGI("==========================================");
  LOGI("=    STM32 Balance Car Project           =");
  LOGI("=           System Started                =");
  LOGI("==========================================");
  #if ENABLE_TEST_MODE
  LOGI("[SYS] Test mode: ENABLED");
  #else
  LOGI("[SYS] Test mode: DISABLED");
  #endif
#endif

  /* 启动TIM1定时器中断（1ms周期）*/
  HAL_TIM_Base_Start_IT(&htim1);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* ------------------- LED指示运行状态 ------------------- */
    // 如果平衡控制正在运行，LED点亮；否则熄灭
    if (BalanceControl_GetRunFlag())
    {
        LED_ON();
    }
    else
    {
        LED_OFF();
    }

    /* ------------------- 按键控制 ------------------- */
    // 检测按键输入
    uint8_t KeyNum = Key_GetNum();
    if (KeyNum == 1)
    {
        // 按键1切换平衡控制状态（启动/停止）
        BalanceControl_SetRunFlag(!BalanceControl_GetRunFlag());
    }

    /* ------------------- 蓝牙数据处理 ------------------- */
    // 解析蓝牙接收到的指令（PID参数调整、遥控指令）
    BalanceControl_HandleBluetooth();

    /* ------------------- 测试模式处理 ------------------- */
#if ENABLE_TEST_MODE
    // 处理测试指令
    Test_Process();

    // 处理蓝牙测试指令
    extern uint8_t BlueSerial_RxFlag;
    extern char BlueSerial_RxPacket[100];
    if (BlueSerial_RxFlag)
    {
        Test_HandleBluetooth(BlueSerial_RxPacket);
    }
#endif

    /* ------------------- OLED显示 ------------------- */
    // 更新OLED显示内容（PID参数、角度、速度等）
    BalanceControl_ShowOLED();

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/**
  * @brief TIM1定时器中断回调函数
  *
  * TIM1配置为1ms中断，在此函数中执行：
  * 1. 按键扫描（消抖）
  * 2. 读取MPU6050传感器数据
  * 3. 更新平衡控制算法
  *
  * @param htim 定时器句柄
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    // 判断是否是TIM1的中断
    if (htim->Instance == TIM1)
    {
        // 按键扫描（20ms消抖周期）
        Key_Tick();

        // 读取MPU6050传感器数据
        MPU6050_ReadData(&AX, &AY, &AZ, &GX, &GY, &GZ);

        // 更新平衡控制算法
        BalanceControl_Update(AX, AY, AZ, GX, GY, GZ);
    }
}

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
