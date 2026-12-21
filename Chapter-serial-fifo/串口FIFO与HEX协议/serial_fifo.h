#ifndef __SERIAL_FIFO_H
#define __SERIAL_FIFO_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 串口循环队列：读写指针回绕实现环形缓冲
 * @note  StartIndex/EndIndex 由中断与主循环分别访问，故用 volatile 修饰
 */
typedef struct __SerialFifo_T
{
    uint8_t  *Buffer;         /* 接收缓冲区数组 */
    volatile uint16_t StartIndex;  /* 读指针 */
    volatile uint16_t EndIndex;    /* 写指针 */
    uint16_t Size;            /* 缓冲区大小 */
    uint8_t  *TempBuffer;     /* 临时缓冲区（可选） */
    uint16_t TempBufferSize;  /* 临时缓冲区大小 */
} SerialFifo_T;

/**
 * @brief  初始化 FIFO 句柄并清空读写指针
 * @param  pFifo FIFO 句柄
 * @param  pBuffer 缓冲区首地址
 * @param  size 缓冲区大小
 * @return 无返回值
 */
void Serial_FifoInit(SerialFifo_T *pFifo,
                     uint8_t *pBuffer,
                     uint16_t size);

/**
 * @brief  获取 FIFO 中未读字节数
 * @param  pFifo FIFO 句柄
 * @return 待读字节数
 */
uint32_t Serial_GetFifoLength(SerialFifo_T *pFifo);

/**
 * @brief  向 FIFO 写入数据，跨缓冲区末尾时分段拷贝
 * @param  pFifo FIFO 句柄
 * @param  pData 待写入数据
 * @param  length 数据长度
 * @return 实际写入长度；空间不足返回 0
 */
uint8_t Serial_FifoWriteBuffer(SerialFifo_T *pFifo,
                               uint8_t *pData,
                               uint8_t length);

/**
 * @brief  从 FIFO 读出数据，跨缓冲区末尾时分段拷贝
 * @param  pFifo FIFO 句柄
 * @param  pData 接收缓冲区
 * @param  length 期望读取长度
 * @return 实际读出的字节数
 */
uint32_t Serial_FifoReadBuffer(SerialFifo_T *pFifo,
                               uint8_t *pData,
                               uint32_t length);

#ifdef __cplusplus
}
#endif

#endif /* __SERIAL_FIFO_H */
