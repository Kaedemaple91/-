#ifndef __PAJ7620U2_H
#define __PAJ7620U2_H

#include "main.h"
#include "stdint.h"

#define PAJ7620_ID              0x73

#define PAJ_REGITER_BANK_SEL    0xEF
#define PAJ_BANK0               0x00
#define PAJ_BANK1               0x01

#define PAJ_SUSPEND_CMD         0x03
#define PAJ_SET_INT_FLAG1       0x41
#define PAJ_SET_INT_FLAG2       0x42
#define PAJ_GET_INT_FLAG1       0x43
#define PAJ_GET_INT_FLAG2       0x44
#define PAJ_GET_STATE           0x45
#define PAJ_OPERATION_ENABLE    0x72

#define GES_UP                  0x01
#define GES_DOWN                0x02
#define GES_LEFT                0x04
#define GES_RIGHT               0x08
#define GES_FORWARD             0x10
#define GES_BACKWARD            0x20
#define GES_CLOCKWISE           0x40
#define GES_COUNT_CLOCKWISE     0x80
#define GES_WAVE                0x100

uint8_t PAJ7620U2_Init(void);
uint16_t PAJ7620U2_Read_Gesture(void);

#endif
