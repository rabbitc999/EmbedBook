#ifndef __SERIAL_H
#define __SERIAL_H

#include <stdio.h>

/**
 * @brief 初始化 USART1（9600-8-N-1）并使能接收中断
 * @param 无
 * @return 无返回值
 */
void Serial_Init(void);
/**
 * @brief 发送一个字节
 * @param Byte 待发送字节
 * @return 无返回值
 */
void Serial_SendByte(uint8_t Byte);
/**
 * @brief 发送字节数组
 * @param Array 数组首地址
 * @param Length 数组长度
 * @return 无返回值
 */
void Serial_SendArray(uint8_t *Array, uint16_t Length);
/**
 * @brief 发送字符串
 * @param String 以 0 结尾的字符串
 * @return 无返回值
 */
void Serial_SendString(char *String);
/**
 * @brief 发送定长十进制数字
 * @param Number 待发送数字
 * @param Length 数字位数
 * @return 无返回值
 */
void Serial_SendNumber(uint32_t Number, uint8_t Length);
/**
 * @brief 格式化串口输出
 * @param format 格式化字符串
 * @param ... 可变参数列表
 * @return 无返回值
 */
void Serial_Printf(char *format, ...);

/**
 * @brief 读取并清除接收标志
 * @param 无
 * @return 1 表示收到新数据，0 表示暂无数据
 */
uint8_t Serial_GetRxFlag(void);
/**
 * @brief 读取接收到的字节
 * @param 无
 * @return 接收到的字节
 */
uint8_t Serial_GetRxData(void);

#endif
