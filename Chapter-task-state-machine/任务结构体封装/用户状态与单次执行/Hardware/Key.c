#include "stm32f10x.h" // 包含STM32F10x系列微控制器的设备头文件
#include "key.h"

KeyCtrl_T KeyArrayCtrls[KEY_NUMBER];

// 按键初始化
/**
 * @brief 初始化按键 GPIO 及各按键控制块状态
 * @return 无返回值（void）
 */
void Key_Init(void)
{
    /* 开启时钟 */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ENABLE); // 开启GPIOD的时钟

    /* GPIO初始化 */
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; // 将引脚初始化为上拉输入
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOD, &GPIO_InitStructure);
    
    // 为每个逻辑按键绑定实际读电平的回调，状态机与硬件解耦
    KeyArrayCtrls[KEY_ENTER].GetVoltage = KEY1_Get;
    KeyArrayCtrls[KEY_MODE].GetVoltage = KEY2_Get;
    KeyArrayCtrls[KEY_UP].GetVoltage = KEY3_Get;
    KeyArrayCtrls[KEY_DOWN].GetVoltage = KEY4_Get;
    
    for (uint8_t i = 0; i < KEY_NUMBER; i++)
    {
        KeyArrayCtrls[i].State = KEY_STATE_WAIT;
        KeyArrayCtrls[i].Event = KEY_EV_NONE;
        KeyArrayCtrls[i].CurrentVoltage = KeyArrayCtrls[i].LastVoltage = KEY_VOL_RELEASED;
        KeyArrayCtrls[i].DoubleEnable = KeyArrayCtrls[i].RepeatEnable = 1;
        KeyArrayCtrls[i].DounceTime = KeyArrayCtrls[i].DeltaTime = 0;
    }
}

// 1ms调用一次
/**
 * @brief 按键状态机节拍：消抖、状态迁移与事件置位（1ms 调用）
 * @return 无返回值（void）
 */
void Key_Tick(void)
{
    for (uint8_t i = 0; i < KEY_NUMBER; i++)
    {
        KeyArrayCtrls[i].DeltaTime++;
        KeyArrayCtrls[i].DounceTime++;
        
        // 每 50ms 才采样一次，跳过机械抖动的不稳定期
        if (KeyArrayCtrls[i].DounceTime >= KEY_DOUNCE_TIME)
        {
            KeyArrayCtrls[i].LastVoltage = KeyArrayCtrls[i].CurrentVoltage;
            KeyArrayCtrls[i].CurrentVoltage = KeyArrayCtrls[i].GetVoltage();
            KeyArrayCtrls[i].DounceTime = 0;
        }
        
        switch(KeyArrayCtrls[i].State)
        {
        case KEY_STATE_WAIT:
        {
            if (KeyArrayCtrls[i].LastVoltage == KEY_VOL_RELEASED
                 && KeyArrayCtrls[i].CurrentVoltage == KEY_VOL_PRESSED)
            {
                KeyArrayCtrls[i].LastVoltage = KEY_VOL_PRESSED;
                KeyArrayCtrls[i].State = KEY_STATE_CLICK;
                KeyArrayCtrls[i].Event |= KEY_EV_CLICK;
                KeyArrayCtrls[i].DeltaTime = 0;
            }
            break;
        }
        case KEY_STATE_CLICK:
        {
            if (KeyArrayCtrls[i].CurrentVoltage == KEY_VOL_PRESSED 
                && KeyArrayCtrls[i].DeltaTime >= KEY_LONG_PRESS_TIME)
            {
                KeyArrayCtrls[i].State = KEY_STATE_LONG_PRESS;
                KeyArrayCtrls[i].Event |= KEY_EV_LONG_PRESS;
                KeyArrayCtrls[i].DeltaTime = 0;
                break;
            }
            
            if (KeyArrayCtrls[i].CurrentVoltage == KEY_VOL_RELEASED
                && KeyArrayCtrls[i].DoubleEnable != 0)
            {
                KeyArrayCtrls[i].State = KEY_STATE_DOUBLE_CLICK;
                KeyArrayCtrls[i].DeltaTime = 0;
                break;
            }
            if (KeyArrayCtrls[i].CurrentVoltage == KEY_VOL_RELEASED
                && KeyArrayCtrls[i].DoubleEnable == 0)
            {
                KeyArrayCtrls[i].State = KEY_STATE_WAIT;
                break;
            }
            break;
        }
        case KEY_STATE_LONG_PRESS:
        {
            if (KeyArrayCtrls[i].CurrentVoltage == KEY_VOL_PRESSED 
                && KeyArrayCtrls[i].DeltaTime >= KEY_REPEAT_TIME
                && KeyArrayCtrls[i].RepeatEnable != 0)
            {
                KeyArrayCtrls[i].State = KEY_STATE_LONG_PRESS;
                KeyArrayCtrls[i].Event |= KEY_EV_REPEAT;
                KeyArrayCtrls[i].DeltaTime = 0;
                break;
            }
            if (KeyArrayCtrls[i].CurrentVoltage == KEY_VOL_RELEASED)
            {
                KeyArrayCtrls[i].State = KEY_STATE_WAIT;
                break;
            }
            break;
        }
        case KEY_STATE_DOUBLE_CLICK:
        {
            if (KeyArrayCtrls[i].CurrentVoltage == KEY_VOL_PRESSED 
                && KeyArrayCtrls[i].DeltaTime <= KEY_DOUBLE_TICK_TIME)
            {
                KeyArrayCtrls[i].State = KEY_STATE_WAIT;
                // 双击必然包含一次单击，两个事件位同时置起
                KeyArrayCtrls[i].Event |= KEY_EV_DOUBLE_CLICK;
                KeyArrayCtrls[i].Event |= KEY_EV_CLICK;
                break;
            }
            if (KeyArrayCtrls[i].CurrentVoltage == KEY_VOL_RELEASED 
                && KeyArrayCtrls[i].DeltaTime >= KEY_DOUBLE_TICK_TIME)
            {
                KeyArrayCtrls[i].State = KEY_STATE_WAIT;
                break;
            }
            break;
        }
        default:
        {
            KeyArrayCtrls[i].State = KEY_STATE_WAIT;
        }
        }
    }
}

/**
 * @brief 查询并清除长按事件标志
 * @param CurrentKey 按键编号
 * @return 函数返回值（具体含义见实现）
 */
uint8_t Key_IsLongPressed(KeyEnum_T CurrentKey)
{
    uint8_t Result = 0;
    if ((KeyArrayCtrls[CurrentKey].Event & KEY_EV_LONG_PRESS) == KEY_EV_LONG_PRESS) 
    {
        KeyArrayCtrls[CurrentKey].Event &= ~(KEY_EV_LONG_PRESS | KEY_EV_CLICK);
        Result = 1;
    }
    return Result;
}
/**
 * @brief 查询并清除双击事件标志
 * @param CurrentKey 按键编号
 * @return 函数返回值（具体含义见实现）
 */
uint8_t Key_IsDoubleClicked(KeyEnum_T CurrentKey)
{
    uint8_t Result = 0;
    if ((KeyArrayCtrls[CurrentKey].Event & KEY_EV_DOUBLE_CLICK) == KEY_EV_DOUBLE_CLICK) 
    {
        KeyArrayCtrls[CurrentKey].Event &= ~(KEY_EV_DOUBLE_CLICK | KEY_EV_CLICK);
        Result = 1;
    }
    return Result;
}

/**
 * @brief 查询并清除连发事件标志
 * @param CurrentKey 按键编号
 * @return 函数返回值（具体含义见实现）
 */
uint8_t Key_IsRepeated(KeyEnum_T CurrentKey)
{
    uint8_t Result = 0;
    if ((KeyArrayCtrls[CurrentKey].Event & KEY_EV_REPEAT) == KEY_EV_REPEAT) 
    {
        KeyArrayCtrls[CurrentKey].Event &= ~(KEY_EV_REPEAT | KEY_EV_CLICK);
        Result = 1;
    }
    return Result;
}

/**
 * @brief 查询并清除单击事件标志
 * @param CurrentKey 按键编号
 * @return 函数返回值（具体含义见实现）
 */
uint8_t Key_IsClicked(KeyEnum_T CurrentKey)
{
    uint8_t Result = 0;
    if ((KeyArrayCtrls[CurrentKey].Event & KEY_EV_CLICK) == KEY_EV_CLICK) 
    {
        KeyArrayCtrls[CurrentKey].Event &= ~(KEY_EV_CLICK);
        Result = 1;
    }
    return Result;
}

/**
 * @brief 查询是否有任意按键动作并整块清除事件
 * @param CurrentKey 按键编号
 * @return 函数返回值（具体含义见实现）
 */
uint8_t Key_IsAction(KeyEnum_T CurrentKey)
{
    uint8_t Result = 0;
    if (KeyArrayCtrls[CurrentKey].Event != KEY_EV_NONE) 
    {
        KeyArrayCtrls[CurrentKey].Event = KEY_EV_NONE;
        Result = 1;
    }
    return Result;
}

/**
 * @brief 查询指定按键是否产生了指定事件（读后不清除）
 * @param CurrentKey 按键编号
 * @param event 事件标志组合
 * @return 函数返回值（具体含义见实现）
 */
uint8_t Key_HasEvent(KeyEnum_T CurrentKey, KeyEvent_T event)
{
    if ((KeyArrayCtrls[CurrentKey].Event & event) == event) 
    {
        return 1;
    }
    return 0;
}

/**
 * @brief 清除指定按键的全部事件标志
 * @param CurrentKey 按键编号
 * @return 无返回值（void）
 */
void Key_ClearEvent(KeyEnum_T CurrentKey)
{
    KeyArrayCtrls[CurrentKey].Event = KEY_EV_NONE;
}

/**
 * @brief 清除所有按键的事件标志
 * @return 无返回值（void）
 */
void Key_ClearAll(void)
{
    for (uint8_t i = 0; i < KEY_NUMBER; i++)
    {
        KeyArrayCtrls[i].Event = KEY_EV_NONE;
    }
}

/**
 * @brief 手动设置指定按键的事件标志
 * @param CurrentKey 按键编号
 * @param event 事件标志组合
 * @return 无返回值（void）
 */
void Key_SetEvent(KeyEnum_T CurrentKey, KeyEvent_T event)
{
    KeyArrayCtrls[CurrentKey].Event = event;
}

/**
 * @brief 查询是否有任意按键产生了动作
 * @return 函数返回值（具体含义见实现）
 */
uint8_t Key_IsAnyKeyPressed(void)
{
    for (uint8_t i = 0; i < KEY_NUMBER; i++)
    {
        if (Key_IsAction((KeyEnum_T)i))
        {
            return 1;
        }
    }
    return 0;
}

/* 读取KEY1按键值 */
/**
 * @brief 读取 KEY1 引脚电平（按下返回 1）
 * @return 函数返回值（具体含义见实现）
 */
KeyVoltage_T KEY1_Get(void)
{
    /* 检测按键是否按下 */
    if (GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_0) == 0)
    {
        return KEY_VOL_PRESSED;
    }
    return KEY_VOL_RELEASED;
}

/* 读取KEY2按键值 */
/**
 * @brief 读取 KEY2 引脚电平（按下返回 1）
 * @return 函数返回值（具体含义见实现）
 */
KeyVoltage_T KEY2_Get(void)
{
    /* 检测按键是否按下 */
    if (GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_1) == 0)
    {
        return KEY_VOL_PRESSED;
    }
    return KEY_VOL_RELEASED;
}

/* 读取KEY3按键值 */
/**
 * @brief 读取 KEY3 引脚电平（按下返回 1）
 * @return 函数返回值（具体含义见实现）
 */
KeyVoltage_T KEY3_Get(void)
{
    /* 检测按键是否按下 */
    if (GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_2) == 0)
    {
        return KEY_VOL_PRESSED;
    }
    return KEY_VOL_RELEASED;
}

/* 读取KEY4按键值 */
/**
 * @brief 读取 KEY4 引脚电平（按下返回 1）
 * @return 函数返回值（具体含义见实现）
 */
KeyVoltage_T KEY4_Get(void)
{
    /* 检测按键是否按下 */
    if (GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_3) == 0)
    {
        return KEY_VOL_PRESSED;
    }
    return KEY_VOL_RELEASED;
}
