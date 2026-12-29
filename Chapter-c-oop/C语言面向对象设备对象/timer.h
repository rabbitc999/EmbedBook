#ifndef __TIMER_H
#define __TIMER_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** 不透明类型：结构体定义隐藏在 .c 中，用户只能通过 API 访问 */
typedef struct __Timer_T Timer_T;

/**
 * @brief  获取静态定时器实例并清零状态
 * @param  无
 * @return 定时器对象指针
 */
Timer_T *Timer_Create(void);
/**
 * @brief  设置定时周期
 * @param  pTimer 定时器对象指针
 * @param  periodMs 周期（毫秒）
 * @return 无返回值
 */
void Timer_SetPeriod(Timer_T *pTimer, uint32_t periodMs);

/**
 * @brief  PC 模拟节拍：累加经过的毫秒数，达到周期时置超时标志
 * @param  pTimer 定时器对象指针
 * @param  elapsedMs 本次经过的毫秒数
 * @return 无返回值
 */
void Timer_Tick(Timer_T *pTimer, uint32_t elapsedMs);

/**
 * @brief  查询超时标志并原子地将其清除，避免重复响应同一次超时
 * @param  pTimer 定时器对象指针
 * @return 1 表示超时，0 表示未超时
 */
uint8_t Timer_IsExpired(Timer_T *pTimer);

#ifdef __cplusplus
}
#endif

#endif /* __TIMER_H */
