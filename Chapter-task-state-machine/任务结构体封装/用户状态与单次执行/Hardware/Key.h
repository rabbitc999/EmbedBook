#ifndef __KEY_H
#define __KEY_H

#include "stm32f10x.h"  // 包含STM32F10x系列微控制器的头文件

// 以下时间常数以 1ms 节拍为单位
// 1ms 一拍，累计 1000 拍（1s）判定为长按
#define KEY_LONG_PRESS_TIME  1000
// 双击判定的最大间隔窗口（1.5s）
#define KEY_DOUBLE_TICK_TIME 1500
// 长按后每 200 拍（200ms）产生一次连发
#define KEY_REPEAT_TIME      200
// 消抖采样间隔（50ms），每隔此时间才读取一次电平
#define KEY_DOUNCE_TIME      50

// 实体按键结构体
typedef enum tagKeyEnum_T
{
    KEY_MODE,
    KEY_ENTER,
    KEY_UP,
    KEY_DOWN,
    KEY_NUMBER
} KeyEnum_T;

// 按键事件标志
typedef enum tagKeyEvent_T
{
    KEY_EV_NONE = 0,             // 无事件
    KEY_EV_CLICK = 0x01,         // 单击
    KEY_EV_DOUBLE_CLICK = 0x02,  // 双击
    KEY_EV_LONG_PRESS = 0x04,    // 长按
    KEY_EV_REPEAT = 0x08         // 重复触发
} KeyEvent_T;

// 按键电平枚举
typedef enum tagKeyVoltage_T
{
    KEY_VOL_RELEASED,  // 按键释放
    KEY_VOL_PRESSED    // 按键按下
} KeyVoltage_T;

// 按键状态枚举
typedef enum tagKeyState_T
{
    KEY_STATE_WAIT,          // 等待状态
    KEY_STATE_CLICK,         // 按下状态
    KEY_STATE_LONG_PRESS,    // 长按状态
    KEY_STATE_DOUBLE_CLICK,  // 双击状态
} KeyState_T;

// 按键控制结构体
typedef struct tagKeyCtrl_T {
    // 状态变量
    KeyState_T State;  // 状态机状态
    KeyEvent_T Event;  // 当前按键事件
    // 物理状态
    KeyVoltage_T CurrentVoltage;
    KeyVoltage_T LastVoltage;
    // 回调函数
    KeyVoltage_T (*GetVoltage)(void);
    // 附加功能
    uint8_t RepeatEnable;
    uint8_t DoubleEnable;
    // 记录的时间
    uint32_t DeltaTime;
    uint32_t DounceTime;
} KeyCtrl_T;

/**
 * @brief 初始化按键 GPIO 及各按键控制块状态
 * @return 无返回值（void）
 */
void Key_Init(void);
/**
 * @brief 按键状态机节拍：消抖、状态迁移与事件置位（1ms 调用）
 * @return 无返回值（void）
 */
void Key_Tick(void);
/**
 * @brief 查询并清除长按事件标志
 * @param CurrentKey 按键编号
 * @return 函数返回值（具体含义见实现）
 */
uint8_t Key_IsLongPressed(KeyEnum_T CurrentKey);
/**
 * @brief 查询并清除双击事件标志
 * @param CurrentKey 按键编号
 * @return 函数返回值（具体含义见实现）
 */
uint8_t Key_IsDoubleClicked(KeyEnum_T CurrentKey);
/**
 * @brief 查询并清除连发事件标志
 * @param CurrentKey 按键编号
 * @return 函数返回值（具体含义见实现）
 */
uint8_t Key_IsRepeated(KeyEnum_T CurrentKey);
/**
 * @brief 查询并清除单击事件标志
 * @param CurrentKey 按键编号
 * @return 函数返回值（具体含义见实现）
 */
uint8_t Key_IsClicked(KeyEnum_T CurrentKey);
/**
 * @brief 查询是否有任意按键动作并整块清除事件
 * @param CurrentKey 按键编号
 * @return 函数返回值（具体含义见实现）
 */
uint8_t Key_IsAction(KeyEnum_T CurrentKey);
/**
 * @brief 查询指定按键是否产生了指定事件（读后不清除）
 * @param CurrentKey 按键编号
 * @param event 事件标志组合
 * @return 函数返回值（具体含义见实现）
 */
uint8_t Key_HasEvent(KeyEnum_T CurrentKey, KeyEvent_T event);
/**
 * @brief 清除指定按键的全部事件标志
 * @param CurrentKey 按键编号
 * @return 无返回值（void）
 */
void Key_ClearEvent(KeyEnum_T CurrentKey);
/**
 * @brief 清除所有按键的事件标志
 * @return 无返回值（void）
 */
void Key_ClearAll(void);
/**
 * @brief 手动设置指定按键的事件标志
 * @param CurrentKey 按键编号
 * @param event 事件标志组合
 * @return 无返回值（void）
 */
void Key_SetEvent(KeyEnum_T CurrentKey, KeyEvent_T event);
/**
 * @brief 查询是否有任意按键产生了动作
 * @return 函数返回值（具体含义见实现）
 */
uint8_t Key_IsAnyKeyPressed(void);

/**
 * @brief 读取 KEY1 引脚电平（按下返回 1）
 * @return 函数返回值（具体含义见实现）
 */
KeyVoltage_T KEY1_Get(void);
/**
 * @brief 读取 KEY2 引脚电平（按下返回 1）
 * @return 函数返回值（具体含义见实现）
 */
KeyVoltage_T KEY2_Get(void);
/**
 * @brief 读取 KEY3 引脚电平（按下返回 1）
 * @return 函数返回值（具体含义见实现）
 */
KeyVoltage_T KEY3_Get(void);
/**
 * @brief 读取 KEY4 引脚电平（按下返回 1）
 * @return 函数返回值（具体含义见实现）
 */
KeyVoltage_T KEY4_Get(void);

#endif
