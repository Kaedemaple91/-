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
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "myiic.h"
#include "paj7620u2.h"
#include "oled.h"
#include <stdio.h>
#include <string.h>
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
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
  printf("\r\n====================================\r\n");
  printf("PAJ7620U2 Gesture Recognition Test\r\n");
  printf("====================================\r\n");

  OLED_Init();
  OLED_Clear();
  OLED_ShowString(0, 12, (uint8_t *)"System Init...", 8, 1);
  OLED_Refresh();

  if (PAJ7620U2_Init() != 0)
  {
    printf("PAJ7620U2 init failed!\r\n");
    OLED_Clear();
    OLED_ShowString(0, 12, (uint8_t *)"Init Failed!", 8, 1);
    OLED_Refresh();
    while (1);
  }
  printf("PAJ7620U2 init OK.\r\n");

  /* 初始状态：LED 关、蜂鸣器关、OLED 开 */
  uint8_t led_state = 0;
  uint8_t beep_state = 0;
  uint8_t scr_state = 1;
  char status_buf[32];
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    uint16_t gesture = PAJ7620U2_Read_Gesture();
    const char *ges_name = NULL;

    if (gesture != 0)
    {
      switch (gesture)
      {
        case GES_UP:
          ges_name = "Up";
          led_state = 1;
          HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_RESET); /* 开灯（低电平点亮） */
          break;
        case GES_DOWN:
          ges_name = "Down";
          led_state = 0;
          HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_SET);   /* 关灯 */
          break;
        case GES_LEFT:
          ges_name = "Left";
          beep_state = 1;
          HAL_GPIO_WritePin(BEEP_GPIO_Port, BEEP_Pin, GPIO_PIN_SET);   /* 开蜂鸣器 */
          break;
        case GES_RIGHT:
          ges_name = "Right";
          beep_state = 0;
          HAL_GPIO_WritePin(BEEP_GPIO_Port, BEEP_Pin, GPIO_PIN_RESET); /* 关蜂鸣器 */
          break;
        case GES_FORWARD:
          ges_name = "Forward";
          scr_state = 1;
          OLED_DisplayOn();                                            /* 开屏幕 */
          break;
        case GES_BACKWARD:
          ges_name = "Backward";
          scr_state = 0;
          OLED_DisplayOff();                                           /* 关屏幕 */
          break;
        case GES_CLOCKWISE:
          ges_name = "Clockwise";
          led_state = 1;
          beep_state = 1;
          scr_state = 1;
          HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_RESET);
          HAL_GPIO_WritePin(BEEP_GPIO_Port, BEEP_Pin, GPIO_PIN_SET);
          OLED_DisplayOn();
          break;
        case GES_COUNT_CLOCKWISE:
          ges_name = "CounterClockwise";
          led_state = 0;
          beep_state = 0;
          scr_state = 0;
          HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_SET);
          HAL_GPIO_WritePin(BEEP_GPIO_Port, BEEP_Pin, GPIO_PIN_RESET);
          OLED_DisplayOff();
          break;
        default:
          if (gesture & GES_WAVE)
          {
            ges_name = "Wave";
          }
          break;
      }

      if (ges_name != NULL)
      {
        printf("Gesture: %s\r\n", ges_name);

        if (scr_state)
        {
          OLED_Clear();
          if (gesture & GES_WAVE)
          {
            /* Wave 手势显示中文姓名学号：严嘉康 24207229 */
            OLED_ShowChinese(0,  0, 12, 16, 1); /* 严，16×16 */
            OLED_ShowChinese(16, 0, 13, 16, 1); /* 嘉，16×16 */
            OLED_ShowChinese(32, 0, 14, 16, 1); /* 康，16×16 */
            OLED_ShowString(48, 0, (uint8_t *)"24207229", 16, 1); /* 学号，8×16 ASCII */
          }
          else
          {
            OLED_ShowString(0, 0, (uint8_t *)ges_name, 8, 1);
            snprintf(status_buf, sizeof(status_buf), "LED:%s BEEP:%s",
                     led_state ? "ON " : "OFF", beep_state ? "ON " : "OFF");
            OLED_ShowString(0, 12, (uint8_t *)status_buf, 8, 1);
            snprintf(status_buf, sizeof(status_buf), "OLED:%s",
                     scr_state ? "ON " : "OFF");
            OLED_ShowString(0, 24, (uint8_t *)status_buf, 8, 1);
          }
          OLED_Refresh();
        }
      }
    }

    HAL_Delay(100);
    /* USER CODE END 3 */
  }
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
