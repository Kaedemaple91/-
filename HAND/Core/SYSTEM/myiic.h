#ifndef __MYIIC_H
#define __MYIIC_H

#include "main.h"
#include "stdint.h"

#define IIC_SDA_HIGH()   HAL_GPIO_WritePin(IIC_SDA_GPIO_Port, IIC_SDA_Pin, GPIO_PIN_SET)
#define IIC_SDA_LOW()    HAL_GPIO_WritePin(IIC_SDA_GPIO_Port, IIC_SDA_Pin, GPIO_PIN_RESET)
#define IIC_SCL_HIGH()   HAL_GPIO_WritePin(IIC_SCL_GPIO_Port, IIC_SCL_Pin, GPIO_PIN_SET)
#define IIC_SCL_LOW()    HAL_GPIO_WritePin(IIC_SCL_GPIO_Port, IIC_SCL_Pin, GPIO_PIN_RESET)
#define IIC_SDA_READ()   HAL_GPIO_ReadPin(IIC_SDA_GPIO_Port, IIC_SDA_Pin)

void IIC_Init(void);
void IIC_Start(void);
void IIC_Stop(void);
void IIC_Send_Byte(uint8_t txd);
uint8_t IIC_Read_Byte(uint8_t ack);
uint8_t IIC_Wait_Ack(void);
void IIC_Ack(void);
void IIC_NAck(void);

uint8_t IIC_Write_One_Byte(uint8_t daddr, uint8_t reg, uint8_t data);
uint8_t IIC_Read_One_Byte(uint8_t daddr, uint8_t reg);
uint8_t IIC_Read_nByte(uint8_t daddr, uint8_t reg, uint8_t len, uint8_t *buf);

#endif
