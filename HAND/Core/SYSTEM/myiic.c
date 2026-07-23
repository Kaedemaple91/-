#include "myiic.h"

/* 软件模拟 IIC 驱动 (PB6-SCL, PB7-SDA)
 * 基于实验手册第十三章 IIC 协议接口实现，并修正了手册中的 3 处代码 bug：
 * 1. 起始信号：第二个 SDA 状态应为拉低（非拉高）。
 * 2. 发送应答：应答 0 时应将 SDA 拉低（非拉高）。
 * 3. 发送字节：0/1 判断后应分别输出低/高电平（手册均为高电平）。
 */

static void IIC_SDA_OUT(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = IIC_SDA_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(IIC_SDA_GPIO_Port, &GPIO_InitStruct);
}

static void IIC_SDA_IN(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = IIC_SDA_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(IIC_SDA_GPIO_Port, &GPIO_InitStruct);
}

static void IIC_DelayUs(uint32_t us)
{
    volatile uint32_t cnt;
    while (us--)
    {
        cnt = 16;
        while (cnt--)
        {
            __NOP();
        }
    }
}

void IIC_Init(void)
{
    IIC_SDA_OUT();
    IIC_SDA_HIGH();
    IIC_SCL_HIGH();
}

void IIC_Start(void)
{
    IIC_SDA_OUT();
    IIC_SCL_HIGH();
    IIC_SDA_HIGH();
    IIC_DelayUs(5);
    IIC_SDA_LOW();          /* 起始信号：SCL 高时 SDA 由高变低 */
    IIC_DelayUs(5);
    IIC_SCL_LOW();
}

void IIC_Stop(void)
{
    IIC_SDA_OUT();
    IIC_SCL_LOW();
    IIC_SDA_LOW();
    IIC_DelayUs(5);
    IIC_SCL_HIGH();         /* 停止信号：SCL 高时 SDA 由低变高 */
    IIC_DelayUs(5);
    IIC_SDA_HIGH();
    IIC_DelayUs(5);
}

void IIC_Send_Byte(uint8_t txd)
{
    uint8_t i;
    IIC_SDA_OUT();
    for (i = 0; i < 8; i++)
    {
        IIC_SCL_LOW();
        if (txd & 0x80)
        {
            IIC_SDA_HIGH();
        }
        else
        {
            IIC_SDA_LOW();
        }
        txd <<= 1;
        IIC_DelayUs(2);
        IIC_SCL_HIGH();
        IIC_DelayUs(2);
    }
    IIC_SCL_LOW();
}

uint8_t IIC_Read_Byte(uint8_t ack)
{
    uint8_t i, rxd = 0;
    IIC_SDA_IN();
    for (i = 0; i < 8; i++)
    {
        IIC_SCL_LOW();
        IIC_DelayUs(2);
        IIC_SCL_HIGH();
        rxd <<= 1;
        if (IIC_SDA_READ())
        {
            rxd |= 0x01;
        }
        IIC_DelayUs(2);
    }
    IIC_SCL_LOW();
    if (ack)
    {
        IIC_Ack();
    }
    else
    {
        IIC_NAck();
    }
    return rxd;
}

uint8_t IIC_Wait_Ack(void)
{
    uint8_t i = 0;
    IIC_SDA_HIGH();
    IIC_SDA_IN();
    IIC_DelayUs(2);
    IIC_SCL_HIGH();
    IIC_DelayUs(2);
    while (IIC_SDA_READ())
    {
        i++;
        if (i >= 250)
        {
            IIC_SCL_LOW();
            return 1;       /* 非应答 */
        }
    }
    IIC_SCL_LOW();
    return 0;               /* 应答 */
}

void IIC_Ack(void)
{
    IIC_SDA_OUT();
    IIC_SCL_LOW();
    IIC_SDA_LOW();          /* 应答：拉低 SDA */
    IIC_DelayUs(2);
    IIC_SCL_HIGH();
    IIC_DelayUs(2);
    IIC_SCL_LOW();
}

void IIC_NAck(void)
{
    IIC_SDA_OUT();
    IIC_SCL_LOW();
    IIC_SDA_HIGH();         /* 非应答：释放 SDA */
    IIC_DelayUs(2);
    IIC_SCL_HIGH();
    IIC_DelayUs(2);
    IIC_SCL_LOW();
}

uint8_t IIC_Write_One_Byte(uint8_t daddr, uint8_t reg, uint8_t data)
{
    IIC_Start();
    IIC_Send_Byte(daddr << 1);
    if (IIC_Wait_Ack()) { IIC_Stop(); return 1; }
    IIC_Send_Byte(reg);
    if (IIC_Wait_Ack()) { IIC_Stop(); return 1; }
    IIC_Send_Byte(data);
    if (IIC_Wait_Ack()) { IIC_Stop(); return 1; }
    IIC_Stop();
    return 0;
}

uint8_t IIC_Read_One_Byte(uint8_t daddr, uint8_t reg)
{
    uint8_t data;
    IIC_Start();
    IIC_Send_Byte(daddr << 1);
    IIC_Wait_Ack();
    IIC_Send_Byte(reg);
    IIC_Wait_Ack();
    IIC_Start();
    IIC_Send_Byte((daddr << 1) | 0x01);
    IIC_Wait_Ack();
    data = IIC_Read_Byte(0);
    IIC_Stop();
    return data;
}

uint8_t IIC_Read_nByte(uint8_t daddr, uint8_t reg, uint8_t len, uint8_t *buf)
{
    uint8_t i;
    IIC_Start();
    IIC_Send_Byte(daddr << 1);
    if (IIC_Wait_Ack()) { IIC_Stop(); return 1; }
    IIC_Send_Byte(reg);
    if (IIC_Wait_Ack()) { IIC_Stop(); return 1; }
    IIC_Start();
    IIC_Send_Byte((daddr << 1) | 0x01);
    if (IIC_Wait_Ack()) { IIC_Stop(); return 1; }
    for (i = 0; i < len; i++)
    {
        buf[i] = IIC_Read_Byte((i < (len - 1)) ? 1 : 0);
    }
    IIC_Stop();
    return 0;
}
