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
extern uint8_t ttp224_stat;  /* Touch key status, defined in stm32f1xx_it.c */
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
  /* USER CODE BEGIN 2 */
	OLED_Init();
	OLED_Displey_Imag(48,0,32,32,(uint8_t *)android);
	HAL_Delay(1000);
	OLED_Clear();
	OLED_Display_folnt(32,0,16,0);
	OLED_Display_folnt(32+16,0,16,1);
	OLED_Display_folnt(32+16*2,0,16,2);
	OLED_Display_folnt(32+16*3,0,16,3);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  uint8_t last_stat = 0xFF;
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
		if(ttp224_stat != last_stat)
		{
			last_stat = ttp224_stat;
			OLED_Clear();
			switch(ttp224_stat)
			{
				case 0:
			OLED_Displey_Imag(48,0,32,32,(uint8_t *)nokey_img);
			break;
				default:
				OLED_Display_folnt(32,0,16,0);
				OLED_Display_folnt(32+16,0,16,1);
				OLED_Display_folnt(32+16*2,0,16,2);
				OLED_Display_folnt(32+16*3,0,16,3);
				break;
			}
			if(ttp224_stat != 0)
			{
				switch(ttp224_stat)
				{
					case 1:
					OLED_Display_str(0,2,8,16," KEY1 ON ");
					break;
					case 2:
					OLED_Display_str(0,2,8,16," KEY2 ON ");
					break;
					case 3:
					OLED_Display_str(0,2,8,16," KEY1 2 ON ");
					break;
					case 4:
					OLED_Display_str(0,2,8,16," KEY3 ON ");
					break;
					case 5:
					OLED_Display_str(0,2,8,16," KEY1 3 ON ");
					break;
					case 6:
					OLED_Display_str(0,2,8,16," KEY2 3 ON ");
					break;
					case 7:
					OLED_Display_str(0,2,8,16," KEY1 2 3 ON ");
					break;
					case 8:
					OLED_Display_str(0,2,8,16," KEY4 ON ");
					break;
					case 9:
					OLED_Display_str(0,2,8,16," KEY1 4 ON ");
					break;
					case 10:
					OLED_Display_str(0,2,8,16," KEY2 4 ON ");
					break;
					case 11:
					OLED_Display_str(0,2,8,16," KEY1 2 4 ON ");
					break;
					case 12:
					OLED_Display_str(0,2,8,16," KEY3 4 ON ");
					break;
					case 13:
					OLED_Display_str(0,2,8,16," KEY1 3 4 ON ");
					break;
					case 14:
					OLED_Display_str(0,2,8,16," KEY2 3 4 ON ");
					break;
					case 15:
					OLED_Display_str(0,2,8,16," KEY1 2 3 4 ON");
					break;
				}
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
