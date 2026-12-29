#ifndef __KEY_H
#define __KEY_H

#include "stm32f10x.h"  // 包含STM32F10x系列微控制器的头文件

/**
 * @brief 时间阈值(单位 ms)：由 1ms 的 Key_Tick 累加计数判定
 */
#define KEY_LONG_PRESS_TIME  1000
#define KEY_DOUBLE_TICK_TIME 1500
#define KEY_REPEAT_TIME      200
#define KEY_DOUNCE_TIME      50

// 实体按键结构体
/**
 * @brief 实体按键编号枚举
 */
typedef enum tagKeyEnum_T
{
    KEY_MODE,
    KEY_ENTER,
    KEY_UP,
    KEY_DOWN,
    KEY_NUMBER
} KeyEnum_T;

// 按键事件标志
/**
 * @brief 按键事件标志枚举(可按位组合)
 */
typedef enum tagKeyEvent_T
{
    KEY_EV_NONE = 0,             // 无事件
    KEY_EV_CLICK = 0x01,         // 单击
    KEY_EV_DOUBLE_CLICK = 0x02,  // 双击
    KEY_EV_LONG_PRESS = 0x04,    // 长按
    KEY_EV_REPEAT = 0x08         // 重复触发
} KeyEvent_T;

// 按键电平枚举
/**
 * @brief 按键电平枚举
 */
typedef enum tagKeyVoltage_T
{
    KEY_VOL_RELEASED,  // 按键释放
    KEY_VOL_PRESSED    // 按键按下
} KeyVoltage_T;

// 按键状态枚举
/**
 * @brief 按键状态机状态枚举
 */
typedef enum tagKeyState_T
{
    KEY_STATE_WAIT,          // 等待状态
    KEY_STATE_CLICK,         // 按下状态
    KEY_STATE_LONG_PRESS,    // 长按状态
    KEY_STATE_DOUBLE_CLICK,  // 双击状态
} KeyState_T;

// 按键控制结构体
/**
 * @brief 单个按键控制块：状态、事件、电平、读取回调与计时参数
 */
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
 * @brief 初始化按键
 * @param 无
 * @return 无返回值
 */
void Key_Init(void);
/**
 * @brief 按键状态机节拍(每 1ms 调用)
 * @param 无
 * @return 无返回值
 */
void Key_Tick(void);
/**
 * @brief 查询并消费长按事件
 * @param CurrentKey 按键编号
 * @return 1-有，0-无
 */
uint8_t Key_IsLongPressed(KeyEnum_T CurrentKey);
/**
 * @brief 查询并消费双击事件
 * @param CurrentKey 按键编号
 * @return 1-有，0-无
 */
uint8_t Key_IsDoubleClicked(KeyEnum_T CurrentKey);
/**
 * @brief 查询并消费连发事件
 * @param CurrentKey 按键编号
 * @return 1-有，0-无
 */
uint8_t Key_IsRepeated(KeyEnum_T CurrentKey);
/**
 * @brief 查询并消费单击事件
 * @param CurrentKey 按键编号
 * @return 1-有，0-无
 */
uint8_t Key_IsClicked(KeyEnum_T CurrentKey);
/**
 * @brief 查询任意事件并清空事件标志
 * @param CurrentKey 按键编号
 * @return 1-有，0-无
 */
uint8_t Key_IsAction(KeyEnum_T CurrentKey);
/**
 * @brief 判断指定事件是否发生
 * @param CurrentKey 按键编号
 * @param event 事件掩码
 * @return 1-发生，0-未发生
 */
uint8_t Key_HasEvent(KeyEnum_T CurrentKey, KeyEvent_T event);
/**
 * @brief 清除指定按键事件标志
 * @param CurrentKey 按键编号
 * @return 无返回值
 */
void Key_ClearEvent(KeyEnum_T CurrentKey);
/**
 * @brief 清除所有按键事件标志
 * @param 无
 * @return 无返回值
 */
void Key_ClearAll(void);
/**
 * @brief 设置指定按键事件标志
 * @param CurrentKey 按键编号
 * @param event 事件掩码
 * @return 无返回值
 */
void Key_SetEvent(KeyEnum_T CurrentKey, KeyEvent_T event);
/**
 * @brief 查询是否有按键产生事件
 * @param 无
 * @return 1-有，0-无
 */
uint8_t Key_IsAnyKeyPressed(void);

/**
 * @brief 读取 KEY1 的电平
 * @param 无
 * @return PRESSED-按下，RELEASED-松开
 */
KeyVoltage_T KEY1_Get(void);
/**
 * @brief 读取 KEY2 的电平
 * @param 无
 * @return PRESSED-按下，RELEASED-松开
 */
KeyVoltage_T KEY2_Get(void);
/**
 * @brief 读取 KEY3 的电平
 * @param 无
 * @return PRESSED-按下，RELEASED-松开
 */
KeyVoltage_T KEY3_Get(void);
/**
 * @brief 读取 KEY4 的电平
 * @param 无
 * @return PRESSED-按下，RELEASED-松开
 */
KeyVoltage_T KEY4_Get(void);

#endif
