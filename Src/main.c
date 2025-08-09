/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * <h2><center>&copy; Copyright (c) 2020 STMicroelectronics.
 * All rights reserved.</center></h2>
 *
 * This software component is licensed by ST under BSD 3-Clause license,
 * the "License"; You may not use this file except in compliance with the
 * License. You may obtain a copy of the License at:
 *                        opensource.org/licenses/BSD-3-Clause
 *
 ******************************************************************************
 */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "dma.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stm32_dsp.h"
#include "table_fft.h"
#include "Max7219.h"
#include "math.h"
#include "OLED.h"
#include "ws2812.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define AD_Gain 5

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
#define NPT 256              // FFT Point
#define PI2 6.28318530717959 // PI * 2
#define SIZE_OF_FREQ 8       // Bar size
#define FALLBACK_LATCY 1     //
// 指数平滑滤波参数
#define SMOOTH_FACTOR_LOW 0.3f  // 低频平滑系数（慢响应）
#define SMOOTH_FACTOR_MID 0.25f // 中频平滑系数
#define SMOOTH_FACTOR_HIGH 0.2f // 高频平滑系数（快响应）

// 最大亮度限制
#define MAX_BRIGHTNESS_LOW 90  // 低频最大亮度
#define MAX_BRIGHTNESS_MID 100 // 中频最大亮度
#define MAX_BRIGHTNESS_HIGH 80 // 高频最大亮度

// 设定两个阈值
#define LOW_ON_TH 120
#define LOW_OFF_TH 60
#define MID_ON_TH 120
#define MID_OFF_TH 60
#define HIGH_ON_TH 120
#define HIGH_OFF_TH 60

#define ENERGY_FILTER_ALPHA 0.1f // 0.1~0.3之间可调，越大反应越快
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint32_t adcValues[NPT] = {0};
long lBufInArray[NPT];
long lBufOutArray[NPT / 2];
long lBufMagArray[NPT / 2];
uint8_t fftDisplayBuffer[SIZE_OF_FREQ];
uint16_t count;
uint32_t lastKeyPressedTime;
uint8_t isReverse = 0;

uint8_t Max7219_Mode = 0;
// 静态变量保存LED状态
static uint8_t led1_on = 0, led2_on = 0, led3_on = 0;

uint16_t TIM2_Count1 = 0, TIM2_Count2 = 0, TIM2_Count3 = 0, TIM2_Count4 = 0;
uint16_t oledcount = 0, ledcount = 0;
uint8_t uart2_rx_data; // 串口接收变量
static float energy_filtered = 0;

// 在全局变量区添加
static uint8_t pop_state = 0; // 0:未触发 1:已高电平 2:已低电平
static uint32_t pop_timer = 0;
static uint8_t last_Max7219_Mode = 0;

static uint8_t is_ws2812 = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
int64_t map(int64_t x, int64_t in_min, int64_t in_max, int64_t out_min, int64_t out_max)
{
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}
void GetPowerMag(void)
{
  signed short lX, lY;
  float X, Y, Mag;
  unsigned short i;
  for (i = 0; i < NPT / 2; i++)
  {
    lX = (lBufOutArray[i] << 16) >> 16;
    lY = (lBufOutArray[i] >> 16);

    X = NPT * ((float)lX) / 32768;
    Y = NPT * ((float)lY) / 32768;
    Mag = sqrt(X * X + Y * Y) * 1.0 / NPT;
    if (i == 0)
      lBufMagArray[i] = (unsigned long)(Mag * 32768);
    else
      lBufMagArray[i] = (unsigned long)(Mag * 65536);
  }
}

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
  MX_DMA_Init();
  MX_ADC1_Init();
  MX_TIM3_Init();
  MX_USART2_UART_Init();
  MX_TIM1_Init();
  MX_TIM2_Init();
  /* USER CODE BEGIN 2 */
  HAL_Delay(500);
  Max7219_Init();
  OLED_Init();
  HAL_ADCEx_Calibration_Start(&hadc1);
  HAL_ADC_Start_DMA(&hadc1, adcValues, NPT);
  HAL_TIM_Base_Start(&htim3);
  HAL_TIM_Base_Start_IT(&htim2);

  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
  //  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);
  //  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_3);
  //  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_4);

  // 串口
  HAL_UART_Receive_IT(&huart2, &uart2_rx_data, 1);
	HAL_GPIO_WritePin(LED_GPIO_Port,LED_Pin,GPIO_PIN_SET);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    if (Max7219_Mode != 1)
    {
      switch (ledcount)
      {
      case 0:
        HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, GPIO_PIN_RESET);
        break;
      case 1:
        HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, GPIO_PIN_SET);
        break;
      case 2:
        HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, GPIO_PIN_SET);
        break;
      case 3:
        HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_SET);
        break;
      }
    }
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
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
   * in the RCC_OscInitTypeDef structure.
   */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI_DIV2;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL16;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
   */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_ADC;
  PeriphClkInit.AdcClockSelection = RCC_ADCPCLK2_DIV6;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
  HAL_ADC_Stop_DMA(&hadc1);
  Max7219_Init();
  for (uint16_t i = 0; i < NPT; i++)
  {
    lBufInArray[i] = ((signed short)(adcValues[i] - 2048) * AD_Gain) << 16;
  }

  cr4_fft_256_stm32(lBufOutArray, lBufInArray, NPT);
  GetPowerMag();

  uint8_t value = 0;
  uint8_t barIndex;

  for (uint8_t i = 0; i < SIZE_OF_FREQ; i++)
  {
    // 将频谱值映射到0-8范围
    value = map(lBufMagArray[i * 4 + 3], 0, 128, 0, 8);
    value = value > 8 ? 8 : value;

    if (!isReverse)
    {
      value = (~(0xFF << value)) | 1;
      barIndex = i;

      if (value > fftDisplayBuffer[barIndex])
      {
        fftDisplayBuffer[barIndex] = value;
      }
      else if (fftDisplayBuffer[barIndex] > 0x01 && (count++ > FALLBACK_LATCY))
      {
        fftDisplayBuffer[barIndex] >>= 1;
        count = 0;
      }
    }
    else
    {
      value = 0xFF << (7 - value) | 0x80;
      barIndex = 7 - i;

      if (value > fftDisplayBuffer[barIndex])
      {
        fftDisplayBuffer[barIndex] = value;
      }
      else if (fftDisplayBuffer[barIndex] > 0x80 && (count++ > FALLBACK_LATCY))
      {
        fftDisplayBuffer[barIndex] <<= 1;
        count = 0;
      }
    }

    // 点阵屏显示
    if (Max7219_Mode == 0)
    {
      for (uint8_t i = 0; i < SIZE_OF_FREQ; i++)
      {
        uint8_t rotatedValue = 0;

        for (uint8_t j = 0; j < 8; j++)
        {
          if (fftDisplayBuffer[j] & (1 << i))
          {
            rotatedValue |= (1 << (7 - j));
          }
        }
        Max7219_Digit(1, i, rotatedValue);
        Max7219_Digit(2, i, rotatedValue);
      }
    }
    // 例如
    uint32_t low = 0, mid = 0, high = 0;
    for (uint8_t i = 0; i < 3; i++)
      low += lBufMagArray[i];
    for (uint8_t i = 3; i < 6; i++)
      mid += lBufMagArray[i];
    for (uint8_t i = 6; i < 8; i++)
      high += lBufMagArray[i];
    if (Max7219_Mode == 1)
    {
      // low
      if (!led3_on && low > LOW_ON_TH)
        led3_on = 1;
      if (led3_on && low < LOW_OFF_TH)
        led3_on = 0;
      HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, led3_on ? GPIO_PIN_SET : GPIO_PIN_RESET);

      // mid
      if (!led2_on && mid > MID_ON_TH)
        led2_on = 1;
      if (led2_on && mid < MID_OFF_TH)
        led2_on = 0;
      HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, led2_on ? GPIO_PIN_SET : GPIO_PIN_RESET);

      // high
      if (!led1_on && high > HIGH_ON_TH)
        led1_on = 1;
      if (led1_on && high < HIGH_OFF_TH)
        led1_on = 0;
      HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, led1_on ? GPIO_PIN_SET : GPIO_PIN_RESET);

      // 联动PWM
      uint32_t energy = low + mid + high;
      // 一阶低通滤波
      energy_filtered = ENERGY_FILTER_ALPHA * energy + (1.0f - ENERGY_FILTER_ALPHA) * energy_filtered;
      // 归一化到0~Period（假设Period=999）
      uint32_t pwm = (uint32_t)(energy_filtered / 100);
      if (pwm > 999)
        pwm = 999;
      __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, pwm);
    }
    if (Max7219_Mode != 1)
    {
      __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 20);
    }
    HAL_ADC_Start_DMA(&hadc1, adcValues, NPT);
  }
}
// 定时器中断
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim->Instance == TIM2)
  {

    TIM2_Count1++;
    TIM2_Count2++;
    TIM2_Count3++;
    TIM2_Count4++;
    static unsigned int counter = 0;
    if (TIM2_Count1 >= 75)
    {
      TIM2_Count1 = 0;
      oledcount++;
      ledcount++;
      ledcount %= 4;
    }
    if (TIM2_Count3 >= 200)
    {
      TIM2_Count3 %= 100;
      //HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
    }
    if (Max7219_Mode == 1 && TIM2_Count2 >= 100)
    {
      TIM2_Count2 = 0;
      Max7219_Init();
      Max7219_Display(1, counter);
      counter++;
      if (counter > Max7219_DisplayCount(1))
      {
        count = 0;
        Max7219_Mode = 0;
      }
    }
    if (is_ws2812 == 1)
      rainbow_effect(255);
		else if(is_ws2812==0){ ws2812_set_all(0);ws2812_update();}
    if (TIM2_Count4 >= 100)
    {
      TIM2_Count4 = 0;
      // 检测上升沿
      if (Max7219_Mode == 1 && last_Max7219_Mode == 0 && pop_state == 0)
      {
        pop_timer = 0;
        pop_state = 1;
        // 进入pop_state==1时，立即拉低POP，确保不会误触发
        HAL_GPIO_WritePin(POP_GPIO_Port, POP_Pin, GPIO_PIN_RESET);
      }
      last_Max7219_Mode = Max7219_Mode;
      if (pop_state == 1)
      {
        pop_timer++;
        if (pop_timer >= 130)
        { // 65秒
          HAL_GPIO_WritePin(POP_GPIO_Port, POP_Pin, GPIO_PIN_SET);
          is_ws2812 = 1;
          pop_state = 2;
          pop_timer = 0;
        }
      }
      else if (pop_state == 2)
      {
        pop_timer++;
        if (pop_timer >= 20)
        { // 10秒
          HAL_GPIO_WritePin(POP_GPIO_Port, POP_Pin, GPIO_PIN_RESET);
          is_ws2812 = 0;
          pop_state = 0;
          pop_timer = 0;
        }
      }
    }
  }
}
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if (huart->Instance == USART2) // 判断是 USART2 接收到的数据
  {
    if (uart2_rx_data == 0x01)
    {
      Max7219_Mode = 1;
			HAL_GPIO_TogglePin(LED_GPIO_Port,LED_Pin);
    }
    HAL_UART_Transmit(&huart2, &uart2_rx_data, 1, 10);
    // 重新开启下一次接收
    HAL_UART_Receive_IT(&huart2, &uart2_rx_data, 1);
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
     tex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
