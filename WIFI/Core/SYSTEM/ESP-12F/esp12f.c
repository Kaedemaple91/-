#include "esp12f.h"


u8 Esp8266_STA_TCPclinet_Init(u8 *wifi_name,u8 *wifi_key,u8 *server_ip,u16 server_port)
{
	char buff[100];
	char *p=NULL;
	u8 i;
	printf("尝试退出透传模式...\r\n");
	for (i = 0; i < 5; i++)
	{
		Usartx_SendString(&huart2, (uint8_t*)"+++");  // 发送退出透传指令
		HAL_Delay(500);  // 等待500ms
		
		// 检查是否退出成功（发送AT指令，预期返回OK）
		if (Esp8266_SendCmdCheckStat("AT\r\n", "OK\r\n") == 0)
		{
			printf("第%d次尝试退出透传成功\r\n", i+1);
			break;
		}
	}
	if (i >= 5)
	{
		printf("退出透传模式失败\r\n");
		return 0xff;
	}
	
	printf("1.发送测试指令AT\r\n");
	if(Esp8266_SendCmdCheckStat("AT\r\n", "OK\r\n"))
	{
		printf("AT指令测试失败\r\n");
		return 1;
	}
	
	printf("2.关回显\r\n");
	if(Esp8266_SendCmdCheckStat("ATE0\r\n", "OK\r\n"))
	{
		printf("关回显失败\r\n");
		return 2;
	}
	
	printf("3.设置STA模式\r\n");
	if(Esp8266_SendCmdCheckStat("AT+CWMODE=1\r\n","OK\r\n"))
	{
		printf("设置STA模式失败\r\n");
		return 3;
	}
	
	printf("4.模块复位\r\n");
	if(Esp8266_SendCmdCheckStat("AT+RST\r\n","OK\r\n"))
	{
		printf("模块复位失败\r\n");
		return 4;
	}
	Delay_Ms(1000);
	Delay_Ms(1000);
	
	printf("5.关回显\r\n");
	if(Esp8266_SendCmdCheckStat("ATE0\r\n","OK\r\n"))
	{
		printf("关回显失败\r\n");
		return 5;
	}
	
	printf("6.连接WIFI\r\n");
	if(ESP8266_ConectWifi(wifi_name,wifi_key))
	{
		printf("连接WIFI失败\r\n");
		return 6;
	}
	
	printf("7.设置单连接\r\n");
	if(Esp8266_SendCmdCheckStat("AT+CIPMUX=0\r\n","OK"))
	{
		printf("设置单连接失败\r\n");
		return 7;
	}
	
	printf("8.查询IP地址\r\n");
	if(Esp8266_SendCmdCheckStat("AT+CIFSR\r\n","OK\r\n"))
	{
		printf("查询IP地址失败\r\n");
		return 8;
	}
	printf("ip:%s\r\n",usart2_rx_buff);
	
	i=0;
	p=strstr((char *)usart2_rx_buff,"STAIP,\"");//查找字符串
	if(p!=NULL)
	{
		p+=7;
		while((*p!='"') && (*p!='\0'))
		{
			buff[i++]=*p++;
		}
	}
	buff[i]='\0';
	printf("ip:%s\r\n",buff);
	
	snprintf(buff,sizeof(buff),"AT+CIPSTART=\"TCP\",\"%s\",%d\r\n",server_ip,server_port);
	printf("9.连接服务器\r\n");
	if(Esp8266_SendCmdCheckStat(buff,"OK"))
	{
		printf("连接服务器失败\r\n");
		return 9;
	}
	
	printf("10.配置透传模式\r\n");
	if(Esp8266_SendCmdCheckStat("AT+CIPMODE=1\r\n","OK\r\n"))
	{
		printf("配置透传模式失败\r\n");
		return 10;
	}		
	
	printf("开始发送数据\r\n");
	if(Esp8266_SendCmdCheckStat("AT+CIPSEND\r\n",">"))return 11;	
	return 0;
	
}

u8 Esp8266_SendCmdCheckStat(char *cmd, char *expect)
{
  uint8_t i, j;
  for (i = 0; i < 5; i++)  // 最多重试5次
  {
    // 重置接收缓冲区
    usart2_cnt = 0;
    usart2_flag = 0;
    memset(usart2_rx_buff, 0, USART2_RX_BUF_SIZE);
    
    // 发送指令（通过USART2发送给ESP8266）
    HAL_UART_Transmit(&huart2, (uint8_t*)cmd, strlen(cmd), HAL_MAX_DELAY);
    
    // 等待响应（超时500ms，每5ms检测一次）
    for (j = 0; j < 100; j++)
    {
      if (usart2_flag)  // 接收到完整响应（以'\n'结束）
      {
        usart2_rx_buff[usart2_cnt] = '\0';  // 手动添加字符串结束符
        if (strstr((char*)usart2_rx_buff, expect) != NULL)
        {
          // 检测到预期响应（如"OK"）
          usart2_cnt = 0;
          usart2_flag = 0;
          return 0;  // 成功
        }
        else
        {
          // 未检测到预期响应，重置缓冲区
          usart2_cnt = 0;
          usart2_flag = 0;
          memset(usart2_rx_buff, 0, USART2_RX_BUF_SIZE);
        }
      }
      Delay_Ms(5);  
    }
  }
  return 1;  // 失败
}

u8 ESP8266_ConectWifi(u8 *name,u8 *key)
{
	u8 buff[100];
	u8 i,j;
	snprintf((char *)buff,sizeof(buff),"AT+CWJAP=\"%s\",\"%s\"\r\n",name,key);//字符串拼接
//	printf("buff:%s",buff);
	for(i=0;i<5;i++)
	{
		usart2_flag=0;
		usart2_cnt=0;
		Usartx_SendString(&huart2,(u8*)buff);//发送连接WIFI指令
		for(j=0;j<100;j++)
		{
			Delay_Ms(50);
			if(usart2_flag)
			{
				usart2_rx_buff[usart2_cnt]='\0';
//				printf("usart3:%s\r\n",usart3_rx_buff);
				if(strstr((char *)usart2_rx_buff,"WIFI GOT IP"))
				{
					usart2_flag=0;
					usart2_cnt=0;
					return 0;
				}
				else
				{
					usart2_flag=0;
					usart2_cnt=0;
					memset(usart2_rx_buff,0,sizeof(usart2_rx_buff));
				}
			}
			
		}
	}
	return 1;
}

// 串口发送字符串
void Usartx_SendString(UART_HandleTypeDef *huart, uint8_t *str)
{
  HAL_UART_Transmit(huart, str, strlen((char*)str), HAL_MAX_DELAY);  // 阻塞发送
}
