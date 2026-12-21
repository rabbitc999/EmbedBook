#include "stm32f10x.h" // 包含STM32F10x系列微控制器的头文件

// LED初始化
/**
 * @brief 初始化 LED：使能 GPIOD 时钟，把 PD14、PD15 配置为推挽输出并默认输出高电平(熄灭)
 * @param 无
 * @return 无返回值
 */
void LED_Init(void)
{
    // 1. 开启GPIO时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ENABLE); // 开启GPIOD的时钟

    // 2. 配置GPIO引脚
    GPIO_InitTypeDef GPIO_InitStructure;                     // 定义GPIO初始化结构体
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;         // 设置为推挽输出模式
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_15;               // 选择PD14和PD15引脚
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;        // 设置GPIO速度为50MHz
    GPIO_Init(GPIOD, &GPIO_InitStructure);                   // 应用上述配置初始化GPIOD的PD14和PD15引脚
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_14;               // 选择PD14和PD15引脚
    GPIO_Init(GPIOD, &GPIO_InitStructure);                   // 应用上述配置初始化GPIOD的PD14和PD15引脚

    // 3. 设置GPIO引脚的默认电平
    GPIO_SetBits(GPIOD, GPIO_Pin_14 | GPIO_Pin_15); // 将PD14和PD15引脚设置为高电平（默认关闭LED）
}

// LED1开启
/**
 * @brief 点亮 LED1(PD14 输出低电平)
 * @param 无
 * @return 无返回值
 */
void LED1_ON(void)
{
    GPIO_ResetBits(GPIOD, GPIO_Pin_14); // 将PD14引脚设置为低电平，点亮LED1
}

// LED1关闭
/**
 * @brief 熄灭 LED1(PD14 输出高电平)
 * @param 无
 * @return 无返回值
 */
void LED1_OFF(void)
{
    GPIO_SetBits(GPIOD, GPIO_Pin_14); // 将PD14引脚设置为高电平，关闭LED1
}

// LED1翻转
/**
 * @brief 翻转 LED1 电平状态(读当前输出再取反)
 * @param 无
 * @return 无返回值
 */
void LED1_Turn(void)
{
    // 读取当前输出电平再取反，实现无需额外状态变量的翻转
    if (GPIO_ReadOutputDataBit(GPIOD, GPIO_Pin_14) == 0) // 检查PD14引脚的输出状态是否为低电平
    {
        GPIO_SetBits(GPIOD, GPIO_Pin_14); // 如果当前为低电平，则设置为高电平
    }
    else // 如果当前为高电平
    {
        GPIO_ResetBits(GPIOD, GPIO_Pin_14); // 则设置为低电平
    }
}

// LED2开启
/**
 * @brief 点亮 LED2(PD15 输出低电平)
 * @param 无
 * @return 无返回值
 */
void LED2_ON(void)
{
    GPIO_ResetBits(GPIOD, GPIO_Pin_15); // 将PD15引脚设置为低电平，点亮LED2
}

// LED2关闭
/**
 * @brief 熄灭 LED2(将对应引脚输出高电平)
 * @param 无
 * @return 无返回值
 */
void LED2_OFF(void)
{
    GPIO_SetBits(GPIOB, GPIO_Pin_15); // 将PD15引脚设置为高电平，关闭LED2
}

// LED2翻转
/**
 * @brief 翻转 LED2 电平状态(读当前输出再取反)
 * @param 无
 * @return 无返回值
 */
void LED2_Turn(void)
{
    if (GPIO_ReadOutputDataBit(GPIOD, GPIO_Pin_15) == 0) // 检查PD15引脚的输出状态是否为低电平
    {
        GPIO_SetBits(GPIOD, GPIO_Pin_15); // 如果当前为低电平，则设置为高电平
    }
    else // 如果当前为高电平
    {
        GPIO_ResetBits(GPIOD, GPIO_Pin_15); // 则设置为低电平
    }
}
