#ifndef _DHT11_H
#define _DHT11_H
#include "main.h"
#include <stdint.h>

/* IO方向设置：PA0，CRL 寄存器低 4 位控制 */
#define DHT11_IO_IN()  {GPIOA->CRL&=0XFFFFFFF0;GPIOA->CRL|=0X00000007;}
#define DHT11_IO_OUT() {GPIOA->CRL&=0XFFFFFFF0;GPIOA->CRL|=0X00000003;}

/* IO操作函数 */
#define DHT11_DQ_OUT(x)  if(x){GPIOA->ODR|=1<<0;}else{GPIOA->ODR&=~(1<<0);}//写数据
#define DHT11_DQ_IN    (!!(GPIOA->IDR&1<<0))//读数据

/* 函数声明 */
void     DHT11_Rst(void);
uint8_t  DHT11_Check(void);
uint8_t  DHT11_Read_Bit(void);
uint8_t  DHT11_Read_Byte(void);
uint8_t  DHT11_Read_Data(uint8_t *temp, uint8_t *humi);
uint8_t  DHT11_Init(void);

#endif
