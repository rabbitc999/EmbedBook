#ifndef __DEVICE_H
#define __DEVICE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** 设备对象前向声明，便于操作函数指针引用自身类型 */
typedef struct __Device_T Device_T;

/** 初始化操作：相当于 C++ 虚函数表中的构造函数入口 */
typedef void (*DeviceInit_F)(Device_T *pSelf);
/** 读操作：把设备数据填入 pBuffer */
typedef void (*DeviceRead_F)(Device_T *pSelf,
                             uint8_t *pBuffer,
                             uint16_t length);
/** 写操作：把 pBuffer 中数据写入设备 */
typedef void (*DeviceWrite_F)(Device_T *pSelf,
                              const uint8_t *pBuffer,
                              uint16_t length);

/**
 * @brief 设备“基类”：函数指针表模拟虚函数，pPriv 指向子类私有数据
 */
typedef struct __Device_T
{
    DeviceInit_F pfnInit;
    DeviceRead_F pfnRead;
    DeviceWrite_F pfnWrite;
    void *pPriv;                 /* 私有数据 */
} Device_T;

/**
 * @brief  通过虚函数表调用具体设备的初始化
 * @param  pDevice 设备对象指针
 * @return 无返回值
 */
void Device_Init(Device_T *pDevice);
/**
 * @brief  通过统一接口读取设备数据
 * @param  pDevice 设备对象指针
 * @param  pBuffer 接收缓冲区
 * @param  length 读取长度
 * @return 无返回值
 */
void Device_Read(Device_T *pDevice, uint8_t *pBuffer, uint16_t length);
/**
 * @brief  通过统一接口向设备写入数据
 * @param  pDevice 设备对象指针
 * @param  pBuffer 待写入数据
 * @param  length 写入长度
 * @return 无返回值
 */
void Device_Write(Device_T *pDevice, const uint8_t *pBuffer, uint16_t length);

#ifdef __cplusplus
}
#endif

#endif /* __DEVICE_H */
