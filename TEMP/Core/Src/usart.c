/**
  ******************************************************************************
  * @file    usart.c
  * @brief   This file provides code for the configuration
  *          of the USART instances.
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

/* Includes ------------------------------------------------------------------*/
#include "usart.h"

/* USER CODE BEGIN 0 */
#include <stdio.h>
#include <string.h>

/* 串口接收缓冲：中断方式逐字节接收，遇换行符结束一行 */
#define RX_BUF_SIZE 32
static uint8_t  rx_byte;                 /* 单字节接收缓存 */
static uint8_t  rx_buf[RX_BUF_SIZE];     /* 命令行缓冲 */
static uint8_t  rx_idx = 0;              /* 当前写入位置 */
static uint8_t  rx_ready = 0;            /* 1=一行命令已就绪，等待解析 */
/* USER CODE END 0 */

UART_HandleTypeDef huart1;

/* USART1 init function */

void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

void HAL_UART_MspInit(UART_HandleTypeDef* uartHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(uartHandle->Instance==USART1)
  {
  /* USER CODE BEGIN USART1_MspInit 0 */

  /* USER CODE END USART1_MspInit 0 */
    /* USART1 clock enable */
    __HAL_RCC_USART1_CLK_ENABLE();

    __HAL_RCC_GPIOA_CLK_ENABLE();
    /**USART1 GPIO Configuration
    PA9     ------> USART1_TX
    PA10     ------> USART1_RX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_10;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* USART1 interrupt Init */
    HAL_NVIC_SetPriority(USART1_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(USART1_IRQn);
  /* USER CODE BEGIN USART1_MspInit 1 */

  /* USER CODE END USART1_MspInit 1 */
  }
}

void HAL_UART_MspDeInit(UART_HandleTypeDef* uartHandle)
{

  if(uartHandle->Instance==USART1)
  {
  /* USER CODE BEGIN USART1_MspDeInit 0 */

  /* USER CODE END USART1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_USART1_CLK_DISABLE();

    /**USART1 GPIO Configuration
    PA9     ------> USART1_TX
    PA10     ------> USART1_RX
    */
    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_9|GPIO_PIN_10);

    /* USART1 interrupt Deinit */
    HAL_NVIC_DisableIRQ(USART1_IRQn);
  /* USER CODE BEGIN USART1_MspDeInit 1 */

  /* USER CODE END USART1_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */

/* printf 重定向到 USART1，需在 Keil 工程选项中勾选 Use MicroLIB */
#ifdef __GNUC__
  #define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
  #define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif

PUTCHAR_PROTOTYPE
{
    HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, 0xFFFF);
    return ch;
}

/*
 * 启动串口中断接收（在初始化后调用一次）
 */
void USART_Start_Receive(void)
{
    rx_idx = 0;
    rx_ready = 0;
    HAL_UART_Receive_IT(&huart1, &rx_byte, 1);
}

/*
 * 串口接收完成回调（HAL 库在每收到一个字节后调用）
 * 逐字节存入 rx_buf，遇到 '\r' 或 '\n' 视为一行结束，置 rx_ready 标志
 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if(huart->Instance == USART1)
    {
        if(rx_byte == '\r' || rx_byte == '\n')
        {
            /* 行结束：仅当缓冲非空时标记就绪 */
            if(rx_idx > 0)
            {
                rx_buf[rx_idx] = '\0';
                rx_ready = 1;
            }
            else
            {
                /* 空行，继续接收 */
                HAL_UART_Receive_IT(&huart1, &rx_byte, 1);
            }
        }
        else
        {
            /* 普通字符存入缓冲 */
            if(rx_idx < RX_BUF_SIZE - 1)
            {
                rx_buf[rx_idx++] = rx_byte;
            }
            HAL_UART_Receive_IT(&huart1, &rx_byte, 1);
        }
    }
}

/*
 * 查询是否收到一行命令
 * 返回 1 表示有命令就绪，并将命令复制到 out（含结束符）
 * 返回 0 表示无新命令
 * 读取后自动清除就绪标志，并重启接收
 */
uint8_t USART_Get_Command(char *out, uint8_t maxlen)
{
    if(!rx_ready) return 0;

    uint8_t i = 0;
    while(i < maxlen - 1 && rx_buf[i] != '\0')
    {
        out[i] = (char)rx_buf[i];
        i++;
    }
    out[i] = '\0';

    rx_idx = 0;
    rx_ready = 0;
    HAL_UART_Receive_IT(&huart1, &rx_byte, 1);
    return 1;
}

/* USER CODE END 1 */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
