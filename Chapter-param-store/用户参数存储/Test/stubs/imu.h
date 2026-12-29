#ifndef __IMU_H
#define __IMU_H

#include <stdint.h>

/* store.c 引用的激光雷达状态 */
/** 雷达角度检查阈值：前后向与侧向分别配置 */
typedef struct __LidarState_T
{
    float frontBackAngleCheckThreshold;
    float sideAngleCheckThreshold;
} LidarState_T;

/** 全局雷达状态对象，由 store_port_mock.c 定义 */
extern LidarState_T g_LidarState;

#endif /* __IMU_H */
