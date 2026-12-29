#ifndef __DIGITAL_FILTER_H
#define __DIGITAL_FILTER_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** 滑动平均窗口容量上限 */
#define FILTER_MOVING_AVERAGE_MAX_LENGTH 32u
/** 中值滤波窗口容量上限，奇数保证存在唯一中值 */
#define FILTER_MEDIAN_MAX_LENGTH          9u

/** 滑动平均滤波器状态：循环缓冲 + 累加和，避免每次重算窗口总和 */
typedef struct __MovingAverageFilter_T
{
    float buffer[FILTER_MOVING_AVERAGE_MAX_LENGTH];
    float sum;
    uint16_t length;
    uint16_t index;
    uint16_t count;
} MovingAverageFilter_T;

/** 一阶低通滤波器状态：仅保留系数与上一次输出 */
typedef struct __FirstOrderLowPassFilter_T
{
    float coefficient;
    float output;
    uint8_t initialized;
} FirstOrderLowPassFilter_T;

/** 中值滤波器状态：窗口样本按写入顺序存放，排序在副本上进行 */
typedef struct __MedianFilter_T
{
    float buffer[FILTER_MEDIAN_MAX_LENGTH];
    uint16_t length;
    uint16_t index;
    uint16_t count;
} MedianFilter_T;

/** 一维卡尔曼滤波器状态：估计值、误差协方差与两类噪声参数 */
typedef struct __KalmanFilter_T
{
    float processNoise;
    float measurementNoise;
    float estimate;
    float errorCovariance;
    uint8_t initialized;
} KalmanFilter_T;

/**
 * @brief  初始化滑动平均滤波器，清空窗口并设定长度
 * @param  filter 滤波器句柄
 * @param  length 滑动窗口长度
 * @return 0 成功；负数表示参数无效
 */
int8_t Filter_MovingAverageInit(MovingAverageFilter_T *filter, uint16_t length);
/**
 * @brief  写入一个采样并返回滑动平均值
 * @param  filter 滤波器句柄
 * @param  input 当前采样值
 * @return 当前窗口平均值
 */
float Filter_MovingAverageUpdate(MovingAverageFilter_T *filter, float input);
/**
 * @brief  初始化一阶低通滤波器系数
 * @param  filter 滤波器句柄
 * @param  coefficient 新采样权重，范围 0~1
 * @return 0 成功；负数表示参数无效
 */
int8_t Filter_LowPassInit(FirstOrderLowPassFilter_T *filter, float coefficient);
/**
 * @brief  按 y += α(x-y) 更新一阶低通输出
 * @param  filter 滤波器句柄
 * @param  input 当前采样值
 * @return 滤波后的输出
 */
float Filter_LowPassUpdate(FirstOrderLowPassFilter_T *filter, float input);
/**
 * @brief  初始化中值滤波器，窗口长度须为奇数
 * @param  filter 滤波器句柄
 * @param  length 窗口长度
 * @return 0 成功；负数表示参数无效
 */
int8_t Filter_MedianInit(MedianFilter_T *filter, uint16_t length);
/**
 * @brief  写入采样并返回窗口中值，可抑制孤立尖峰干扰
 * @param  filter 滤波器句柄
 * @param  input 当前采样值
 * @return 当前窗口中值
 */
float Filter_MedianUpdate(MedianFilter_T *filter, float input);
/**
 * @brief  设置一维卡尔曼滤波器的噪声参数与初始状态
 * @param  filter 滤波器句柄
 * @param  processNoise 过程噪声协方差
 * @param  measurementNoise 测量噪声协方差
 * @param  initialEstimate 初始状态估计
 * @param  initialCovariance 初始估计误差协方差
 * @return 0 成功；负数表示参数无效
 */
int8_t Filter_KalmanInit(KalmanFilter_T *filter, float processNoise, float measurementNoise, float initialEstimate, float initialCovariance);
/**
 * @brief  用新测量值执行预测-更新两步卡尔曼滤波
 * @param  filter 滤波器句柄
 * @param  measurement 当前测量值
 * @return 更新后的状态估计
 */
float Filter_KalmanUpdate(KalmanFilter_T *filter, float measurement);

#ifdef __cplusplus
}
#endif

#endif /* __DIGITAL_FILTER_H */
