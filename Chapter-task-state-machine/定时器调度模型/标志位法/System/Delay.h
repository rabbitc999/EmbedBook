#ifndef __DELAY_H
#define __DELAY_H

/**
 * @brief 基于 SysTick 的微秒级忙等待延时
 * @param us 微秒数
 * @return 无返回值（void）
 */
void Delay_us(uint32_t us);
/**
 * @brief 毫秒级延时（由微秒延时累积实现）
 * @param ms 毫秒数
 * @return 无返回值（void）
 */
void Delay_ms(uint32_t ms);
/**
 * @brief 秒级延时（由毫秒延时累积实现）
 * @param s 秒数
 * @return 无返回值（void）
 */
void Delay_s(uint32_t s);

#endif
