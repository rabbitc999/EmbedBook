#include <stdlib.h>
#include "stm32f10x.h"                  // Device header

#include "tasks.h"
#include "LED.h"

/* 任务池：全部槽位初始为空闲，运行时由 Task_Add/Task_Delete 动态分配与回收 */
Task_H Tasks[MAX_TASK] = { 0 };

/**
 * @brief 任务池初始化：将所有槽位标记为空闲
 * @param 无
 * @return 无返回值
 */
void Task_Init(void)
{
	uint16_t i = 0;

	for (i = 0; i < MAX_TASK; i++)
	{
        // 空闲槽位才可再次被 Task_Add 分配
        Tasks[i].UseFlag = TASK_USE_STATE_UNUSED;
    }
}

/**
 * @brief 任务调度主循环：执行已分配且 READY 的任务，执行后回到 WAIT 并清零节拍
 * @param 无
 * @return 无返回值
 */
void Task_Loop(void)
{
	uint16_t i = 0;

	for (i = 0; i < MAX_TASK; i++)
	{
		// 三重校验：槽位已分配、状态就绪、回调非空，防止调用空指针
		if (Tasks[i].UseFlag == TASK_USE_STATE_USED && Tasks[i].Flag == TASK_FLAG_READY 
            && Tasks[i].Callback != NULL)
		{
			Tasks[i].Callback();
			Tasks[i].Flag = TASK_FLAG_WAIT;
			Tasks[i].Tick = 0;
		}
	}
}

/**
 * @brief 定时器节拍：每毫秒由 TIM6 中断调用，仅对已分配且 WAIT 的任务计时
 * @param 无
 * @return 无返回值
 */
void Task_Tick(void)  // 定时器调用
{
	uint16_t i = 0;

	for (i = 0; i < MAX_TASK; i++)
	{
		// 空闲槽位不计时；达到周期后置 READY，并清零 Tick 重新开始
		if (Tasks[i].UseFlag == TASK_USE_STATE_USED && ++Tasks[i].Tick >= Tasks[i].Period 
            && Tasks[i].Flag == TASK_FLAG_WAIT)
		{
			Tasks[i].Flag = TASK_FLAG_READY;
			Tasks[i].Tick = 0;
		}
	}
}

/**
 * @brief 使能任务：将任务从禁用态恢复为等待态
 * @param TCB 任务句柄（Task_Add 返回的指针），空指针或空闲槽位将被忽略
 * @return 无返回值
 * @note 操作期间关闭 TIM6 中断，防止状态改写被节拍中断打断
 */
void Task_Enable(Task_H *TCB)
{
    // 关中断保护：状态与节拍数据被中断和主循环共享，避免竞态
    NVIC_DisableIRQ(TIM6_IRQn);
    // 非法句柄或空闲槽位直接恢复中断并返回
    if (TCB == NULL || TCB->UseFlag == TASK_USE_STATE_UNUSED)
    {
        NVIC_EnableIRQ(TIM6_IRQn);
        return;
    }
    TCB->Flag = TASK_FLAG_WAIT;
    NVIC_EnableIRQ(TIM6_IRQn);
}

/**
 * @brief 禁用任务：保留槽位但停止计时与执行，可再次使能
 * @param TCB 任务句柄，空指针或空闲槽位将被忽略
 * @return 无返回值
 */
void Task_Disable(Task_H *TCB)
{
    NVIC_DisableIRQ(TIM6_IRQn);
    if (TCB == NULL || TCB->UseFlag == TASK_USE_STATE_UNUSED) { NVIC_EnableIRQ(TIM6_IRQn); return; }
    TCB->Flag = TASK_FLAG_DISABLE;
    NVIC_EnableIRQ(TIM6_IRQn);
}

/**
 * @brief 动态添加一个周期任务：占用首个空闲槽位并返回其句柄
 * @param Callback 任务回调函数指针，不能为空
 * @param Period 任务周期，单位为 1ms 节拍数
 * @return 成功返回任务句柄；任务池已满返回 NULL
 */
Task_H *Task_Add(TaskCallback Callback, uint32_t Period)
{
	uint16_t i = 0;

	for (i = 0; i < MAX_TASK; i++)
	{
		if (Tasks[i].UseFlag == TASK_USE_STATE_UNUSED)
		{
            // 找到空闲槽位即占用，后续字段在中断关闭之外填写，节拍尚未启动
            Tasks[i].UseFlag = TASK_USE_STATE_USED;
            Tasks[i].Callback = Callback;
            Tasks[i].Period = Period;
            Tasks[i].Tick = 0;
            Tasks[i].Flag = TASK_FLAG_WAIT;
            
            return &Tasks[i];
		}
	}
    
    return NULL;
}

// 更安全的做法：屏蔽定时器中断
/**
 * @brief 删除任务：释放槽位使其可被 Task_Add 再次分配
 * @param TCB 任务句柄，空指针或空闲槽位将被忽略
 * @return 无返回值
 * @note 先屏蔽定时器中断，避免删除瞬间被节拍中断访问到半更新状态
 */
void Task_Delete(Task_H *TCB)
{
    NVIC_DisableIRQ(TIM6_IRQn);
    if (TCB == NULL || TCB->UseFlag == TASK_USE_STATE_UNUSED) { NVIC_EnableIRQ(TIM6_IRQn); return; }
    TCB->UseFlag = TASK_USE_STATE_UNUSED;
    NVIC_EnableIRQ(TIM6_IRQn);
}
