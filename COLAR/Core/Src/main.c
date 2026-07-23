/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2026 STMicroelectronics.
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
#include "tim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "key.h"
#include "oled.h"
#include "ws2813.h"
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
  MX_TIM4_Init();
  /* USER CODE BEGIN 2 */
  __HAL_TIM_ENABLE_IT(&htim4, TIM_IT_UPDATE);  /* 使能 TIM4 更新中断 */
  OLED_Init();                         /* OLED 初始化 */
  OLED_Clear();
  HAL_Delay(500);

  /* 显示界面标签（全大写，行距加大） */
  OLED_ShowString(0,  0, (uint8_t *)"STATE:", 16, 1);
  OLED_ShowString(50, 0, (uint8_t *)"OFF",    16, 1);
  OLED_ShowString(0, 22, (uint8_t *)"K1:COLOR K2:BREATH", 8, 1);
  OLED_Refresh();

  ws2813_Del();                        /* 关灯 */

  uint8_t key;
  uint8_t i = 0, stat = 0;
  uint8_t last_r = 0, last_g = 0, last_b = 0;
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    key = KEY_GetVal();

    if(key == 1)                          /* 按键1: 切换颜色 */
    {
      i++;
      if(i >= 11) i = 1;                  /* 10种模式循环 */
      TIM4->CR1 &= ~(1 << 0);            /* 停止定时器 */
      ws2812_stat = 0;
      rgb_stat = 0;
      OLED_ShowString(50, 0, (uint8_t *)"      ", 16, 1);  /* 清除状态文字 */

      if(i == 1)                          /* 红 */
      {
        r = 255; g = 0; b = 0;
        OLED_ShowString(50, 0, (uint8_t *)"RED", 16, 1);
      }
      if(i == 2)                          /* 绿 */
      {
        r = 0; g = 255; b = 0;
        OLED_ShowString(50, 0, (uint8_t *)"GREEN", 16, 1);
      }
      if(i == 3)                          /* 蓝 */
      {
        r = 0; g = 0; b = 255;
        OLED_ShowString(50, 0, (uint8_t *)"BLUE", 16, 1);
      }
      if(i == 4)                          /* 黄 */
      {
        r = 255; g = 255; b = 0;
        OLED_ShowString(50, 0, (uint8_t *)"YELLOW", 16, 1);
      }
      if(i == 5)                          /* 橙 */
      {
        r = 255; g = 128; b = 0;
        OLED_ShowString(50, 0, (uint8_t *)"ORANGE", 16, 1);
      }
      if(i == 6)                          /* 青 */
      {
        r = 0; g = 255; b = 255;
        OLED_ShowString(50, 0, (uint8_t *)"CYAN", 16, 1);
      }
      if(i == 7)                          /* 粉 */
      {
        r = 255; g = 105; b = 180;
        OLED_ShowString(50, 0, (uint8_t *)"PINK", 16, 1);
      }
      if(i == 8)                          /* 紫 */
      {
        r = 128; g = 0; b = 128;
        OLED_ShowString(50, 0, (uint8_t *)"PURPLE", 16, 1);
      }
      if(i == 9)                          /* 白 */
      {
        r = 255; g = 255; b = 255;
        OLED_ShowString(50, 0, (uint8_t *)"WHITE", 16, 1);
      }
      if(i == 10)                         /* 闪烁切换 */
      {
        OLED_ShowString(50, 0, (uint8_t *)"FLASH", 16, 1);
      }
      OLED_Refresh();
    }

    if(key == 2)                          /* 按键2: 开关呼吸灯 */
    {
      stat = !stat;
      OLED_ShowString(50, 0, (uint8_t *)"      ", 16, 1);  /* 清除状态文字 */
      if(stat)
      {
        i = 0;
        r = g = b = 0;
        TIM4->ARR = 40;                   /* 4ms 中断周期 */
        ws2812_stat = 1;                  /* 呼吸灯模式 */
        TIM4->CR1 |= 1 << 0;             /* 启动定时器 */
        OLED_ShowString(50, 0, (uint8_t *)"COLOR", 16, 1);
      }
      else
      {
        i = 0;
        r = g = b = 0;
        TIM4->CR1 &= ~(1 << 0);          /* 停止定时器 */
        OLED_ShowString(50, 0, (uint8_t *)"OFF", 16, 1);
      }
      OLED_Refresh();
    }

    if(i == 10)                           /* 闪光灯 */
    {
      TIM4->ARR = 2000;                   /* 200ms 中断周期 */
      ws2812_stat = 2;                    /* 闪烁切换模式 */
      r = g = b = 0;
      i = 11;
      TIM4->CR1 |= 1 << 0;               /* 启动定时器 */
    }

    /* 仅在颜色变化或呼吸/闪烁模式下刷新 WS2813，减少总线占用 */
    if(ws2812_stat != 0 || r != last_r || g != last_g || b != last_b)
    {
      Ws2813_Display_corol(r, g, b);
      last_r = r; last_g = g; last_b = b;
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

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
