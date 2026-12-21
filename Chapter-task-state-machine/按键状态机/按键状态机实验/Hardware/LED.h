#ifndef __LED_H
#define __LED_H

#include "stm32f10x.h"  // 包含STM32F10x系列微控制器的头文件

/**
 * @brief 初始化 LED 引脚
 * @param 无
 * @return 无返回值
 */
void LED_Init(void);
/**
 * @brief 点亮 LED1
 * @param 无
 * @return 无返回值
 */
void LED1_ON(void);
/**
 * @brief 熄灭 LED1
 * @param 无
 * @return 无返回值
 */
void LED1_OFF(void);
/**
 * @brief 翻转 LED1
 * @param 无
 * @return 无返回值
 */
void LED1_Turn(void);
/**
 * @brief 点亮 LED2
 * @param 无
 * @return 无返回值
 */
void LED2_ON(void);
/**
 * @brief 熄灭 LED2
 * @param 无
 * @return 无返回值
 */
void LED2_OFF(void);
/**
 * @brief 翻转 LED2
 * @param 无
 * @return 无返回值
 */
void LED2_Turn(void);

#endif
