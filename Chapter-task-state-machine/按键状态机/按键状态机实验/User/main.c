#include "stm32f10x.h"
#include "Delay.h"
#include "LCD.h"
#include "LED.h"
#include "Serial.h"
#include "Timer.h"
#include "task.h"
#include "key.h"

enum { S1, S2, S3, S4 };
// LED1 状态机的四个状态：亮-灭-亮-灭，各自保持不同时长

/**
 * @brief LED1 状态机任务（前置声明）
 * @param State 当前状态(S1~S4)
 * @param TickCount 累计节拍(未使用)
 * @return 下一状态与延时打包值
 */
uint32_t LED1_Task(uint16_t State, uint16_t TickCount);
/**
 * @brief LED2 翻转任务（前置声明）
 * @param State 当前状态(S1~S4)
 * @param TickCount 累计节拍(未使用)
 * @return 下一状态与延时打包值
 */
uint32_t LED2_Task(uint16_t State, uint16_t TickCount);

/**
 * @brief LED1 状态机任务：按 S1~S4 改变亮灭，并返回下一状态与延时
 * @param State 当前状态(S1~S4)
 * @param TickCount 本次调度累计节拍(本任务未使用)
 * @return 下一状态与延时打包值(由 TASK_RENTUN 构造)
 */
uint32_t LED1_Task(uint16_t State, uint16_t TickCount)
{
    // 状态机：执行当前状态动作，并通过返回值指定下一状态与保持时间
    switch(State)
    {
    case S1:
        {
            LED1_ON();
            return TASK_RENTUN(S2, 400); // osTaskDelay(400)
        }
    case S2:
        {
            LED1_OFF();
            return TASK_RENTUN(S3, 200); // osTaskDelay(200)
        }
    case S3:
        {
            LED1_ON();
            return TASK_RENTUN(S4, 800);
        }
    case S4:
        {
            LED1_OFF();
            return TASK_RENTUN(S1, 100);
        }
    default:
        {
            return TASK_RENTUN(S1, 100);
        }
    }
}

/**
 * @brief LED2 任务：每次被调度就翻转一次 LED2
 * @param State 当前状态(未使用)
 * @param TickCount 累计节拍(未使用)
 * @return 固定返回 0，采用默认调度周期
 */
uint32_t LED2_Task(uint16_t State, uint16_t TickCount)
{
    LED2_Turn();
    return 0;
}

/**
 * @brief 按键任务：轮询 ENTER 键的双击/长按/连发/单击事件并更新 LCD
 * @param State 当前状态(未使用)
 * @param TickCount 累计节拍(未使用)
 * @return 固定返回 0，采用默认调度周期
 */
uint32_t Key_Task(uint16_t State, uint16_t TickCount)
{
    // 事件分发：双击优先级最高，命中后额外触发 LED2 单次任务
    if (Key_IsDoubleClicked(KEY_ENTER))
    {
        LCD_ShowString(0, 0, "DOUBLE");
        Task_RunOnce(TASK_LED2);
    }
    // 长按事件
    if (Key_IsLongPressed(KEY_ENTER))
    {
        LCD_ShowString(0, 0, "LONG  ");
    }
    // 长按后的连发事件
    if (Key_IsRepeated(KEY_ENTER))
    {
        LCD_ShowString(0, 0, "REPEAT");
    }
    // 单击事件放最后：双击/长按也会置位单击，可被前面的显示覆盖
    if (Key_IsClicked(KEY_ENTER))
    {
        LCD_ShowString(0, 0, "CLICK ");
    }
    return 0;
}

Task_T TaskList[MAX_TASK_COUNT] = {
// 任务表：LED1 状态机(400ms)、LED2 翻转(500ms)、按键扫描(20ms)，周期单位为 ms
    { LED1_Task, 400, TASK_DEFAULT_INIT },
    { LED2_Task, 500, TASK_DEFAULT_INIT },
    { Key_Task, 20, TASK_DEFAULT_INIT }
};

/**
 * @brief 主函数：初始化外设与任务调度器，然后进入任务调度主循环
 * @param 无
 * @return 无返回值
 */
int main(void)
{
    LED_Init();
    Key_Init();
    LCD_Init();
    Timer_Init();
    // 启动 1ms 定时中断，为按键消抖与任务调度提供时基
    Task_Init(TaskList);
    // 绑定任务表，之后才允许调用其他任务接口
    
    Task_RunOnce(TASK_LED2);
    LCD_ShowString(0, 0, "NONE");
    
    while(1)
    {
        // 非阻塞轮询：执行所有就绪任务
        Task_Loop();
    }
}

/**
 * @brief TIM6 更新中断服务程序：每 1ms 驱动一次按键扫描与任务节拍
 * @param 无
 * @return 无返回值
 */
void TIM6_IRQHandler(void)  // 1ms中断
{
	if (TIM_GetITStatus(TIM6, TIM_IT_Update) == SET)
	{
        // 先刷新按键状态机(含消抖)，再推进任务节拍，最后清中断标志
        Key_Tick();
        Task_Tick();
		TIM_ClearITPendingBit(TIM6, TIM_IT_Update);
	}
}
