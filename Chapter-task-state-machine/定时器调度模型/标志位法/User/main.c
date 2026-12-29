#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "LCD.h"
#include "LED.h"
#include "Timer.h"
#include "Serial.h"

// 中断与主循环之间的任务标志：非 0 表示该动作待执行
uint32_t LED1_Flag, LED2_Flag;

/**
 * @brief 主函数：初始化外设与任务调度器，随后进入主循环
 * @return 函数返回值（具体含义见实现）
 */
int main(void)
{
    LED_Init();
    // 启动 1ms 节拍中断，标志位由中断置起
    Timer_Init();
	
	while (1)
	{
        // 主循环只做"查标志—执行—清标志"，不在中断里操作外设
        if (LED1_Flag != 0)
        {
            LED1_Turn();
            // 清除标志表示本次任务已消费，防止重复执行
            LED1_Flag = 0;
        }
        
        if (LED2_Flag != 0)
        {
            LED2_Turn();
            LED2_Flag = 0;
        }
	}
}

/**
 * @brief TIM6 更新中断服务程序：驱动系统节拍并清除中断标志
 * @return 无返回值（void）
 */
void TIM6_IRQHandler(void) // 1ms
{
    // static 局部变量跨中断保留计数值，等价于 400ms/500ms 软件定时器
    static uint32_t LED1_Counter = 0, LED2_Counter = 0;
    
	if (TIM_GetITStatus(TIM6, TIM_IT_Update) == SET)
	{
        // 1ms 一次，累计 400 拍即 400ms
        if (++LED1_Counter >= 400)
        {
            // 只置标志，具体动作交给主循环完成
            LED1_Flag = 1;
            // 计数归零，重新开始下一周期
            LED1_Counter = 0;
        }
        if (++LED2_Counter >= 500)
        {
            LED2_Flag = 1;
            LED2_Counter = 0;
        }
		// 清更新标志，保证下次中断能够进入
		TIM_ClearITPendingBit(TIM6, TIM_IT_Update);
	}
}
