#include "tasks.h"
#include "LED.h"

/* 静态任务表：编译期确定任务数量与执行周期，计数器与标志在运行时由节拍/主循环更新 */
Task_H Tasks[MAX_TASK] = {
    { 0, 400, LED1_Turn, 0 },
    { 0, 500, LED2_Turn, 0 },
};

/**
 * @brief 任务调度主循环：轮询任务标志位并执行到期任务的回调函数
 * @param 无
 * @return 无返回值
 */
void Task_Loop(void)
{
	uint16_t i = 0;

	for (i = 0; i < MAX_TASK; i++)
	{
		// 标志非0表示定时时间已到；回调放在主循环执行，避免占用中断上下文
		if (Tasks[i].Flag != 0)
		{
			Tasks[i].Callback();
			// 执行后立即清标志，等待下一次计时到期
			Tasks[i].Flag = 0;
		}
	}
}

/**
 * @brief 定时器节拍：每毫秒由 TIM6 中断调用，累加各任务计数器并置位到期标志
 * @param 无
 * @return 无返回值
 */
void Task_Tick(void)
{
	uint16_t i = 0;

	for (i = 0; i < MAX_TASK; i++)
	{
		// 计数达到阈值即置就绪标志并归零，形成周期性触发
		if (++Tasks[i].Counter >= Tasks[i].MaxCounter)
		{
			Tasks[i].Flag = 1;
			Tasks[i].Counter = 0;
		}
	}
}
