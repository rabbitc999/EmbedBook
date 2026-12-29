#ifndef __LCD_FONT_H
#define __LCD_FONT_H

#include "stm32f10x.h"

#include <stdint.h>

// 8x16 ASCII 点阵字模，每个字符 16 字节，按可见字符顺序排列
extern const uint8_t LCD_F16X08[][16];
// 12x24 ASCII 点阵字模，每个字符 48 字节
extern const uint8_t LCD_F24X12[][48];
// 16x32 ASCII 点阵字模，每个字符 64 字节
extern const uint8_t LCD_F32X16[][64];

/**
 * @brief 16x16 汉字字模条目：Data 为点阵数据，Index 为该汉字的多字节编码
 */
typedef struct LCD_CH1616
{
    uint8_t Data[32];
    char Index[3];
} LCD_CH1616;

extern const LCD_CH1616 LCD_CF16X16[];

#endif
