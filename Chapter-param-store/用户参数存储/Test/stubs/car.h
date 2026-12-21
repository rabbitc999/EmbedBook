#ifndef __CAR_H
#define __CAR_H

#include <stdint.h>

/** 车轮索引：枚举末尾的 CAR_MAX_INDEX 用作数组长度占位 */
typedef enum __CarIndex_T
{
    CAR_INDEX_M1 = 0,
    CAR_INDEX_M2,
    CAR_INDEX_M3,
    CAR_INDEX_M4,
    CAR_MAX_INDEX /* 占位 */
} CarIndex_T;

/** 电机/编码器映射方式：正反向与空闲状态的组合 */
typedef enum __CarMapper_T
{
    CAR_MAPPER_NONE = 0,
    CAR_MAPPER_MA_POS,
    CAR_MAPPER_MA_NEG,
    CAR_MAPPER_MB_POS,
    CAR_MAPPER_MB_NEG,
    CAR_MAPPER_MC_POS,
    CAR_MAPPER_MC_NEG,
    CAR_MAPPER_MD_POS,
    CAR_MAPPER_MD_NEG,
    CAR_MAX_MAPPER_INDEX
} CarMapper_T;

/** 底盘类型：差速/麦克纳姆/全向/阿克曼等构型 */
typedef enum __ChassisType_T
{
    CHASSIS_TYPE_DIFFERENTIAL_2 = 0,
    CHASSIS_TYPE_DIFFERENTIAL_4,
    CHASSIS_TYPE_MECANUM,
    CHASSIS_TYPE_OMNI_4,
    CHASSIS_TYPE_OMNI_3,
    CHASSIS_TYPE_ACKERMANN,
    CHASSIS_TYPE_COUNT
} ChassisType_T;

/* PID 参数（与真实工程一致） */
/** PID 控制器参数：比例/积分/微分系数与输出、积分限幅 */
typedef struct __PidParam_T
{
    float Kp;
    float Ki;
    float Kd;
    float OutputLimit;
    float IntegralLimit;
} PidParam_T;

/* 测试桩仅包含 store.c 引用的成员 */
/** 小车运行控制对象：仅保留参数存储测试需要读写的字段 */
typedef struct __CarControl_T
{
    struct {
        float wheelBase;
        float remoteMaxSpeedX;
        float remoteMaxSpeedT;
        float wheelDiameter;
        PidParam_T pidLocationX;
        PidParam_T pidLocationY;
        PidParam_T pidYaw;
        PidParam_T pidMotorParam;
        uint32_t encoderPerRev;
        float slipK1;
        float slipK2;
        float slipTheta;
    } remote;

    struct {
        float frontAngleRange;
        float ultraSonicThreshold;
        float ctrlSpeedTGain;
    } avoidance;
} CarControl_T;

/** 全局小车控制对象，由 store_port_mock.c 定义 */
extern CarControl_T g_Car;

#endif /* __CAR_H */
