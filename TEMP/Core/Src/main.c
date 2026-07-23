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
#include "dht11.h"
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
uint8_t temperature[2] = {0};   /* temperature[0]=整数, temperature[1]=小数 */
uint8_t humidity[2]    = {0};   /* humidity[0]=整数,    humidity[1]=小数 */
uint8_t buff[32]       = {0};   /* 显示/命令缓存 */
uint8_t stat           = 0;     /* DHT11 读取状态 */
uint16_t time          = 0;     /* 轮询计时 */

/* 阈值（可通过串口修改）：默认温度 30°C，湿度 80% */
uint8_t temp_th = 30;
uint8_t humi_th = 80;

/* 串口命令缓存 */
char cmd_buf[32] = {0};
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/*
 * 解析串口命令并修改阈值
 * 命令格式: "T30" 设置温度阈值为 30；"H80" 设置湿度阈值为 80
 * 解析成功返回 1，否则返回 0
 */
static uint8_t Parse_Command(const char *cmd)
{
    int val = 0;
    uint8_t i = 1;

    if(cmd[0] != 'T' && cmd[0] != 't' && cmd[0] != 'H' && cmd[0] != 'h')
        return 0;

    /* 解析后续数字 */
    while(cmd[i] >= '0' && cmd[i] <= '9')
    {
        val = val * 10 + (cmd[i] - '0');
        i++;
        if(val > 255) val = 255;    /* 限制范围 */
    }

    if(i == 1) return 0;            /* 没有数字 */

    if(cmd[0] == 'T' || cmd[0] == 't')
    {
        temp_th = (uint8_t)val;
        printf("Temp TH=%d\r\n", temp_th);
    }
    else
    {
        humi_th = (uint8_t)val;
        printf("Humi TH=%d\r\n", humi_th);
    }
    return 1;
}

/*
 * 蜂鸣器控制：超阈值报警
 * 温度或湿度任一超过阈值，蜂鸣器开；否则关
 */
static void BEEP_Check(void)
{
    if(temperature[0] >= temp_th || humidity[0] >= humi_th)
        HAL_GPIO_WritePin(BEEP_GPIO_Port, BEEP_Pin, GPIO_PIN_SET);   /* 报警 */
    else
        HAL_GPIO_WritePin(BEEP_GPIO_Port, BEEP_Pin, GPIO_PIN_RESET); /* 正常 */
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
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
  OLED_Init();                 /* OLED 初始化 */

  /* DHT11 初始化（内部会初始化 DWT 精确延时）*/
  DHT11_Init();

  /* 启动串口中断接收 */
  USART_Start_Receive();

  /* 打印使用说明 */
  printf("\r\n=== DHT11 Temp/Humi Monitor ===\r\n");
  printf("Send T<val> to set temp threshold, e.g. T30\r\n");
  printf("Send H<val> to set humi threshold, e.g. H80\r\n");
  printf("Default: Temp TH=%d, Humi TH=%d\r\n", temp_th, humi_th);

  /* OLED 显示标签 + 初始值/阈值（格式: T25.3/30）*/
  OLED_Display_str(0, 0, 8, 16, (uint8_t *)"T:0.0/");
  sprintf((char *)buff, "%d", temp_th);
  OLED_Display_str(48, 0, 8, 16, buff);
  OLED_Display_str(0, 2, 8, 16, (uint8_t *)"H:0.0/");
  sprintf((char *)buff, "%d", humi_th);
  OLED_Display_str(48, 2, 8, 16, buff);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    /* 1. 检查串口命令并更新阈值 */
    if(USART_Get_Command(cmd_buf, sizeof(cmd_buf)))
    {
      if(!Parse_Command(cmd_buf))
      {
        printf("Bad cmd. Usage: T30 / H80\r\n");
      }
    }

    /* 2. 周期读取温湿度 */
    HAL_Delay(1);              /* 对应 PDF 中 Delay_Ms(1) */
    time++;
    if(time >= 100)
    {
      time = 0;
      stat = DHT11_Read_Data(temperature, humidity);   /* 读取温湿度值 */
      if(!stat)
      {
        /* 串口输出温湿度（含阈值）*/
        printf("Temp:%d.%dC(TH:%d)  Humi:%d.%d%%(HH:%d)\r\n",
               temperature[0], temperature[1], temp_th,
               humidity[0],    humidity[1], humi_th);

        /* 更新式显示：T:当前值/阈值 */
        sprintf((char *)buff, "T:%d.%1d/%d", temperature[0], temperature[1], temp_th);
        OLED_Display_str(0, 0, 8, 16, buff);

        /* 更新式显示：H:当前值/阈值 */
        sprintf((char *)buff, "H:%d.%1d/%d", humidity[0], humidity[1], humi_th);
        OLED_Display_str(0, 2, 8, 16, buff);

        /* 蜂鸣器阈值检查 */
        BEEP_Check();
      }
      else
      {
        /* 读取失败：不打印，OLED 保持上次显示不更新 */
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
