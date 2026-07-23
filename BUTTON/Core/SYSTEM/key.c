#include "key.h"

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  按键检测函数（含软件消抖）
  * @retval 0: 无按键按下；1: KEY1 按下；2: KEY2 按下
  */
u8 KEY_GetVal(void)
{
  u8 static stat = 0;
  if((!KEY1 || !KEY2) && !stat)
  {
    stat = 1;
    HAL_Delay(30);
    if(!KEY1) return 1;
    else if(!KEY2) return 2;
    else return 0;
  }
  else
  {
    if(KEY1 && KEY2) stat = 0;
  }
  return 0;
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
