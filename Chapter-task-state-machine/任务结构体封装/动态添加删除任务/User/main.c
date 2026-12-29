#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "LCD.h"
#include "LED.h"
#include "Key.h"
#include "Timer.h"
#include "Serial.h"
#include "tasks.h"

// 保存 LED1 任务句柄，供按键禁用/使能/删除时引用
Task_H *TCB_LED1;

/**
 * @brief 程序入口：初始化外设与任务池，动态添加两个 LED 周期任务
 * @param 无
 * @return 无返回值（嵌入式程序不返回）
 */
int main(void)
{
    LED_Init();
    LCD_Init();
    KEY_Init();
    Timer_Init();
    // 清空任务池，保证所有槽位处于空闲态
    Task_Init();
    
    // 动态添加任务：周期为 400ms 与 500ms（每节拍 1ms）
    TCB_LED1 = Task_Add(LED1_Turn, 400);
    Task_Add(LED2_Turn, 500);
    
	while (1)
	{
        Task_Loop();
        
        // KEY1：禁用 LED1 任务，槽位保留，后续可再次使能
        if (KEY1_Get())
        {
            Task_Disable(TCB_LED1);
        }
        
        // KEY2：使能 LED1 任务，恢复周期计时
        if (KEY2_Get())
        {
            Task_Enable(TCB_LED1);
        }
        
        // KEY3：删除 LED1 任务，释放槽位以供其他任务使用
        if (KEY3_Get())
        {
            Task_Delete(TCB_LED1);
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
