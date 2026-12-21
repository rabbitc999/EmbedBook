#ifndef __BSP_QSPI_W25Q64_H
#define __BSP_QSPI_W25Q64_H

#include <stdint.h>

/* 参数在 QSPI Flash 中的地址 */
/** 参数快照在 Flash 中的固定起始地址，测试桩据此做越界检查 */
#define QSPI_ADDR_PARAM 0x080000u

/** W25QXX 读写结果：0 表示成功，非 0 表示失败 */
typedef enum __W25QXXStatus_T
{
    W25QXX_OK = 0,
    W25QXX_ERR = -1
} W25QXXStatus_T;

/* PC 测试桩实现位于 store_port_mock.c */
/**
 * @brief  从指定 Flash 地址读取参数数据
 * @param  pBuf 接收数据的缓冲区
 * @param  addr 起始地址
 * @param  len 读取字节数
 * @return W25QXX_OK 成功；W25QXX_ERR 失败
 */
int W25QXX_ReadBuffer(uint8_t *pBuf, uint32_t addr, uint32_t len);
/**
 * @brief  向指定 Flash 地址写入参数数据
 * @param  pBuf 待写入数据
 * @param  addr 起始地址
 * @param  len 写入字节数
 * @return W25QXX_OK 成功；W25QXX_ERR 失败
 */
int W25QXX_WriteBuffer(const uint8_t *pBuf, uint32_t addr, uint32_t len);

#endif /* __BSP_QSPI_W25Q64_H */
