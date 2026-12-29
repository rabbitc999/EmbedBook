#ifndef __PID_CONTROL_H
#define __PID_CONTROL_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** PID 工作模式：位置式直接给输出，增量式给输出增量 */
typedef enum __PIDMode_T
{
    PID_MODE_POSITIONAL = 0,
    PID_MODE_INCREMENTAL
} PIDMode_T;

/**
 * @brief PID 控制器状态：参数、限幅、积分累积与历史误差
 */
typedef struct __PIDController_T
{
    float kp;
    float ki;
    float kd;
    float sampleTime;
    float integral;
    float previousError;
    float earlierError;
    float previousOutput;
    float derivativeState;
    float derivativeFilterCoefficient;
    float integralMin;
    float integralMax;
    float outputMin;
    float outputMax;
    PIDMode_T mode;
} PIDController_T;

/**
 * @brief  设置工作模式与控制周期，并复位全部动态状态
 * @param  controller 控制器指针
 * @param  mode 位置式或增量式
 * @param  sampleTime 控制周期（秒），须为正数
 * @return 0 成功；负数表示参数无效
 */
int8_t PID_Init(PIDController_T *controller, PIDMode_T mode, float sampleTime);
/**
 * @brief  清空积分和误差历史，保留参数配置
 * @param  controller 控制器指针
 * @return 无返回值
 */
void PID_Reset(PIDController_T *controller);
/**
 * @brief  设置比例、积分、微分系数
 * @param  controller 控制器指针
 * @param  kp 比例系数
 * @param  ki 积分系数
 * @param  kd 微分系数
 * @return 0 成功；负数表示参数无效
 */
int8_t PID_SetTunings(PIDController_T *controller, float kp, float ki, float kd);
/**
 * @brief  分别设置积分项与总输出的上下限
 * @param  controller 控制器指针
 * @param  integralMin 积分下限
 * @param  integralMax 积分上限
 * @param  outputMin 输出下限
 * @param  outputMax 输出上限
 * @return 0 成功；负数表示参数无效
 */
int8_t PID_SetLimits(PIDController_T *controller, float integralMin, float integralMax, float outputMin, float outputMax);
/**
 * @brief  设置微分项的一阶低通滤波系数
 * @param  controller 控制器指针
 * @param  coefficient 滤波系数，范围 0~1
 * @return 0 成功；负数表示参数无效
 */
int8_t PID_SetDerivativeFilter(PIDController_T *controller, float coefficient);
/**
 * @brief  按当前设定值和反馈值计算一个控制周期的输出
 * @param  controller 控制器指针
 * @param  setpoint 目标值
 * @param  feedback 实际反馈值
 * @return 限幅后的控制输出
 */
float PID_Calculate(PIDController_T *controller, float setpoint, float feedback);

#ifdef __cplusplus
}
#endif

#endif /* __PID_CONTROL_H */
