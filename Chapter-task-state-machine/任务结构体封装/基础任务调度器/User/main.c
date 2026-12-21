#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "LCD.h"
#include "LED.h"
#include "Timer.h"
#include "tasks.h"
#include "Serial.h"

/**
 * @brief 程序入口：初始化 LED 与 1ms 定时器后，由主循环持续执行任务调度
 * @param 无
 * @return 无返回值（嵌入式程序不返回）
 */
int main(void)
{
    // 初始化外设与定时中断；主循环只做调度，定时逻辑交给中断
    LED_Init();
    Timer_Init();
	
	while (1)
	{
        Task_Loop();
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
	// 仅处理更新事件，避免其他中断来源误触发节拍
	if (TIM_GetITStatus(TIM6, TIM_IT_Update) == SET)
	{
        // 在中断中累加计数并置标志；回调仍由主循环执行
        Task_Tick();
		TIM_ClearITPendingBit(TIM6, TIM_IT_Update);
	}
}
