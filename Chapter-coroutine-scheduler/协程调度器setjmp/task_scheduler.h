/**
  **********************************************************************************************************************
  * @file    task_scheduler.h
  * @brief   协作式任务调度器 API 声明
  * @author  const_zpc (adapted)
  * @date    2026-09-05
  **********************************************************************************************************************
  */

#ifndef __TASK_SCHEDULER_H
#define __TASK_SCHEDULER_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* 错误码 */
/** 调度器未初始化：先调用 Task_Init */
#define TASK_ERROR_NOT_INIT               -1
#define TASK_ERROR_STACK_IS_NULL          -2
#define TASK_ERROR_STACK_OVERLAPPING      -3
#define TASK_ERROR_TCB_MEM_FAIL           -4
#define TASK_ERROR_TCB_MEM_STACK_FAIL     -5

/** 任务入口函数类型：arg 由创建任务时传入 */
typedef void (*TaskEntry_f)(int arg);

/** 系统时间回调类型：返回毫秒计时值 */
typedef uint32_t (*TaskGetTime_f)(void);

/** 任务 ID 类型：非负为有效 ID，负值为错误码 */
typedef int TaskId_t;

/**
 * @brief 条件变量：flag 为 1 时唤醒等待该条件的任务
 */
typedef struct __TaskCondition_T {
    uint8_t flag;
} TaskCondition_T;

/**
 * @brief  初始化调度器状态并注册系统时间回调
 * @param  pfnGetTime 返回毫秒计时的回调函数
 * @return 无返回值
 */
extern void Task_Init(TaskGetTime_f pfnGetTime);

/**
 * @brief  启动调度主循环，按就绪状态切换任务
 * @param  无
 * @return 0 正常；-1 无任务或未初始化
 */
extern int Task_Start(void);

/**
 * @brief  创建拥有独立栈的任务
 * @param  pfnEntry 任务入口函数
 * @param  pName 任务名称（可为 NULL）
 * @param  pStack 栈内存起始地址
 * @param  stackSize 栈大小（字节）
 * @param  arg 传给入口函数的参数
 * @return 任务 ID；失败返回负错误码
 */
extern TaskId_t Task_CreateWithStack(TaskEntry_f pfnEntry, const char *pName,
                                     void *pStack, size_t stackSize, int arg);

/**
 * @brief  创建共享栈任务，切换时把栈内容备份到私有缓冲区
 * @param  pfnEntry 任务入口函数
 * @param  pName 任务名称（可为 NULL）
 * @param  arg 传给入口函数的参数
 * @return 任务 ID；失败返回负错误码
 */
extern TaskId_t Task_Create(TaskEntry_f pfnEntry, const char *pName, int arg);

/**
 * @brief  挂起当前任务指定毫秒数，让出 CPU 给其它就绪任务
 * @param  timeMs 延时时长（毫秒）
 * @return 无返回值
 */
extern void Task_Wait(uint32_t timeMs);

/**
 * @brief  阻塞等待指定任务结束，之后回收其 TCB/栈资源
 * @param  taskId 目标任务 ID
 * @return 无返回值
 */
extern void Task_Join(TaskId_t taskId);

/**
 * @brief  获取当前正在运行任务的 PID
 * @param  无
 * @return 当前任务 PID
 */
extern uint16_t Task_GetPid(void);

/**
 * @brief  将条件变量清零
 * @param  pCondition 条件变量指针
 * @return 无返回值
 */
extern void Task_ConditionInit(TaskCondition_T *pCondition);

/**
 * @brief  挂起当前任务直到条件变量被通知
 * @param  pCondition 条件变量指针
 * @return 无返回值
 */
extern void Task_ConditionWait(TaskCondition_T *pCondition);

/**
 * @brief  通知条件变量，唤醒等待它的任务
 * @param  pCondition 条件变量指针
 * @return 无返回值
 */
extern void Task_ConditionNotify(TaskCondition_T *pCondition);

/**
 * @brief  打印任务列表用于调试（需自行实现 printf）
 * @param  无
 * @return 无返回值
 */
extern void Task_Top(void);

#ifdef __cplusplus
}
#endif

#endif /* __TASK_SCHEDULER_H */