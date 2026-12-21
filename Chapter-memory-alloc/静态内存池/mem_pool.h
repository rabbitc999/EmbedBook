#ifndef __MEM_POOL_H
#define __MEM_POOL_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* 错误码 */
#define MEM_POOL_ERR_OK                0
#define MEM_POOL_ERR_NULL_POINTER     -1
#define MEM_POOL_ERR_BAD_ALIGNMENT    -2
#define MEM_POOL_ERR_BAD_BLOCK_SIZE   -3
#define MEM_POOL_ERR_TOO_MANY_BLOCKS  -4
#define MEM_POOL_ERR_NO_FREE_BLOCK    -5
#define MEM_POOL_ERR_INVALID_POINTER  -6

/** 块数上限：used 标记数组内嵌在句柄中，上限固定便于静态分配 */
#define MEM_POOL_MAX_BLOCK_COUNT       64
#define MEM_POOL_MIN_BLOCK_SIZE        4u
#define MEM_POOL_ALIGN_SIZE            4u

/** used 数组中“已占用”的标记值 */
#define MEM_POOL_BLOCK_USED            1u
#define MEM_POOL_BLOCK_FREE            0u

/**
 * @brief 固定块内存池句柄：描述缓冲区、块规格与每块占用状态
 * @note  pBuffer 必须按 4 字节对齐，blockSize 也取 4 的倍数
 */
typedef struct __MemPool_T
{
    uint8_t *pBuffer;              /* 用户提供的连续内存起始地址 */
    uint16_t blockSize;            /* 每个块的大小（字节） */
    uint16_t blockCount;           /* 块数量 */
    uint16_t freeCount;            /* 当前剩余空闲块数 */
    uint8_t  used[MEM_POOL_MAX_BLOCK_COUNT]; /* 每个块的空闲/占用标记 */
} MemPool_T;

/**
 * @brief  用给定缓冲区创建固定块内存池
 * @param  pPool 内存池句柄
 * @param  pBuffer 连续内存首地址（需 4 字节对齐）
 * @param  blockSize 每块字节数（4 的倍数）
 * @param  blockCount 块数量
 * @return MEM_POOL_ERR_OK 成功；其余为错误码
 */
int8_t Mem_PoolCreate(MemPool_T *pPool, void *pBuffer,
                      uint16_t blockSize, uint16_t blockCount);

/**
 * @brief  分配一个空闲块并标记为占用
 * @param  pPool 内存池句柄
 * @return 块地址；池满或参数非法返回 NULL
 */
void *Mem_BlockAlloc(MemPool_T *pPool);

/**
 * @brief  释放块，地址必须属于本池且恰好是块的起始地址
 * @param  pPool 内存池句柄
 * @param  pBlock 待释放块地址
 * @return MEM_POOL_ERR_OK 成功；其余为错误码
 */
int8_t Mem_BlockFree(MemPool_T *pPool, void *pBlock);

/**
 * @brief  查询当前空闲块数量
 * @param  pPool 内存池句柄
 * @return 空闲块数；空句柄返回 0
 */
uint16_t Mem_GetFreeCount(const MemPool_T *pPool);

#ifdef __cplusplus
}
#endif

#endif /* __MEM_POOL_H */
