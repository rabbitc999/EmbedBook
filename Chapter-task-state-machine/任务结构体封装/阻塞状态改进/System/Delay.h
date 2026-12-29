#ifndef __DELAY_H
#define __DELAY_H

/**
 * @brief 微秒级忙等延时
 * @param us 延时时长（微秒）
 * @return 无返回值
 */
void Delay_us(uint32_t us);
/**
 * @brief 毫秒级忙等延时
 * @param ms 延时时长（毫秒）
 * @return 无返回值
 */
void Delay_ms(uint32_t ms);
/**
 * @brief 秒级忙等延时
 * @param s 延时时长（秒）
 * @return 无返回值
 */
void Delay_s(uint32_t s);

#endif
