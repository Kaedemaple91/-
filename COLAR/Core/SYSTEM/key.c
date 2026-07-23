#include "key.h"

uint8_t KEY_GetVal(void)
{
    static uint8_t stat = 0;
    static uint32_t press_tick = 0;
    uint8_t key1 = KEY1;
    uint8_t key2 = KEY2;

    if(!key1 || !key2)          /* 有按键按下 */
    {
        if(stat == 0)           /* 首次检测到按下 */
        {
            stat = 1;
            press_tick = HAL_GetTick();
        }
        else if(stat == 1 && (HAL_GetTick() - press_tick) >= 20)  /* 20ms 消抖 */
        {
            stat = 2;           /* 确认按下，标记为已处理 */
            key1 = KEY1;        /* 重新读取按键状态 */
            key2 = KEY2;
            if(!key1 && key2) return 1;  /* K1 按下 */
            if(!key2 && key1) return 2;  /* K2 按下 */
        }
        /* stat == 2 表示已经返回过按键值，需松手后重置 */
    }
    else                        /* 无按键，松手后重置 */
    {
        stat = 0;
    }
    return 0;
}