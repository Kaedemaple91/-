#include "ws2813.h"

/*==================== 全局变量 ====================*/
/* 彩灯 RGB 分量及状态，供 main.c 和 stm32f1xx_it.c 共享 */
/* volatile: 这些变量在中断和主循环之间共享，防止编译器优化缓存 */
volatile uint8_t r = 0;            /* 红色分量 */
volatile uint8_t g = 0;            /* 绿色分量 */
volatile uint8_t b = 0;            /* 蓝色分量 */
volatile uint8_t ws2812_stat = 0;  /* 0=静态颜色, 1=呼吸灯, 2=闪烁切换 */
volatile uint8_t rgb_stat = 0;     /* 呼吸灯颜色过渡状态机 */

/*==================== 延时函数 ====================*/
/* 72MHz 主频，1 周期 ≈ 13.89ns */

/**
 * @brief  微秒级延时（基于 NOP，用于 WS2813 复位）
 *         大约 1us，不需要很精确，只要 >300us 即可
 */
static __attribute__((noinline)) void ws2813_delay_us(volatile uint16_t us)
{
    while(us--)
    {
        __NOP();__NOP();__NOP();__NOP();__NOP();
        __NOP();__NOP();__NOP();__NOP();__NOP();
        __NOP();__NOP();__NOP();__NOP();__NOP();
        __NOP();__NOP();__NOP();__NOP();__NOP();
        __NOP();__NOP();__NOP();__NOP();__NOP();
        __NOP();__NOP();__NOP();__NOP();__NOP();
        __NOP();__NOP();__NOP();__NOP();__NOP();
        __NOP();__NOP();__NOP();__NOP();__NOP();
        __NOP();__NOP();__NOP();__NOP();__NOP();
        __NOP();__NOP();__NOP();__NOP();__NOP();
        __NOP();__NOP();__NOP();__NOP();__NOP();
        __NOP();__NOP();__NOP();__NOP();__NOP();
        __NOP();__NOP();__NOP();__NOP();__NOP();
        __NOP();__NOP();__NOP();__NOP();__NOP();
        __NOP();__NOP();__NOP();__NOP();__NOP();
    }
}

/*==================== WS2813 驱动函数 ====================*/

/**
 * @brief  发送 1 字节数据（WS2813 单线归零码协议）
 *         采用固定 NOP 序列精确控制高低电平时间，避免循环函数开销导致 0 码被误判为 1 码。
 *         72MHz 下：
 *           1 码: T1H ≈ 760ns, T1L ≈ 820ns
 *           0 码: T0H ≈ 320ns, T0L ≈ 820ns
 * @param  data: 待发送的字节
 */
void WS2813_Send_Data(uint8_t data)
{
    uint8_t i = 8;
    while(i--)
    {
        if(data & 0x80)
        {
            GPIOA->BSRR = 1 << 0;    /* PA0 输出高电平 */
            /* T1H: 54 个 NOP ≈ 750ns */
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();
            GPIOA->BSRR = 1 << 16;   /* PA0 输出低电平 */
            /* T1L: 58 个 NOP ≈ 800ns */
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();
        }
        else
        {
            GPIOA->BSRR = 1 << 0;    /* PA0 输出高电平 */
            /* T0H: 22 个 NOP ≈ 300ns */
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();
            GPIOA->BSRR = 1 << 16;   /* PA0 输出低电平 */
            /* T0L: 58 个 NOP ≈ 800ns */
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();__NOP();__NOP();
            __NOP();__NOP();__NOP();
        }
        data = data << 1;
    }
}

/**
 * @brief  设置彩灯颜色（驱动 2 颗级联 WS2813）
 *         WS2813 数据顺序为 G-R-B，每颗灯 24bit
 * @param  r: 红色分量 0~255
 * @param  g: 绿色分量 0~255
 * @param  b: 蓝色分量 0~255
 */
void Ws2813_Display_corol(uint8_t r, uint8_t g, uint8_t b)
{
    GPIOA->BSRR = 1 << 16;      /* 拉低复位 */
    ws2813_delay_us(500);        /* 复位时间 >300us */
    __disable_irq();            /* 关中断：WS2813 协议对时序敏感，防止中断打断 */
    WS2813_Send_Data(g);        /* 第 1 颗: G */
    WS2813_Send_Data(r);        /* 第 1 颗: R */
    WS2813_Send_Data(b);        /* 第 1 颗: B */
    WS2813_Send_Data(g);        /* 第 2 颗: G */
    WS2813_Send_Data(r);        /* 第 2 颗: R */
    WS2813_Send_Data(b);        /* 第 2 颗: B */
    __enable_irq();             /* 恢复中断 */
}

/**
 * @brief  关闭所有彩灯
 */
void ws2813_Del(void)
{
    Ws2813_Display_corol(0, 0, 0);
}
