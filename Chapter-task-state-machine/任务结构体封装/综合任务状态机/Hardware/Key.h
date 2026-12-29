#ifndef __KEY_H
#define __KEY_H

#include "stm32f10x.h"  // 包含STM32F10x系列微控制器的头文件

// 以下计数阈值按 20ms 一拍换算
// 20ms ×400 = 8s，超过此值判定为长按
#define KEY_LONG_COUNTER    400
// 长按后每 50 拍（1s）产生一次连发事件
#define KEY_REPEAT_COUNTER  50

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

// 状态
typedef enum tagKeyState_T
{
    KEY_STATE_IDLE,   // 松开状态
    KEY_STATE_PRESS,  // 按下
    KEY_STATE_LONG,   // 长按
} KeyState_T;

// 标志
typedef struct tagKeyEvent_T
{
    uint8_t Click : 1;
    uint8_t Long : 1;
    uint8_t Repeat : 1;
} KeyEvent_T;

// 控制结构体
typedef struct tagKeyCtrl_T {
    KeyState_T State;
    uint8_t (*GetToggle)(void);
    uint16_t Count;
    uint8_t LastToggle;
    uint8_t CurrentToggle;
    KeyEvent_T Event;
} KeyCtrl_T;

// 按键类型
typedef enum tagKey_T
{
    KEY1,
    KEY2,
    KEY3,
    KEY4,
    KEY_COUNT
} Key_T;

/**
 * @brief 按键状态机：20ms 周期检测按下/长按/连发并产生事件
 * @return 无返回值（void）
 */
void Key_StateUpdate(void);
/**
 * @brief 读取并清除单击事件
 * @param key 按键编号
 * @return 函数返回值（具体含义见实现）
 */
uint8_t Key_GetClickEvent(Key_T key);
/**
 * @brief 读取并清除长按事件
 * @param key 按键编号
 * @return 函数返回值（具体含义见实现）
 */
uint8_t Key_GetLongEvent(Key_T key);
/**
 * @brief 读取并清除连发事件
 * @param key 按键编号
 * @return 函数返回值（具体含义见实现）
 */
uint8_t Key_GetRepeatEvent(Key_T key);

#endif
