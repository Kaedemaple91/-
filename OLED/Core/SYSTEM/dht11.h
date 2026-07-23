#ifndef _DHT11_H
#define _DHT11_H
#include "main.h"

//IO方向设置
#define DHT11_IO_IN()  {GPIOA->CRL&=0XFFFFFF0;GPIOA->CRL|=0X00000007;}
#define DHT11_IO_OUT() {GPIOA->CRL&=0XFFFFFF0;GPIOA->CRL|=0X00000003;}
////IO操作函数
#define DHT11_DQ_OUT(x)  if(x){GPIOA->ODR|=1<<0;}else{GPIOA->ODR&=~(1<<0);}//写数据
#define DHT11_DQ_IN    (!!(GPIOA->IDR&1<<0))//读数据

#endif