#ifndef __KEY_H
#define __KEY_H

#include "stm32f10x.h"  // 包含STM32F10x系列微控制器的头文件

/**
 * @brief 初始化按键 GPIO 为上拉输入
 * @return 无返回值（void）
 */
void KEY_Init(void);
/**
 * @brief 读取 KEY1 引脚电平（按下返回 1）
 * @return 函数返回值（具体含义见实现）
 */
uint8_t KEY1_Get(void);
/**
 * @brief 读取 KEY2 引脚电平（按下返回 1）
 * @return 函数返回值（具体含义见实现）
 */
uint8_t KEY2_Get(void);
/**
 * @brief 读取 KEY3 引脚电平（按下返回 1）
 * @return 函数返回值（具体含义见实现）
 */
uint8_t KEY3_Get(void);
/**
 * @brief 读取 KEY4 引脚电平（按下返回 1）
 * @return 函数返回值（具体含义见实现）
 */
uint8_t KEY4_Get(void);

#endif
