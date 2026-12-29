/**
 * @file    store_port_mock.c
 * @brief   第12章 store.c 的 PC 测试桩
 * @details 用静态数组模拟 QSPI Flash 与 FatFS 文件，使 store.c
 *          可以在没有单片机外设的电脑上被测试。
 */

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "bsp_system.h"
#include "bsp_qspi_w25q64.h"
#include "car.h"
#include "imu.h"
#include "cmd.h"
#include "bsp_memory.h"
#include "file.h"

/* 全局对象 */
CarControl_T g_Car = { 0 };
LidarState_T g_LidarState = { 0 };
CmdControl_T g_CMD = { 0 };

/* 模拟 QSPI Flash：地址只支持 QSPI_ADDR_PARAM 区 */
#define MOCK_FLASH_SIZE (4096u)
static uint8_t s_Flash[MOCK_FLASH_SIZE];

/* 模拟 FatFS 文件 */
static uint8_t s_FileBuffer[MOCK_FLASH_SIZE];
static uint32_t s_FileLength = 0u;

/**
 * @brief  安全的字符串拷贝：始终保证目标缓冲区以 '\\0' 结尾
 * @param  pDst 目标缓冲区
 * @param  pSrc 源字符串
 * @param  maxLen 目标缓冲区容量（含结尾符）
 * @return 无返回值
 */
void String_Copy(char *pDst, const char *pSrc, uint32_t maxLen)
{
    if ((pDst == NULL) || (pSrc == NULL) || (maxLen == 0u)) {
        return;
    }
    strncpy(pDst, pSrc, maxLen - 1u);
    pDst[maxLen - 1u] = '\0';
}

/**
 * @brief  模拟从 W25QXX Flash 读取参数区数据
 * @param  pBuf 接收数据的缓冲区
 * @param  addr 起始地址，必须落在参数区内
 * @param  len 读取字节数
 * @return W25QXX_OK 成功；W25QXX_ERR 参数越界
 */
int W25QXX_ReadBuffer(uint8_t *pBuf, uint32_t addr, uint32_t len)
{
    if ((pBuf == NULL) || (addr < QSPI_ADDR_PARAM) ||
        ((addr - QSPI_ADDR_PARAM) + len > MOCK_FLASH_SIZE)) {
        return W25QXX_ERR;
    }
    memcpy(pBuf, s_Flash + (addr - QSPI_ADDR_PARAM), len);
    return W25QXX_OK;
}

/**
 * @brief  模拟向 W25QXX Flash 参数区写入数据
 * @param  pBuf 待写入数据
 * @param  addr 起始地址，必须落在参数区内
 * @param  len 写入字节数
 * @return W25QXX_OK 成功；W25QXX_ERR 参数越界
 */
int W25QXX_WriteBuffer(const uint8_t *pBuf, uint32_t addr, uint32_t len)
{
    if ((pBuf == NULL) || (addr < QSPI_ADDR_PARAM) ||
        ((addr - QSPI_ADDR_PARAM) + len > MOCK_FLASH_SIZE)) {
        return W25QXX_ERR;
    }
    memcpy(s_Flash + (addr - QSPI_ADDR_PARAM), pBuf, len);
    return W25QXX_OK;
}

/**
 * @brief  串口波特率设置桩函数，PC 测试无需真实硬件
 * @param  comIndex 串口索引
 * @param  baudRate 波特率
 * @return 无返回值
 */
void UART_SetBaudRate(uint32_t comIndex, uint32_t baudRate)
{
    (void)comIndex;
    (void)baudRate;
}

/**
 * @brief  串口校验位设置桩函数
 * @param  comIndex 串口索引
 * @param  parity 校验方式
 * @return 无返回值
 */
void UART_SetParity(uint32_t comIndex, uint32_t parity)
{
    (void)comIndex;
    (void)parity;
}

/**
 * @brief  串口停止位设置桩函数
 * @param  comIndex 串口索引
 * @param  stopBits 停止位数量
 * @return 无返回值
 */
void UART_SetStopBits(uint32_t comIndex, uint32_t stopBits)
{
    (void)comIndex;
    (void)stopBits;
}

/**
 * @brief  模拟 FatFS 读取文件：忽略路径，直接返回内存中的模拟文件内容
 * @param  pFilePath 文件路径（未使用）
 * @param  pBuffer 接收数据的缓冲区
 * @param  bufferSize 缓冲区容量，超出时截断读取
 * @return 实际读取的字节数
 */
uint32_t FatFS_ReadFile(const char *pFilePath,
                        uint8_t *pBuffer,
                        uint32_t bufferSize)
{
    uint32_t length = s_FileLength;

    (void)pFilePath;
    if (pBuffer == NULL) {
        return 0u;
    }
    if (length > bufferSize) {
        length = bufferSize;
    }
    memcpy(pBuffer, s_FileBuffer, length);
    return length;
}

/**
 * @brief  模拟 FatFS 写文件：内容保存在静态缓冲区中供读取桩回放
 * @param  pFilePath 文件路径（未使用）
 * @param  pBuffer 待写入数据
 * @param  bufferSize 写入字节数
 * @return 实际写入的字节数，失败返回 0
 */
uint32_t FatFS_WriteFile(const char *pFilePath,
                         const uint8_t *pBuffer,
                         uint32_t bufferSize)
{
    (void)pFilePath;
    if ((pBuffer == NULL) || (bufferSize > MOCK_FLASH_SIZE)) {
        return 0u;
    }
    memcpy(s_FileBuffer, pBuffer, bufferSize);
    s_FileLength = bufferSize;
    return bufferSize;
}
