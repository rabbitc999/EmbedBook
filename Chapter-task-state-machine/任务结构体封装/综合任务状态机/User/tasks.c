#include <stdlib.h>
#include "stm32f10x.h"                  // Device header

#include "tasks.h"
#include "LED.h"

// 静态任务池：显式初始化首元素为 0，其余元素由编译器自动清零
Task_H Tasks[MAX_TASK] = { 0 };

/**
 * @brief 初始化任务控制块（全部置为未使用）
 * @return 无返回值（void）
 */
void Task_Init(void)
{
	uint16_t i = 0;

	for (i = 0; i < MAX_TASK; i++)
	{
        Tasks[i].UseFlag = TASK_USE_STATE_UNUSED;
    }
}

/**
 * @brief 任务调度主循环：扫描就绪任务并回调，维护状态与周期
 * @return 无返回值（void）
 */
void Task_Loop(void)
{
	uint16_t i = 0;

	for (i = 0; i < MAX_TASK; i++)
	{
		if (Tasks[i].UseFlag == TASK_USE_STATE_USED && Tasks[i].Callback != NULL 
            && (Tasks[i].Flag == TASK_FLAG_READY || Tasks[i].Flag == TASK_FLAG_RUNONCE))
		{
			// 回调返回值低 16 位=新用户状态，高 16 位=新调度周期（0 表示沿用默认周期）
			uint32_t Temp = Tasks[i].Callback(Tasks[i].UserState, Tasks[i].Tick);
            uint16_t NewState = Temp & 0xFFFF;
            uint16_t NewTick = Temp >> 16;
            
            // 返回 0 时恢复注册时的默认周期
            if (NewTick == 0) { Tasks[i].MaxTick = Tasks[i].Period; }
            else { Tasks[i].MaxTick = NewTick; }
            
            // 状态由回调自行维护，实现状态机跨调度保持
            Tasks[i].UserState = NewState;
            
            if (Tasks[i].Flag == TASK_FLAG_READY)
            {
                // 周期任务执行完回到等待，等待下次到时
                Tasks[i].Flag = TASK_FLAG_WAIT;
                Tasks[i].Tick = 0;
            }
            else
            {
                // RUNONCE 任务执行后自动禁用
                Tasks[i].Flag = TASK_FLAG_DISABLE;
            }
		}
	}
}

/**
 * @brief 系统节拍处理：累加计数并将到时任务置为就绪
 * @return 无返回值（void）
 */
void Task_Tick(void)  // 定时器调用
{
	uint16_t i = 0;

	for (i = 0; i < MAX_TASK; i++)
	{
		if (Tasks[i].UseFlag == TASK_USE_STATE_USED && ++Tasks[i].Tick >= Tasks[i].MaxTick 
            && Tasks[i].Flag != TASK_FLAG_DISABLE && Tasks[i].Flag != TASK_FLAG_RUNONCE)
		{
			// 计数到达周期即置就绪；禁用态与单次态不参与周期性调度
			Tasks[i].Flag = TASK_FLAG_READY;
		}
	}
}

// 以下函数修改共享控制块，需关中断形成临界区，避免与 Task_Tick 并发冲突
/**
 * @brief 启用指定任务，恢复其计数与调度状态
 * @param TCB 任务控制块指针
 * @return 无返回值（void）
 */
void Task_Enable(Task_H *TCB)
{
    NVIC_DisableIRQ(TIM6_IRQn);
    if (TCB == NULL || TCB->UseFlag == TASK_USE_STATE_UNUSED)
    {
        NVIC_EnableIRQ(TIM6_IRQn);
        return;
    }
    TCB->Flag = TASK_FLAG_WAIT;
    NVIC_EnableIRQ(TIM6_IRQn);
}

/**
 * @brief 禁用指定任务，使其不再被调度执行
 * @param TCB 任务控制块指针
 * @return 无返回值（void）
 */
void Task_Disable(Task_H *TCB)
{
    NVIC_DisableIRQ(TIM6_IRQn);
    if (TCB == NULL || TCB->UseFlag == TASK_USE_STATE_UNUSED) { NVIC_EnableIRQ(TIM6_IRQn); return; }
    TCB->Flag = TASK_FLAG_DISABLE;
    NVIC_EnableIRQ(TIM6_IRQn);
}

/**
 * @brief 从任务池申请一个空闲控制块并配置回调与周期
 * @param Callback 任务回调函数指针
 * @param Period 任务调度周期（ms）
 * @return 函数返回值（具体含义见实现）
 */
Task_H *Task_Add(TaskCallback Callback, uint16_t Period)
{
	uint16_t i = 0;

	NVIC_DisableIRQ(TIM6_IRQn);
	for (i = 0; i < MAX_TASK; i++)
	{
		if (Tasks[i].UseFlag == TASK_USE_STATE_UNUSED)
		{
            Tasks[i].UseFlag = TASK_USE_STATE_USED;
            Tasks[i].Callback = Callback;
            Tasks[i].Period = Period;
            Tasks[i].MaxTick = Period;
            Tasks[i].Tick = 0;
            Tasks[i].Flag = TASK_FLAG_WAIT;
	        NVIC_EnableIRQ(TIM6_IRQn);
            
            return &Tasks[i];
		}
	}
	NVIC_EnableIRQ(TIM6_IRQn);
    
    return NULL;
}

// 更安全的做法：屏蔽定时器中断
/**
 * @brief 释放指定任务控制块，回收资源
 * @param TCB 任务控制块指针
 * @return 无返回值（void）
 */
void Task_Delete(Task_H *TCB)
{
    NVIC_DisableIRQ(TIM6_IRQn);
    if (TCB == NULL || TCB->UseFlag == TASK_USE_STATE_UNUSED) { NVIC_EnableIRQ(TIM6_IRQn); return; }
    TCB->UseFlag = TASK_USE_STATE_UNUSED;
    NVIC_EnableIRQ(TIM6_IRQn);
}

/**
 * @brief 将指定任务设置为单次执行模式
 * @param TCB 任务控制块指针
 * @return 无返回值（void）
 */
void Task_RunOnce(Task_H *TCB)
{
    NVIC_DisableIRQ(TIM6_IRQn);
    if (TCB == NULL || TCB->UseFlag == TASK_USE_STATE_UNUSED) { NVIC_EnableIRQ(TIM6_IRQn); return; }
    TCB->Flag = TASK_FLAG_RUNONCE;
    NVIC_EnableIRQ(TIM6_IRQn);
}
