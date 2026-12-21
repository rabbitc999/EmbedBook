#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "LCD.h"
#include "LED.h"
#include "Key.h"
#include "Timer.h"
#include "tasks.h"
#include "Serial.h"

/**
 * @brief 程序入口：初始化 LED、按键与 1ms 定时器，按键可禁用/恢复任务0
 * @param 无
 * @return 无返回值（嵌入式程序不返回）
 */
int main(void)
{
    LED_Init();
    KEY_Init();
    Timer_Init();
	
	while (1)
	{
        Task_Loop();
        
        // KEY1 按下：任务0进入禁用态，调度器不再为其计时或执行
        if (KEY1_Get() != 0)
        {
            Tasks[0].Flag = TASK_FLAG_DISABLE;
            // 直接改写单字节状态，无需关中断保护
        }
        
        // KEY2 按下：任务0恢复等待态，从冻结的计数值继续计时
        if (KEY2_Get() != 0)
        {
            Tasks[0].Flag = TASK_FLAG_WAIT;
        }
	}
}

/**
 * @brief TIM6 更新中断服务函数：每 1ms 推进一次任务节拍
 * @param 无
 * @return 无返回值
 * @note 函数名必须与启动文件一致，中断触发后自动执行
 */
void TIM6_IRQHandler(void) // 1ms
{
	if (TIM_GetITStatus(TIM6, TIM_IT_Update) == SET)
	{
        Task_Tick();
		TIM_ClearITPendingBit(TIM6, TIM_IT_Update);
	}
}
