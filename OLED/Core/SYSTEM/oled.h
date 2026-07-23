#ifndef _OLED_H
#define _OLED_H
#include "main.h"

#define OLED_DAT 1 //高电平发送数据
#define OLED_CMD 0 //低电平发送命令

#define OLED_SCK(x)  HAL_GPIO_WritePin(OLED_SCK_GPIO_Port, OLED_SCK_Pin, (GPIO_PinState)x)  //时钟
#define OLED_MOSI(x) HAL_GPIO_WritePin(OLED_MOSI_GPIO_Port, OLED_MOSI_Pin, (GPIO_PinState)x)//数据线
#define OLED_RES(x)  HAL_GPIO_WritePin(OLED_RST_GPIO_Port, OLED_RST_Pin, (GPIO_PinState)x)  //复位
#define OLED_DC(x)   HAL_GPIO_WritePin(OLED_DC_GPIO_Port, OLED_DC_Pin, (GPIO_PinState)x)    //数据命令选择线
#define OLED_CS(x)   HAL_GPIO_WritePin(OLED_CS_GPIO_Port, OLED_CS_Pin, (GPIO_PinState)x)    //片选

/* 驱动函数声明 */
void OLED_SPI_ReadWriteOneByte(uint8_t data, uint8_t cmd);
void OLED_Init(void);       // OLED初始化
void OLED_Clear(void);      // 清屏
void OLED_SetPos(uint8_t x, uint8_t y); // 设置显示坐标
void OLED_ShowChinese24x24(uint8_t x, uint8_t y, uint8_t index); // 显示24*24汉字
void OLED_ShowChinese16x16(uint8_t x, uint8_t y, uint8_t index); // 显示16*16汉字
void OLED_ShowImage(uint8_t x, uint8_t y, uint8_t width, uint8_t height, const uint8_t *p); // 显示图片

/* 外部变量声明（定义在font.c中） */
extern const uint8_t font_24_24[][24*24/8];
extern const uint8_t font_16_16[][16*16/8];
extern const uint8_t img[][80];

#endif