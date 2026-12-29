#ifndef __SERIAL_H
#define __SERIAL_H

#include <stdio.h>

/**
 * @brief 初始化 USART1（9600-8-N-1）并使能接收中断
 * @return 无返回值（void）
 */
void Serial_Init(void);
/**
 * @brief 通过 USART1 发送一个字节并等待发送完成
 * @param Byte 待发送字节
 * @return 无返回值（void）
 */
void Serial_SendByte(uint8_t Byte);
/**
 * @brief 通过 USART1 连续发送一个字节数组
 * @param Array 数据数组首地址
 * @param Length 长度
 * @return 无返回值（void）
 */
void Serial_SendArray(uint8_t *Array, uint16_t Length);
/**
 * @brief 通过 USART1 发送以 '\0' 结尾的字符串
 * @param String 字符串首地址
 * @return 无返回值（void）
 */
void Serial_SendString(char *String);
/**
 * @brief 按指定长度逐位发送十进制数字
 * @param Number 待显示/发送的数值
 * @param Length 长度
 * @return 无返回值（void）
 */
void Serial_SendNumber(uint32_t Number, uint8_t Length);
/**
 * @brief 将格式化字符串通过串口发送
 * @param format 格式化字符串
 * @param ... 参数 ...
 * @return 无返回值（void）
 */
void Serial_Printf(char *format, ...);

/**
 * @brief 读取并自动清除串口接收完成标志
 * @return 函数返回值（具体含义见实现）
 */
uint8_t Serial_GetRxFlag(void);
/**
 * @brief 获取串口接收到的字节数据
 * @return 函数返回值（具体含义见实现）
 */
uint8_t Serial_GetRxData(void);

#endif
