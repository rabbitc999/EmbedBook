#ifndef __KEY_H
#define __KEY_H

#include "stm32f10x.h"  // 包含STM32F10x系列微控制器的头文件

/**
 * @brief 初始化四个按键引脚为上拉输入
 * @param 无
 * @return 无返回值
 */
void KEY_Init(void);
/**
 * @brief 读取 KEY1 状态
 * @param 无
 * @return 1=按下，0=松开
 */
uint8_t KEY1_Get(void);
/**
 * @brief 读取 KEY2 状态
 * @param 无
 * @return 1=按下，0=松开
 */
uint8_t KEY2_Get(void);
/**
 * @brief 读取 KEY3 状态
 * @param 无
 * @return 1=按下，0=松开
 */
uint8_t KEY3_Get(void);
/**
 * @brief 读取 KEY4 状态
 * @param 无
 * @return 1=按下，0=松开
 */
uint8_t KEY4_Get(void);

#endif
