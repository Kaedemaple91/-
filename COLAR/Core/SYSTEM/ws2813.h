#ifndef __WS2813_H
#define __WS2813_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

/* WS2813 彩灯全局变量，供 main.c 和 stm32f1xx_it.c 共享 */
/* volatile: 中断与主循环共享，防止编译器缓存优化 */
extern volatile uint8_t r;          /* 红色分量 */
extern volatile uint8_t g;          /* 绿色分量 */
extern volatile uint8_t b;          /* 蓝色分量 */
extern volatile uint8_t ws2812_stat;  /* 0=静态颜色, 1=呼吸灯, 2=闪烁切换 */
extern volatile uint8_t rgb_stat;     /* 呼吸灯颜色过渡状态机 */

/* WS2813 驱动接口 */
void WS2813_Send_Data(uint8_t data);
void Ws2813_Display_corol(uint8_t r, uint8_t g, uint8_t b);
void ws2813_Del(void);

#ifdef __cplusplus
}
#endif

#endif /* __WS2813_H */
