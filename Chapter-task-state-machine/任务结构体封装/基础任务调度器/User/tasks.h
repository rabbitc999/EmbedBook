#ifndef __TASK_H
#define __TASK_H

#include <stdint.h>

// 任务槽位数量：本示例只调度两个 LED 翻转任务
#define MAX_TASK 2

/**
 * @brief 任务控制块：保存计数阈值、回调函数与就绪标志
 */
typedef struct tagTask_H
{
	volatile uint32_t Counter;		// 计数器变量
	volatile uint32_t MaxCounter;    // 最大计数值
	void (*Callback)(void); // 回调函数
	volatile uint8_t Flag;			// 标志位
} Task_H;

// 一种机制：到指定时间置标志位（定时器）
// 主循环：检测标志位，如果该标志位不为0，则执行这个回调函数
// 采用“中断置位、主循环执行”的解耦方式，回调不在中断上下文中运行

/**
 * @brief 任务调度主循环，检测标志位并执行到期任务的回调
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

#endif
