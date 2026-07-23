#ifndef __KEY_H
#define __KEY_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

typedef uint8_t u8;

/* 按键读取宏：返回引脚电平（按键按下为低电平 0，松开为高电平 1） */
#define KEY1 HAL_GPIO_ReadPin(KEY1_GPIO_Port, KEY1_Pin)
#define KEY2 HAL_GPIO_ReadPin(KEY2_GPIO_Port, KEY2_Pin)

/* USER CODE BEGIN Prototypes */
u8 KEY_GetVal(void);
/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __KEY_H */
