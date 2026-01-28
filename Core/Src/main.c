/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* USER CODE BEGIN Includes */
#include "motor.h"
#include "pid.h"
#include "track.h"
#include "mpu6050.h"
#include "oled.h"
#include <math.h>
#include <stdio.h>
#include "oledfont.h"
#include <string.h>
#include "app_oled.h"

/* USER CODE END Includes */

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
#define MAX_W_TARGET 120.0f // 最大角速度 °/s
#define W_ACCEL 600.0f // 角速度加速度 °/s²
#define ANGLE_OK 5.0f
#define W_OK 5.0f
#define TURN_PWM_LIMIT 350
#define IR1 HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_8) 
#define IR2 HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_4) 
#define IR3 HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_9)
#define IR4 HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_8)

PID_t line_pid; 
PID_t angle_pid;
PID_t gyro_pid;
extern I2C_HandleTypeDef hi2c2;
extern UART_HandleTypeDef huart1;

typedef enum {
	CAR_LINE = 0,
	CAR_TURN_TRACK,
	CAR_PRE_TURN
} CarState_t;

CarState_t car_state = CAR_LINE;
uint32_t pre_turn_timer = 0;

float target_angle = 0.0f;
float w_target = 0.0f;
int turn_dir = 0;
uint32_t last_tick = 0;
float start_yaw=0.0f;
uint32_t turn_timer = 0;


static float limit(float v, float max)
{
	if (v > max) return max;
	if (v < -max) return -max;
	return v;
}
#define PRE_TURN_MS 290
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
  MX_GPIO_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_TIM8_Init();
  MX_I2C2_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
	Motor_Init(); 
	OLED_Init();
	HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_2);
	
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2);
	
	PID_Init(&gyro_pid,6.0f,0.1f,0.5f,TURN_PWM_LIMIT);
	PID_Init(&line_pid,6.5f,0.0f,12.0f,300.0f);
	PID_Init(&angle_pid,3.5f,0.0f,0.15f,MAX_W_TARGET);
	MPU_Init();
	MPU_Calibrate(500);
	HAL_Delay(1500);
	last_tick = HAL_GetTick();//记录开始时间点
	int base_speed =320;
	static int current_line_speed = 0;
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
		if(HAL_GetTick()- last_tick >=5)
		{
			uint32_t now = HAL_GetTick();
			float dt = (now - last_tick)*0.001f;//dt为0.001秒
			last_tick = now;//
			
			MPU6050_UpdateYaw(); 
			//读取红外循迹情况，用于直线判断。			
			float yaw = MPU6050_GetYaw();//获取角度
			float gyro_z = MPU6050_GetGyroZ();//获取角速度
			
			switch (car_state)
			{
			/* ========== 巡线 ========== */
				case CAR_LINE:
				{
					int s1 = (IR1 == GPIO_PIN_RESET);
					int s2 = (IR2 == GPIO_PIN_RESET);
					int s3 = (IR3 == GPIO_PIN_RESET);
					int s4 = (IR4 == GPIO_PIN_RESET);

					TrackState_t ts = Track_GetState(s1, s2, s3, s4);
					float err = Track_GetError();
					if (ts == TRACK_LEFT_90 || ts == TRACK_RIGHT_90)
					{
            turn_dir = (ts == TRACK_LEFT_90) ? 1 : -1;
            pre_turn_timer = now;      // 记录进入预转弯的时间
            car_state = CAR_PRE_TURN;  // 先进入补偿状态
            break;
					}
					if (current_line_speed < base_speed) {
						current_line_speed += 5; // 每 5ms 增加 5 个单位，大约 150ms 恢复到正常车速
					}
					//正常巡线。
					float diff = PID_Calc(&line_pid, err);
					diff = limit (diff,120);
					
					Motor_Set(base_speed + diff, base_speed - diff);
					break;
				}
				case CAR_PRE_TURN://准备进入直角//
				{
					Motor_Set(base_speed, base_speed); // 直行冲出一段距离
					if (now - pre_turn_timer >= PRE_TURN_MS)//跳出准备阶段
					{
							start_yaw = MPU6050_GetYaw();
							target_angle = start_yaw + (turn_dir * 90.0f);//设定目标角度
							PID_Reset(&angle_pid);
							PID_Reset(&gyro_pid);
							turn_timer = now;         // 开始转弯计时
							car_state = CAR_TURN_TRACK;
					}
					break;
				}
				case CAR_TURN_TRACK:
				{				
					float yaw = MPU6050_GetYaw();
					float angle_err = target_angle - yaw; // 目标角度由 start_yaw + 90 计算得来
					float gyro_z_now = MPU6050_GetGyroZ();
					// 角度环输出目标角速度
					float w_cmd = PID_Calc(&angle_pid, angle_err);
					// 角速度环输出 PWM
					float w_err = w_cmd - gyro_z_now;
					float pwm = PID_Calc(&gyro_pid, w_err);
					
					pwm = limit(pwm, TURN_PWM_LIMIT);
					
					Motor_Set(-pwm, pwm);
					// 退出条件：角度接近(用角速度会导致转弯过慢)。
					if (fabs(angle_err) < ANGLE_OK )
            {
							Motor_Set(-150, -150); // 瞬间反向电磁刹车
							HAL_Delay(20);         // 极短延迟
							Motor_Set(0, 0); 
							current_line_speed = 150;
							PID_Reset(&line_pid);  // 关键！必须清空巡线PID的累计误差
							car_state = CAR_LINE;
             }
					break;
				}
			}
		}
		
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
#ifdef USE_FULL_ASSERT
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
