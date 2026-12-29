#ifndef __TASK_H
#define __TASK_H

#include <stdint.h>

// 任务池容量：本例支持最多 30 个动态任务
#define MAX_TASK 30

/**
 * @brief 任务运行状态枚举：等待计时 / 就绪执行 / 禁用
 */
typedef enum tagTaskFlag_H {
    TASK_FLAG_WAIT,
    TASK_FLAG_READY,
    TASK_FLAG_DISABLE,
} TaskFlag_H;

/**
 * @brief 槽位占用状态枚举：用于区分任务池中的已用与空闲槽位
 */
typedef enum tagTaskUseState_H {
    TASK_USE_STATE_USED,
    TASK_USE_STATE_UNUSED,
} TaskUseState_H;

/** @brief 任务回调函数类型：无参数、无返回值，由调度主循环调用 */
typedef void (*TaskCallback)(void);

/**
 * @brief 任务控制块：保存节拍计数、周期、回调、运行状态与槽位占用标志
 */
typedef struct tagTask_H
{
	volatile uint32_t Tick;		    // 计数器变量
	volatile uint32_t Period;        // 最大计数值
	TaskCallback Callback;  // 回调函数
	volatile TaskFlag_H Flag;        // 标志位
    volatile TaskUseState_H UseFlag;        // 是否被分配
} Task_H;

// 一种机制：到指定时间置标志位（定时器）
// 主循环：检测标志位，如果该标志位不为0，则执行这个回调函数

/**
 * @brief 初始化任务池，将所有槽位标记为空闲
 * @param 无
 * @return 无返回值
 */
void Task_Init(void);  // 初始化
/**
 * @brief 任务调度主循环，执行已分配且就绪任务的回调
 * @param 无
 * @return 无返回值
 */
void Task_Loop(void);  // 主循环
/**
 * @brief 定时器节拍处理，由 1ms 定时中断调用
 * @param 无
 * @return 无返回值
 */
void Task_Tick(void);

/**
 * @brief 动态添加任务，返回任务句柄；任务池满时返回 NULL
 * @param Callback 任务回调函数
 * @param Period 任务周期（1ms 节拍数）
 * @return 任务句柄或 NULL
 */
Task_H *Task_Add(TaskCallback Callback, uint32_t Period);
/**
 * @brief 删除任务并释放其槽位
 * @param TCB 任务句柄
 * @return 无返回值
 */
void Task_Delete(Task_H *TCB);
/**
 * @brief 使能任务，使其恢复等待计时状态
 * @param TCB 任务句柄
 * @return 无返回值
 */
void Task_Enable(Task_H *TCB);
/**
 * @brief 禁用任务，保留槽位但暂停计时与执行
 * @param TCB 任务句柄
 * @return 无返回值
 */
void Task_Disable(Task_H *TCB);

#endif
