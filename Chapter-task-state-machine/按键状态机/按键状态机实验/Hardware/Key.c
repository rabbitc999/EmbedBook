#include "stm32f10x.h" // 包含STM32F10x系列微控制器的设备头文件
#include "key.h"

KeyCtrl_T KeyArrayCtrls[KEY_NUMBER];

// 按键初始化
/**
 * @brief 初始化按键：配置 GPIOD 上拉输入，绑定各键读取函数并复位状态机参数
 * @param 无
 * @return 无返回值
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
    
    // 把四个逻辑按键分别绑定到对应的物理电平读取函数
    KeyArrayCtrls[KEY_ENTER].GetVoltage = KEY1_Get;
    KeyArrayCtrls[KEY_MODE].GetVoltage = KEY2_Get;
    KeyArrayCtrls[KEY_UP].GetVoltage = KEY3_Get;
    KeyArrayCtrls[KEY_DOWN].GetVoltage = KEY4_Get;
    
    for (uint8_t i = 0; i < KEY_NUMBER; i++)
    {
        KeyArrayCtrls[i].State = KEY_STATE_WAIT;
        KeyArrayCtrls[i].Event = KEY_EV_NONE;
        // 逐个复位控制块：状态、事件、电平历史与计时器，保证上电后状态确定
        KeyArrayCtrls[i].CurrentVoltage = KeyArrayCtrls[i].LastVoltage = KEY_VOL_RELEASED;
        // 默认开启双击检测与长按连发
        KeyArrayCtrls[i].DoubleEnable = KeyArrayCtrls[i].RepeatEnable = 1;
        KeyArrayCtrls[i].DounceTime = KeyArrayCtrls[i].DeltaTime = 0;
    }
}

// 1ms调用一次
/**
 * @brief 按键状态机节拍：每 1ms 调用一次，完成电平消抖、状态迁移与事件置位
 * @param 无
 * @return 无返回值
 */
void Key_Tick(void)
{
    for (uint8_t i = 0; i < KEY_NUMBER; i++)
    {
        // 两个时基均按 1ms 递增：DeltaTime 计长按/双击/连发，DounceTime 用于消抖
        KeyArrayCtrls[i].DeltaTime++;
        KeyArrayCtrls[i].DounceTime++;
        
        // 消抖：每隔 KEY_DOUNCE_TIME(50ms) 才采样一次电平，滤除机械抖动毛刺
        if (KeyArrayCtrls[i].DounceTime >= KEY_DOUNCE_TIME)
        {
            // 采样窗口到达：当前电平转存为“上次电平”，再读入新电平
            KeyArrayCtrls[i].LastVoltage = KeyArrayCtrls[i].CurrentVoltage;
            KeyArrayCtrls[i].CurrentVoltage = KeyArrayCtrls[i].GetVoltage();
            KeyArrayCtrls[i].DounceTime = 0;
        }
        
        // 状态机迁移：WAIT→CLICK→(LONG_PRESS / DOUBLE_CLICK)，事件以位标志累积
        switch(KeyArrayCtrls[i].State)
        {
        case KEY_STATE_WAIT:
        {
            // WAIT：仅“上次松开且当前按下”的下降沿触发，避免长按期间重复触发
            if (KeyArrayCtrls[i].LastVoltage == KEY_VOL_RELEASED
                 && KeyArrayCtrls[i].CurrentVoltage == KEY_VOL_PRESSED)
            {
                KeyArrayCtrls[i].LastVoltage = KEY_VOL_PRESSED;
                // 首次按下：进入 CLICK 态并立即置位单击，清零计时以判定后续长按/双击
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
                // 持续按下超过 KEY_LONG_PRESS_TIME(1000ms)：判定长按并置位
                KeyArrayCtrls[i].Event |= KEY_EV_LONG_PRESS;
                KeyArrayCtrls[i].DeltaTime = 0;
                break;
            }
            
            if (KeyArrayCtrls[i].CurrentVoltage == KEY_VOL_RELEASED
                && KeyArrayCtrls[i].DoubleEnable != 0)
            {
                // 松开且允许双击：进入双击判定窗口，等待第二次按下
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
                // 长按期间每隔 KEY_REPEAT_TIME(200ms) 产生一次连发事件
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
                // 双击窗口内再次按下：确认双击，同时置位双击与单击标志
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
 * @brief 查询并消费长按事件
 * @param CurrentKey 按键编号
 * @return 1-有待处理的长按事件，0-无
 */
uint8_t Key_IsLongPressed(KeyEnum_T CurrentKey)
{
    uint8_t Result = 0;
    if ((KeyArrayCtrls[CurrentKey].Event & KEY_EV_LONG_PRESS) == KEY_EV_LONG_PRESS) 
    {
        // 读取后清除相关标志：单击与其它事件互斥，避免同一次按键被重复响应
        KeyArrayCtrls[CurrentKey].Event &= ~(KEY_EV_LONG_PRESS | KEY_EV_CLICK);
        Result = 1;
    }
    return Result;
}
/**
 * @brief 查询并消费双击事件
 * @param CurrentKey 按键编号
 * @return 1-有双击事件，0-无
 */
uint8_t Key_IsDoubleClicked(KeyEnum_T CurrentKey)
{
    uint8_t Result = 0;
    if ((KeyArrayCtrls[CurrentKey].Event & KEY_EV_DOUBLE_CLICK) == KEY_EV_DOUBLE_CLICK) 
    {
        // 读取后清除相关标志：单击与其它事件互斥，避免同一次按键被重复响应
        KeyArrayCtrls[CurrentKey].Event &= ~(KEY_EV_DOUBLE_CLICK | KEY_EV_CLICK);
        Result = 1;
    }
    return Result;
}

/**
 * @brief 查询并消费连发事件
 * @param CurrentKey 按键编号
 * @return 1-有连发事件，0-无
 */
uint8_t Key_IsRepeated(KeyEnum_T CurrentKey)
{
    uint8_t Result = 0;
    if ((KeyArrayCtrls[CurrentKey].Event & KEY_EV_REPEAT) == KEY_EV_REPEAT) 
    {
        // 读取后清除相关标志：单击与其它事件互斥，避免同一次按键被重复响应
        KeyArrayCtrls[CurrentKey].Event &= ~(KEY_EV_REPEAT | KEY_EV_CLICK);
        Result = 1;
    }
    return Result;
}

/**
 * @brief 查询并消费单击事件
 * @param CurrentKey 按键编号
 * @return 1-有单击事件，0-无
 */
uint8_t Key_IsClicked(KeyEnum_T CurrentKey)
{
    uint8_t Result = 0;
    if ((KeyArrayCtrls[CurrentKey].Event & KEY_EV_CLICK) == KEY_EV_CLICK) 
    {
        // 读取后清除相关标志：单击与其它事件互斥，避免同一次按键被重复响应
        KeyArrayCtrls[CurrentKey].Event &= ~(KEY_EV_CLICK);
        Result = 1;
    }
    return Result;
}

/**
 * @brief 查询是否有任意事件并一次性清空全部事件标志
 * @param CurrentKey 按键编号
 * @return 1-有事件，0-无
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
 * @brief 判断指定按键是否发生某类事件(不清除)
 * @param CurrentKey 按键编号
 * @param event 事件掩码
 * @return 1-发生，0-未发生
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
 * @brief 清除指定按键的所有事件标志
 * @param CurrentKey 按键编号
 * @return 无返回值
 */
void Key_ClearEvent(KeyEnum_T CurrentKey)
{
    KeyArrayCtrls[CurrentKey].Event = KEY_EV_NONE;
}

/**
 * @brief 清除所有按键的事件标志
 * @param 无
 * @return 无返回值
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
 * @param event 事件掩码
 * @return 无返回值
 */
void Key_SetEvent(KeyEnum_T CurrentKey, KeyEvent_T event)
{
    KeyArrayCtrls[CurrentKey].Event = event;
}

/**
 * @brief 查询是否有任意按键产生了事件
 * @param 无
 * @return 1-有按键动作，0-无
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
 * @brief 读取 KEY1(PD0) 的电平
 * @param 无
 * @return KEY_VOL_PRESSED-按下，KEY_VOL_RELEASED-松开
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
 * @brief 读取 KEY2(PD1) 的电平
 * @param 无
 * @return KEY_VOL_PRESSED-按下，KEY_VOL_RELEASED-松开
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
 * @brief 读取 KEY3(PD2) 的电平
 * @param 无
 * @return KEY_VOL_PRESSED-按下，KEY_VOL_RELEASED-松开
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
 * @brief 读取 KEY4(PD3) 的电平
 * @param 无
 * @return KEY_VOL_PRESSED-按下，KEY_VOL_RELEASED-松开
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
