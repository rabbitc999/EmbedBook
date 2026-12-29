#ifndef __TASK_H
#define __TASK_H

#include <stdint.h>

#define MAX_TASK 2

/**
 * @brief 任务状态枚举：用显式状态替代单一标志位，支持禁用态
 */
typedef enum tagTaskFlag_H {
    TASK_FLAG_WAIT,
    TASK_FLAG_READY,
    TASK_FLAG_DISABLE
    // 禁用态：不计时也不执行，供主循环按按键动态切换
} TaskFlag_H;

/**
 * @brief 任务控制块：保存计数阈值、回调函数与当前状态
 */
typedef struct tagTask_H
{
	volatile uint32_t Counter;		// 计数器变量
	volatile uint32_t MaxCounter;    // 最大计数值
	void (*Callback)(void); // 回调函数
	volatile TaskFlag_H Flag;        // 标志位
} Task_H;

// 一种机制：到指定时间置标志位（定时器）
// 主循环：检测标志位，如果该标志位不为0，则执行这个回调函数

/**
 * @brief 任务调度主循环，执行 READY 状态任务的回调并回到 WAIT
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

// 全局任务数组：主循环通过改写 Flag 字段控制任务启停
extern Task_H Tasks[MAX_TASK];

#endif
