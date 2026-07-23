#include "dht11.h"

void DHT11_Rst(void)
{
	DHT11_IO_OUT(); //配置为输出模式
	DHT11_DQ_OUT(0); //总线拉低
	Delay_Ms(20); //拉低至少 18ms
	DHT11_DQ_OUT(1); //总线拉高
	DelayUs(30); //主机拉高 20~40us
}
