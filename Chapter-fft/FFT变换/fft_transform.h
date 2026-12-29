#ifndef __FFT_TRANSFORM_H
#define __FFT_TRANSFORM_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** 窗函数类型：抑制非整周期采样时的频谱泄漏 */
typedef enum __FFTWindowType_T
{
    FFT_WINDOW_RECTANGULAR = 0,
    FFT_WINDOW_HANN,
    FFT_WINDOW_HAMMING,
    FFT_WINDOW_BLACKMAN
} FFTWindowType_T;

/**
 * @brief  检查长度是否满足基二 FFT 要求（>=2 且为 2 的幂）
 * @param  length 数据点数
 * @return 1 满足；0 不满足
 */
int8_t FFT_IsPowerOfTwo(uint16_t length);
/**
 * @brief  对采样序列就地加窗，减少频谱泄漏
 * @param  samples 采样数组，函数内原地修改
 * @param  length 采样点数
 * @param  windowType 窗函数类型
 * @return 0 成功；负数表示参数无效
 */
int8_t FFT_ApplyWindow(float *samples, uint16_t length, FFTWindowType_T windowType);
/**
 * @brief  原地基二时间抽取 FFT 变换
 * @param  realPart 实部数组（输入输出）
 * @param  imaginaryPart 虚部数组（输入输出）
 * @param  length 点数，须为 2 的幂
 * @return 0 成功；负数表示参数无效
 */
int8_t FFT_Transform(float *realPart, float *imaginaryPart, uint16_t length);
/**
 * @brief  由复数频谱计算单边幅值谱
 * @param  realPart 频谱实部
 * @param  imaginaryPart 频谱虚部
 * @param  magnitude 幅值输出数组，容量至少为 length/2
 * @param  length FFT 点数
 * @return 0 成功；负数表示参数无效
 */
int8_t FFT_CalcMagnitude(const float *realPart, const float *imaginaryPart, float *magnitude, uint16_t length);
/**
 * @brief  把频点下标换算为实际频率（Hz）
 * @param  binIndex 频点下标
 * @param  sampleFrequency 采样频率（Hz）
 * @param  length FFT 点数
 * @return 对应频率；参数无效返回 0
 */
float FFT_GetBinFrequency(uint16_t binIndex, float sampleFrequency, uint16_t length);

#ifdef __cplusplus
}
#endif

#endif /* __FFT_TRANSFORM_H */
