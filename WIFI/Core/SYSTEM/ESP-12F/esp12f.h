#ifndef _ESP12F_H
#define _ESP12F_H

#include "main.h"
#include "usart.h"
#include "delay.h"
u8 Esp8266_STA_TCPclinet_Init(u8 *wifi_name,u8 *wifi_key,u8 *server_ip,u16 server_port);
u8 Esp8266_SendCmdCheckStat(char *cmd, char *expect);
u8 ESP8266_ConectWifi(u8 *name,u8 *key);
void Usartx_SendString(UART_HandleTypeDef *huart, uint8_t *str);
#endif

