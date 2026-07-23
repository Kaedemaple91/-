#include "dht11.h"
#include "main.h"

/*
 * 使用 DWT（数据观察点与跟踪）周期计数器实现精确微秒延时
 * STM32F1 (Cortex-M3) 内置 DWT，72MHz 下 1us = 72 个周期
 * 这比 __NOP() 循环可靠得多，不受编译器优化级别影响
 */
#define DEM_CR      (*(volatile uint32_t *)0xE000EDFC)
#define DWT_CR      (*(volatile uint32_t *)0xE0001000)
#define DWT_CYCCNT  (*(volatile uint32_t *)0xE0001004)

static void DWT_Delay_Init(void)
{
    DEM_CR |= (uint32_t)(1u << 24);   /* TRCENA：使能 DWT */
    DWT_CYCCNT = 0;                   /* 清零计数器 */
    DWT_CR  |= (uint32_t)1u;          /* CYCCNTENA：使能周期计数 */
}

static void DelayUs(uint32_t nus)
{
    uint32_t ticks = nus * (SystemCoreClock / 1000000U);
    uint32_t told  = DWT_CYCCNT;
    while((DWT_CYCCNT - told) < ticks);
}

/*
 * 步骤二：起始信号
 * 主机拉低至少 18ms，再拉高 20~40us
 */
void DHT11_Rst(void)
{
    DHT11_IO_OUT();      //配置为输出模式
    DHT11_DQ_OUT(0);     //总线拉低
    HAL_Delay(20);       //拉低至少 18ms（对应 PDF 中 Delay_Ms(20)）
    DHT11_DQ_OUT(1);     //总线拉高
    DelayUs(30);         //主机拉高 20~40us
}

/*
 * 步骤三：回响信号
 * DHT11 拉低 83us 后拉高 87us
 * 返回 0 表示检测到 DHT11，1 表示未检测到
 */
uint8_t DHT11_Check(void)
{
    uint8_t retry = 0;
    DHT11_IO_IN();       //配置为输入模式

    while(!DHT11_DQ_IN && retry < 100)   //DHT11 会拉低 83us 左右
    {
        retry++;
        DelayUs(1);
    }
    if(retry >= 100) return 1;

    while(DHT11_DQ_IN && retry < 100)    //DHT11 拉低后会再次拉高 87us
    {
        retry++;
        DelayUs(1);
    }
    if(retry >= 100) return 1;

    return 0;
}

/*
 * 步骤四：读取一位数据
 * 通过判断 40us 后的电平区分 0/1
 */
uint8_t DHT11_Read_Bit(void)
{
    uint8_t retry = 0;
    while(DHT11_DQ_IN && retry < 100)    //等待变为低电平
    {
        retry++;
        DelayUs(1);
    }
    retry = 0;
    while(!DHT11_DQ_IN && retry < 100)   //等待变高电平
    {
        retry++;
        DelayUs(1);
    }
    DelayUs(40);                          //等待 40us

    if(DHT11_DQ_IN) return 1;
    else return 0;
}

/*
 * 读取一字节（8 位）数据
 */
uint8_t DHT11_Read_Byte(void)
{
    uint8_t i, dat = 0;
    for(i = 0; i < 8; i++)
    {
        dat <<= 1;
        dat |= DHT11_Read_Bit();
    }
    return dat;
}

/*
 * 获取一次温湿度数据
 * 数据格式: 40bit = 16bit 湿度 + 16bit 温度 + 8bit 校验和
 * temp[0]=温度整数, temp[1]=温度小数
 * humi[0]=湿度整数, humi[1]=湿度小数
 * 返回 0 表示成功
 */
uint8_t DHT11_Read_Data(uint8_t *temp, uint8_t *humi)
{
    uint8_t stat = 0xff;
    uint8_t buf[5] = {0};
    uint8_t i;

    DHT11_Rst();         //起始信号
    stat = DHT11_Check();
    if(stat == 0)        //应答信号
    {
        for(i = 0; i < 5; i++)    //读取 40 位数据
        {
            buf[i] = DHT11_Read_Byte();
        }
        if((buf[0] + buf[1] + buf[2] + buf[3]) == buf[4])
        {
            *humi++ = buf[0];
            *humi   = buf[1];
            *temp++ = buf[2];
            *temp   = buf[3];
        }
        else
        {
            stat = 2;   /* 校验和错误 */
        }
    }
    else return stat;
    return 0;
}

/*
 * DHT11 初始化：初始化 DWT 延时、发送信号并检测模块是否正常
 * 返回 0 表示正常，1 表示异常
 */
uint8_t DHT11_Init(void)
{
    DWT_Delay_Init();   /* 初始化精确微秒延时 */
    DHT11_DQ_OUT(1);    /* 上拉 */
    HAL_Delay(1500);    /* DHT11 上电后需要 1S 越过不稳定状态，这里多留余量 */
    DHT11_Rst();        /* 复位 DHT11 */
    return DHT11_Check();   /* 等待 DHT11 的回应 */
}
