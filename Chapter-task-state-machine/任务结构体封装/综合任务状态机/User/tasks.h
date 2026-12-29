#ifndef __TASK_H
#define __TASK_H

#include <stdint.h>

#define MAX_TASK 30

typedef enum tagTaskFlag_H {
    TASK_FLAG_WAIT,
    TASK_FLAG_READY,
    TASK_FLAG_DISABLE,
    TASK_FLAG_RUNONCE,
} TaskFlag_H;

typedef enum tagTaskUseState_H {
    TASK_USE_STATE_USED,
    TASK_USE_STATE_UNUSED,
} TaskUseState_H;

typedef uint32_t (*TaskCallback)(uint16_t UserState, uint16_t DeltaTick);

typedef struct tagTask_H
{
	volatile uint16_t Tick;		    // 计数器变量
	volatile uint16_t Period;        // 最大计数值
	TaskCallback Callback;  // 回调函数
	volatile TaskFlag_H Flag;        // 标志位
    volatile TaskUseState_H UseFlag;        // 是否被分配
    uint16_t UserState;
    uint16_t MaxTick;
} Task_H;

#define TASK_RETURN(State, DeltaTick)    (((DeltaTick << 16)) | (State))

// 一种机制：到指定时间置标志位（定时器）
// 主循环：检测标志位，如果该标志位不为0，则执行这个回调函数

/**
 * @brief 初始化任务控制块（全部置为未使用）
 * @return 无返回值（void）
 */
void Task_Init(void);  // 初始化
/**
 * @brief 任务调度主循环：扫描就绪任务并回调，维护状态与周期
 * @return 无返回值（void）
 */
void Task_Loop(void);  // 主循环
/**
 * @brief 系统节拍处理：累加计数并将到时任务置为就绪
 * @return 无返回值（void）
 */
void Task_Tick(void);

/**
 * @brief 从任务池申请一个空闲控制块并配置回调与周期
 * @param Callback 任务回调函数指针
 * @param Period 任务调度周期（ms）
 * @return 函数返回值（具体含义见实现）
 */
Task_H *Task_Add(TaskCallback Callback, uint16_t Period);
/**
 * @brief 释放指定任务控制块，回收资源
 * @param TCB 任务控制块指针
 * @return 无返回值（void）
 */
void Task_Delete(Task_H *TCB);
/**
 * @brief 启用指定任务，恢复其计数与调度状态
 * @param TCB 任务控制块指针
 * @return 无返回值（void）
 */
void Task_Enable(Task_H *TCB);
/**
 * @brief 禁用指定任务，使其不再被调度执行
 * @param TCB 任务控制块指针
 * @return 无返回值（void）
 */
void Task_Disable(Task_H *TCB);
/**
 * @brief 将指定任务设置为单次执行模式
 * @param TCB 任务控制块指针
 * @return 无返回值（void）
 */
void Task_RunOnce(Task_H *TCB);

#endif
