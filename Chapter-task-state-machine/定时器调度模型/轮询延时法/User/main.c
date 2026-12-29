#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "LCD.h"
#include "LED.h"
#include "Serial.h"

uint32_t LED1_Counter, LED2_Counter;
// 软件计数器：统计主循环执行次数，用于把单一延时分频成不同闪烁节拍

/**
 * @brief 主函数：用轮询延时法让两个 LED 以不同周期闪烁
 * @param 无
 * @return 无返回值
 */
int main(void)
{
    LED_Init();
	
	while (1)
	{
        // 每 4 次循环(约 400ms)翻转一次 LED1；先自增再比较，计数从 1 开始
        if (++LED1_Counter >= 4)
        {
            LED1_Turn();
            LED1_Counter = 0;
        }
        
        // 每 5 次循环(约 500ms)翻转 LED2，与 LED1 错开形成不同节拍
        if (++LED2_Counter >= 5)
        {
            LED2_Turn();
            LED2_Counter = 0;
        }
        
        // 轮询延时：阻塞 100ms，是整个调度模型的最小时间单位
        Delay_ms(100);
	}
}
