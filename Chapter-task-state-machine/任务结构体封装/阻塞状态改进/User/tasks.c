#include "tasks.h"
#include "LED.h"

/* 静态任务表：初始均为 WAIT（等待计时），由按键将任务切换为 DISABLE 或恢复 */
Task_H Tasks[MAX_TASK] = {
    { 0, 400, LED1_Turn, TASK_FLAG_WAIT },
    { 0, 500, LED2_Turn, TASK_FLAG_WAIT },
};

/**
 * @brief 任务调度主循环：只执行 READY 状态的任务，执行后回到 WAIT 并清零计数
 * @param 无
 * @return 无返回值
 */
void Task_Loop(void)
{
	uint16_t i = 0;

	for (i = 0; i < MAX_TASK; i++)
	{
		// DISABLE/WAIT 状态的任务不执行，实现“阻塞式”暂停
		if (Tasks[i].Flag == TASK_FLAG_READY)
		{
			Tasks[i].Callback();
			// 执行后重新进入等待态，计数器归零以开始下一个周期
			Tasks[i].Flag = TASK_FLAG_WAIT;
			Tasks[i].Counter = 0;
		}
	}
}

/**
 * @brief 定时器节拍：每毫秒由 TIM6 中断调用，仅在 WAIT 状态下累加计数
 * @param 无
 * @return 无返回值
 */
void Task_Tick(void)  // 定时器调用
{
	uint16_t i = 0;

	for (i = 0; i < MAX_TASK; i++)
	{
		// 只有 WAIT 状态才计时；DISABLE 状态计数保持冻结，恢复后可继续使用
		if (++Tasks[i].Counter >= Tasks[i].MaxCounter && Tasks[i].Flag == TASK_FLAG_WAIT)
		{
			Tasks[i].Flag = TASK_FLAG_READY;
			Tasks[i].Counter = 0;
		}
	}
}
