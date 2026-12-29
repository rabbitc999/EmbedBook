/**
 * @file    device.c
 * @brief   用函数指针实现的“设备对象基类”
 * @details 调用方只依赖 Device_T 的三个操作，具体实现由子类填入。
 */

#include "device.h"

/**
 * @brief  经由函数指针分发初始化调用，空指针被安全忽略
 * @param  pDevice 设备对象指针
 * @return 无返回值
 */
void Device_Init(Device_T *pDevice)
{
    if ((pDevice != NULL) && (pDevice->pfnInit != NULL)) {
        pDevice->pfnInit(pDevice);
    }
}

/**
 * @brief  经由函数指针分发读调用
 * @param  pDevice 设备对象指针
 * @param  pBuffer 接收缓冲区
 * @param  length 读取长度
 * @return 无返回值
 */
void Device_Read(Device_T *pDevice, uint8_t *pBuffer, uint16_t length)
{
    if ((pDevice != NULL) && (pDevice->pfnRead != NULL)) {
        pDevice->pfnRead(pDevice, pBuffer, length);
    }
}

/**
 * @brief  经由函数指针分发写调用
 * @param  pDevice 设备对象指针
 * @param  pBuffer 待写入数据
 * @param  length 写入长度
 * @return 无返回值
 */
void Device_Write(Device_T *pDevice, const uint8_t *pBuffer, uint16_t length)
{
    if ((pDevice != NULL) && (pDevice->pfnWrite != NULL)) {
        pDevice->pfnWrite(pDevice, pBuffer, length);
    }
}
