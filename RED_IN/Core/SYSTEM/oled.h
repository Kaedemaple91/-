#ifndef __OLED_H
#define __OLED_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

/* OLED hardware interface macros (from experiment manual page 69) */
#define OLED_DAT 1  /* High level: send data */
#define OLED_CMD 0  /* Low level: send command */

#define OLED_SCK(x)  HAL_GPIO_WritePin(OLED_SCK_GPIO_Port, OLED_SCK_Pin, (GPIO_PinState)(x))
#define OLED_MOSI(x) HAL_GPIO_WritePin(OLED_MOSI_GPIO_Port, OLED_MOSI_Pin, (GPIO_PinState)(x))
#define OLED_RES(x)  HAL_GPIO_WritePin(OLED_RST_GPIO_Port, OLED_RST_Pin, (GPIO_PinState)(x))
#define OLED_DC(x)   HAL_GPIO_WritePin(OLED_DC_GPIO_Port, OLED_DC_Pin, (GPIO_PinState)(x))
#define OLED_CS(x)   HAL_GPIO_WritePin(OLED_CS_GPIO_Port, OLED_CS_Pin, (GPIO_PinState)(x))

/* OLED screen parameters: 0.91 inch, 128x32, 4-wire SPI */
#define OLED_PAGE_NUM    4    /* 32 / 8 = 4 pages */
#define OLED_WIDTH       128
#define OLED_HEIGHT      32

/* Function prototypes */
void OLED_SPI_ReadWriteOneByte(uint8_t data, uint8_t cmd);
void OLED_Init(void);
void OLED_Clear(void);
void OLED_SetPos(uint8_t x, uint8_t y);
void OLED_Displey_Imag(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint8_t *data);
void OLED_Display_folnt(uint8_t x, uint8_t y, uint8_t size, uint8_t num);
void OLED_Display_str(uint8_t x, uint8_t y, uint8_t w, uint8_t h, char *str);

/* External image data */
extern const uint8_t android[];
extern const uint8_t nokey_img[4][32];

#ifdef __cplusplus
}
#endif

#endif /* __OLED_H */
