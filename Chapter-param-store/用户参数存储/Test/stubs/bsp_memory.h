#ifndef __BSP_MEMORY_H
#define __BSP_MEMORY_H

#include <stdint.h>

/* PC 测试桩：串口参数设置接口 */
/**
 * @brief  设置串口波特率（测试桩为空实现）
 * @param  comIndex 串口索引
 * @param  baudRate 波特率
 * @return 无返回值
 */
void UART_SetBaudRate(uint32_t comIndex, uint32_t baudRate);
/**
 * @brief  设置串口校验方式（测试桩为空实现）
 * @param  comIndex 串口索引
 * @param  parity 校验方式
 * @return 无返回值
 */
void UART_SetParity(uint32_t comIndex, uint32_t parity);
/**
 * @brief  设置串口停止位（测试桩为空实现）
 * @param  comIndex 串口索引
 * @param  stopBits 停止位数量
 * @return 无返回值
 */
void UART_SetStopBits(uint32_t comIndex, uint32_t stopBits);

/** 测试桩中的无校验宏，对应真实工程同名配置 */
#define USART_PARITY_NONE   0u
/** 测试桩中的 1 位停止位宏 */
#define USART_STOPBITS_1    1u

#endif /* __BSP_MEMORY_H */
