#ifndef __KEY_H
#define __KEY_H

#include "stm32f10x.h"  // 包含STM32F10x系列微控制器的头文件

/**
 * @brief 初始化按键 GPIO
 * @param 无
 * @return 无返回值
 */
void KEY_Init(void);
/**
 * @brief 读取 KEY1 按键状态
 * @param 无
 * @return 1-按下，0-松开
 */
uint8_t KEY1_Get(void);
/**
 * @brief 读取 KEY2 按键状态
 * @param 无
 * @return 1-按下，0-松开
 */
uint8_t KEY2_Get(void);
/**
 * @brief 读取 KEY3 按键状态
 * @param 无
 * @return 1-按下，0-松开
 */
uint8_t KEY3_Get(void);
/**
 * @brief 读取 KEY4 按键状态
 * @param 无
 * @return 1-按下，0-松开
 */
uint8_t KEY4_Get(void);

#endif
