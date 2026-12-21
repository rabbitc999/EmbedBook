#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "LCD.h"
#include "LED.h"
#include "Key.h"
#include "Timer.h"
#include "Serial.h"
#include "tasks.h"

Task_H *TCB_LED1, *TCB_LED2;

enum {
    LED1_STATE_ON1,
    LED1_STATE_OFF1,
    LED1_STATE_ON2,
    LED1_STATE_OFF2,
};

/**
 * @brief LED1 四状态机回调：交替点亮/熄灭并给出各状态保持时间
 * @param UserState 当前用户状态字
 * @param DeltaTick 距离上次调用的节拍增量
 * @return 函数返回值（具体含义见实现）
 */
uint32_t LED_StateMachine(uint16_t UserState, uint16_t DeltaTick)
{
    switch(UserState)
    {
        case LED1_STATE_ON1:
        {
            LED1_ON();
            // 返回值高 16 位=下一状态，低 16 位=该状态持续的毫秒数
            return TASK_RETURN(LED1_STATE_OFF1, 400);
        }
        case LED1_STATE_OFF1:
        {
            LED1_OFF();
            return TASK_RETURN(LED1_STATE_ON2, 200);
        }
        case LED1_STATE_ON2:
        {
            LED1_ON();
            // 800ms 长亮，与其他相位形成节奏差异
            return TASK_RETURN(LED1_STATE_OFF2, 800);
        }
        case LED1_STATE_OFF2:
        {
            LED1_OFF();
            return TASK_RETURN(LED1_STATE_ON1, 100);
        }
        default:
        {
            return LED1_STATE_ON1;
        }
    }
}

/**
 * @brief LED2 回调：翻转 LED2 并采用默认周期
 * @param UserState 当前用户状态字
 * @param DeltaTick 距离上次调用的节拍增量
 * @return 函数返回值（具体含义见实现）
 */
uint32_t LED2_Task(uint16_t UserState, uint16_t DeltaTick)
{
    LED2_Turn();
    return 0;
}

/**
 * @brief KEY1 回调：检测下降沿后禁用 LED1 任务
 * @param UserState 当前用户状态字
 * @param DeltaTick 距离上次调用的节拍增量
 * @return 函数返回值（具体含义见实现）
 */
uint32_t Key1_Task(uint16_t UserState, uint16_t DeltaTick)
{
    uint16_t CurrentState = KEY1_Get();
    if (CurrentState == 0 && UserState != 0)
    {
        // 暂停 LED1：保留控制块，可再次启用
        Task_Disable(TCB_LED1);
    }
    return CurrentState;
}

/**
 * @brief KEY2 回调：检测下降沿后重新启用 LED1 任务
 * @param UserState 当前用户状态字
 * @param DeltaTick 距离上次调用的节拍增量
 * @return 函数返回值（具体含义见实现）
 */
uint32_t Key2_Task(uint16_t UserState, uint16_t DeltaTick)
{
    uint16_t CurrentState = KEY2_Get();
    if (CurrentState == 0 && UserState != 0)
    {
        // 重新启用已被 KEY1 暂停的 LED1 任务
        Task_Enable(TCB_LED1);
    }
    return CurrentState;
}

/**
 * @brief KEY3 回调：检测下降沿后删除 LED1 任务
 * @param UserState 当前用户状态字
 * @param DeltaTick 距离上次调用的节拍增量
 * @return 函数返回值（具体含义见实现）
 */
uint32_t Key3_Task(uint16_t UserState, uint16_t DeltaTick)
{
    uint16_t CurrentState = KEY3_Get();
    if (CurrentState == 0 && UserState != 0)
    {
        // 彻底释放控制块，与"暂停"相比不可再恢复
        Task_Delete(TCB_LED1);
    }
    return CurrentState;
}

/**
 * @brief KEY4 回调：检测下降沿后触发 LED2 单次任务
 * @param UserState 当前用户状态字
 * @param DeltaTick 距离上次调用的节拍增量
 * @return 函数返回值（具体含义见实现）
 */
uint32_t Key4_Task(uint16_t UserState, uint16_t DeltaTick)
{
    uint16_t CurrentState = KEY4_Get();
    if (CurrentState == 0 && UserState != 0)
    {
        // 单次执行：执行完自动回到禁用态
        Task_RunOnce(TCB_LED2);
    }
    return CurrentState;
}

/**
 * @brief 主函数：初始化外设与任务调度器，随后进入主循环
 * @return 函数返回值（具体含义见实现）
 */
int main(void)
{
    LED_Init();
    LCD_Init();
    KEY_Init();
    Timer_Init();
    Task_Init();
    
    // 保存控制块以便后续启停/删除
    TCB_LED1 = Task_Add(LED_StateMachine, 100);
    TCB_LED2 = Task_Add(LED2_Task, 500);
    // 按键任务周期较短，保证及时的边沿检测
    Task_Add(Key1_Task, 20);
    Task_Add(Key2_Task, 20);
    Task_Add(Key3_Task, 20);
    Task_Add(Key4_Task, 20);
    
    // LED2 平时不运行，仅由按键触发单次执行
    Task_Disable(TCB_LED2);
    
	while (1)
	{
        Task_Loop();
	}
}

/**
 * @brief TIM6 更新中断服务程序：驱动系统节拍并清除中断标志
 * @return 无返回值（void）
 */
void TIM6_IRQHandler(void) // 1ms
{
	if (TIM_GetITStatus(TIM6, TIM_IT_Update) == SET)
	{
        // 1ms 更新各任务计数，就绪标志在主循环中消费
        Task_Tick();
		// 清更新标志，防止中断持续重入
		TIM_ClearITPendingBit(TIM6, TIM_IT_Update);
	}
}
