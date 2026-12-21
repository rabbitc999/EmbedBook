#ifndef __KEY_H
#define __KEY_H

#include "stm32f10x.h"  // 包含STM32F10x系列微控制器的头文件

// 长按判定阈值：20ms 节拍下约为 8s（400*20ms）
#define KEY_LONG_COUNTER    400
// 连发间隔：20ms 节拍下约为 1s（50*20ms）
#define KEY_REPEAT_COUNTER  50

/**
 * @brief 初始化四个按键引脚为上拉输入
 * @param 无
 * @return 无返回值
 */
void KEY_Init(void);
/**
 * @brief 读取 KEY1 原始电平
 * @param 无
 * @return 1=按下，0=松开
 */
uint8_t KEY1_Get(void);
/**
 * @brief 读取 KEY2 原始电平
 * @param 无
 * @return 1=按下，0=松开
 */
uint8_t KEY2_Get(void);
/**
 * @brief 读取 KEY3 原始电平
 * @param 无
 * @return 1=按下，0=松开
 */
uint8_t KEY3_Get(void);
/**
 * @brief 读取 KEY4 原始电平
 * @param 无
 * @return 1=按下，0=松开
 */
uint8_t KEY4_Get(void);

// 状态
/**
 * @brief 按键状态枚举：松开 / 按下 / 长按
 */
typedef enum tagKeyState_T
{
    KEY_STATE_IDLE,   // 松开状态
    KEY_STATE_PRESS,  // 按下
    KEY_STATE_LONG,   // 长按
} KeyState_T;

// 标志
/**
 * @brief 按键事件位域：每种事件各占 1 位，读取后由软件清零
 */
typedef struct tagKeyEvent_T
{
    uint8_t Click : 1;
    uint8_t Long : 1;
    uint8_t Repeat : 1;
} KeyEvent_T;

// 控制结构体
/**
 * @brief 按键控制块：保存状态机状态、采样值与事件集合
 */
typedef struct tagKeyCtrl_T {
    KeyState_T State;
    uint8_t (*GetToggle)(void);
    uint16_t Count;
    uint8_t LastToggle;
    uint8_t CurrentToggle;
    KeyEvent_T Event;
} KeyCtrl_T;

// 按键类型
/**
 * @brief 按键编号枚举，KEY_COUNT 同时作为数组长度
 */
typedef enum tagKey_T
{
    KEY1,
    KEY2,
    KEY3,
    KEY4,
    KEY_COUNT
} Key_T;

/**
 * @brief 按键状态机更新，建议每 20ms 调用一次
 * @param 无
 * @return 无返回值
 */
void Key_StateUpdate(void);
/**
 * @brief 读取并清除单击事件
 * @param key 按键编号
 * @return 1=发生单击，0=无事件
 */
uint8_t Key_GetClickEvent(Key_T key);
/**
 * @brief 读取并清除长按事件
 * @param key 按键编号
 * @return 1=发生长按，0=无事件
 */
uint8_t Key_GetLongEvent(Key_T key);
/**
 * @brief 读取并清除连发事件
 * @param key 按键编号
 * @return 1=发生连发，0=无事件
 */
uint8_t Key_GetRepeatEvent(Key_T key);

#endif
