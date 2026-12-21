#ifndef __FILE_H
#define __FILE_H

#include <stdint.h>

/* PC 测试桩：FatFS 文件读写 */
/**
 * @brief  从模拟文件中读取参数数据
 * @param  pFilePath 文件路径
 * @param  pBuffer 接收数据的缓冲区
 * @param  bufferSize 缓冲区容量
 * @return 实际读取的字节数
 */
uint32_t FatFS_ReadFile(const char *pFilePath,
                        uint8_t *pBuffer,
                        uint32_t bufferSize);

/**
 * @brief  将参数数据写入模拟文件
 * @param  pFilePath 文件路径
 * @param  pBuffer 待写入数据
 * @param  bufferSize 写入字节数
 * @return 实际写入的字节数
 */
uint32_t FatFS_WriteFile(const char *pFilePath,
                         const uint8_t *pBuffer,
                         uint32_t bufferSize);

#endif /* __FILE_H */
