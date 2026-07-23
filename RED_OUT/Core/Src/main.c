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
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "oled.h"
#include "key.h"
#include "stdio.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define DWT_CYCCNT  (*(volatile uint32_t *)0xE0001004)
#define DWT_CTRL    (*(volatile uint32_t *)0xE0001000)
#define DEMCR       (*(volatile uint32_t *)0xE000EDFC)
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint8_t VAL = 0;
uint8_t buffer[32];
uint8_t key_pressed = 0;  /* 0=无按键, 1=KEY1, 2=KEY2 */
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void DelayUs(uint32_t us);
void Infrared_Send38KHZ(uint32_t time, uint8_t stat);
void Infrared_SendData(uint8_t user, uint8_t key);
void Infrared_SendRepeat(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void DelayUs(uint32_t us)
{
    uint32_t start = DWT_CYCCNT;
    uint32_t ticks = us * (SystemCoreClock / 1000000);
    while((DWT_CYCCNT - start) < ticks);
}

void Infrared_Send38KHZ(uint32_t time, uint8_t stat)
{
    uint32_t i = 0;
    if(stat)
    {
        for(i = 0; i < time / 13; i++)
        {
            HAL_GPIO_TogglePin(RED_IE_GPIO_Port, RED_IE_Pin);
            DelayUs(13);
        }
    }
    else
    {
        HAL_GPIO_WritePin(RED_IE_GPIO_Port, RED_IE_Pin, GPIO_PIN_RESET);
        DelayUs(time);
    }
}

void Infrared_SendData(uint8_t user, uint8_t key)
{
    uint32_t data = ((~key & 0xFF) << 24) | ((key & 0xFF) << 16) | ((~user & 0xFF) << 8) | ((user & 0xFF) << 0);
    uint32_t i;

    /* 1. 发送 9ms 载波 */
    Infrared_Send38KHZ(9000, 1);
    /* 2. 发送 4.5ms 低电平 */
    Infrared_Send38KHZ(4500, 0);
    /* 3. 发送 32 位数据，低位先发 */
    for(i = 0; i < 32; i++)
    {
        Infrared_Send38KHZ(560, 1);
        if(data & 0x01)
        {
            Infrared_Send38KHZ(1680, 0);
        }
        else
        {
            Infrared_Send38KHZ(560, 0);
        }
        data >>= 1;
    }
    /* 4. 发送停止位 */
    Infrared_Send38KHZ(560, 1);
}

void Infrared_SendRepeat(void)
{
    /* NEC 重复码：9ms 载波 + 2.25ms 低电平 + 560us 载波 */
    Infrared_Send38KHZ(9000, 1);
    Infrared_Send38KHZ(2250, 0);
    Infrared_Send38KHZ(560, 1);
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
  /* USER CODE BEGIN 2 */
  /* 使能 DWT 周期计数器，用于 DelayUs */
  DEMCR |= (1 << 24);
  DWT_CYCCNT = 0;
  DWT_CTRL |= (1 << 0);

  OLED_Init();
  OLED_Clear();
  OLED_Display_str(32, 0, 8, 16, "NEC CODE");
  snprintf((char *)buffer, sizeof(buffer), "VAL:%d ", VAL);
  OLED_Display_str(32, 2, 8, 16, (char *)buffer);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    uint8_t key;

    key = KEY_GetVal();
    if(key)
    {
      /* 首次按下：蜂鸣器响 50ms，发送完整 NEC 帧，VAL 加 1 */
      key_pressed = key;

      HAL_GPIO_WritePin(BEEP_GPIO_Port, BEEP_Pin, GPIO_PIN_SET);
      HAL_Delay(50);
      HAL_GPIO_WritePin(BEEP_GPIO_Port, BEEP_Pin, GPIO_PIN_RESET);

      VAL++;
      Infrared_SendData(VAL, VAL);

      snprintf((char *)buffer, sizeof(buffer), "VAL:%d ", VAL);
      OLED_Display_str(32, 2, 8, 16, (char *)buffer);
    }
    else if(key_pressed)
    {
      /* 长按保持：继续发送完整 NEC 帧，VAL 连续递增 */
      if(((key_pressed == 1) && (!KEY1)) || ((key_pressed == 2) && (!KEY2)))
      {
        HAL_Delay(20);

        VAL++;
        Infrared_SendData(VAL, VAL);

        snprintf((char *)buffer, sizeof(buffer), "VAL:%d ", VAL);
        OLED_Display_str(32, 2, 8, 16, (char *)buffer);
      }
      else
      {
        key_pressed = 0;
      }
    }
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
