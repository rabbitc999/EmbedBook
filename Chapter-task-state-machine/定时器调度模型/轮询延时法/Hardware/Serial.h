#ifndef __SERIAL_H
#define __SERIAL_H

#include <stdio.h>

/**
 * @brief 初始化 USART1(9600 波特率、收发、接收中断)
 * @param 无
 * @return 无返回值
 */
void Serial_Init(void);
/**
 * @brief 发送一个字节并等待发送完成
 * @param 无
 * @return 无返回值
 */
void Serial_SendByte(uint8_t Byte);
/**
 * @brief 发送一个字节数组
 * @param 无
 * @return 无返回值
 */
void Serial_SendArray(uint8_t *Array, uint16_t Length);
/**
 * @brief 发送字符串(遇 '\0' 结束)
 * @param 无
 * @return 无返回值
 */
void Serial_SendString(char *String);
/**
 * @brief 按指定位数发送无符号十进制数
 * @param 无
 * @return 无返回值
 */
void Serial_SendNumber(uint32_t Number, uint8_t Length);
/**
 * @brief 格式化后通过串口发送
 * @param 无
 * @return 无返回值
 */
void Serial_Printf(char *format, ...);

/**
 * @brief 读取接收完成标志，读取后自动清零
 * @param 无
 * @return 无返回值
 */
uint8_t Serial_GetRxFlag(void);
/**
 * @brief 读取接收到的字节
 * @param 无
 * @return 无返回值
 */
uint8_t Serial_GetRxData(void);

#endif
