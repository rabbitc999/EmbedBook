#include <stdio.h>
#include <string.h>
#include "device.h"
#include "timer.h"

static int s_FailCount = 0;

/**
 * @brief  打印测试结果并累计失败数
 * @param  ok 测试是否通过
 * @param  pName 测试名称
 * @return 无返回值
 */
static void Check(int ok, const char *pName)
{
    if (ok) {
        printf("[PASS] %s\n", pName);
    } else {
        printf("[FAIL] %s\n", pName);
        s_FailCount++;
    }
}

/* ---------- LED 设备 ---------- */
/** LED 子类私有数据：开关状态与初始化次数 */
typedef struct __LedPriv_T
{
    uint8_t state;      /* 0=off, 1=on */
    uint8_t initCount;
} LedPriv_T;

/**
 * @brief  LED 子类初始化：关闭 LED 并统计初始化次数
 * @param  pSelf 指向基类对象的指针，私有数据由 pPriv 取得
 * @return 无返回值
 */
static void Led_Init(Device_T *pSelf)
{
    LedPriv_T *pPriv = (LedPriv_T *)pSelf->pPriv;
    pPriv->state = 0u;
    pPriv->initCount++;
}

/**
 * @brief  LED 子类读操作：返回当前开关状态
 * @param  pSelf 基类对象指针
 * @param  pBuffer 状态接收缓冲区
 * @param  length 缓冲区长度
 * @return 无返回值
 */
static void Led_Read(Device_T *pSelf, uint8_t *pBuffer, uint16_t length)
{
    LedPriv_T *pPriv = (LedPriv_T *)pSelf->pPriv;
    if ((length > 0u) && (pBuffer != NULL)) {
        pBuffer[0] = pPriv->state;
    }
}

/**
 * @brief  LED 子类写操作：用首字节非 0 表示点亮，0 表示熄灭
 * @param  pSelf 基类对象指针
 * @param  pBuffer 控制数据
 * @param  length 数据长度
 * @return 无返回值
 */
static void Led_Write(Device_T *pSelf, const uint8_t *pBuffer, uint16_t length)
{
    LedPriv_T *pPriv = (LedPriv_T *)pSelf->pPriv;
    if ((length > 0u) && (pBuffer != NULL)) {
        pPriv->state = (pBuffer[0] != 0u) ? 1u : 0u;
    }
}

/**
 * @brief  LED“构造函数”：填写虚函数表并绑定私有数据
 * @param  pDevice 基类对象指针
 * @param  pPriv LED 私有数据指针
 * @return 无返回值
 */
static void LedDevice_Create(Device_T *pDevice, LedPriv_T *pPriv)
{
    pDevice->pfnInit = Led_Init;
    pDevice->pfnRead = Led_Read;
    pDevice->pfnWrite = Led_Write;
    pDevice->pPriv = pPriv;
}

/* ---------- UART 设备 ---------- */
/** UART 子类私有数据：最后写入字节与累计写入长度 */
typedef struct __UartPriv_T
{
    uint8_t lastByte;
    uint16_t writeCount;
} UartPriv_T;

/**
 * @brief  UART 子类初始化：清零统计信息
 * @param  pSelf 基类对象指针
 * @return 无返回值
 */
static void Uart_Init(Device_T *pSelf)
{
    UartPriv_T *pPriv = (UartPriv_T *)pSelf->pPriv;
    pPriv->lastByte = 0u;
    pPriv->writeCount = 0u;
}

/**
 * @brief  UART 子类读操作：返回最后一次写入的字节
 * @param  pSelf 基类对象指针
 * @param  pBuffer 接收缓冲区
 * @param  length 缓冲区长度
 * @return 无返回值
 */
static void Uart_Read(Device_T *pSelf, uint8_t *pBuffer, uint16_t length)
{
    UartPriv_T *pPriv = (UartPriv_T *)pSelf->pPriv;
    if ((length > 0u) && (pBuffer != NULL)) {
        pBuffer[0] = pPriv->lastByte;
    }
}

/**
 * @brief  UART 子类写操作：记录最后一字节并累计写入量
 * @param  pSelf 基类对象指针
 * @param  pBuffer 待写数据
 * @param  length 数据长度
 * @return 无返回值
 */
static void Uart_Write(Device_T *pSelf, const uint8_t *pBuffer, uint16_t length)
{
    UartPriv_T *pPriv = (UartPriv_T *)pSelf->pPriv;
    if ((length > 0u) && (pBuffer != NULL)) {
        pPriv->lastByte = pBuffer[length - 1u];
        pPriv->writeCount += length;
    }
}

/**
 * @brief  UART“构造函数”：把基类函数指针指向 UART 实现
 * @param  pDevice 基类对象指针
 * @param  pPriv UART 私有数据指针
 * @return 无返回值
 */
static void UartDevice_Create(Device_T *pDevice, UartPriv_T *pPriv)
{
    pDevice->pfnInit = Uart_Init;
    pDevice->pfnRead = Uart_Read;
    pDevice->pfnWrite = Uart_Write;
    pDevice->pPriv = pPriv;
}

/* 应用层：只依赖 Device_T，不关心具体设备 */
/**
 * @brief  应用层通过统一接口写数据，体现多态调用
 * @param  pDevice 设备对象指针
 * @param  pData 待写数据
 * @param  length 数据长度
 * @return 无返回值
 */
static void App_TransferData(Device_T *pDevice,
                             const uint8_t *pData,
                             uint16_t length)
{
    Device_Write(pDevice, pData, length);
}

/**
 * @brief  验证 LED/UART 对象可通过同一 Device_T 接口操作
 * @param  无
 * @return 无返回值
 */
static void Test_Device(void)
{
    LedPriv_T ledPriv;
    UartPriv_T uartPriv;
    Device_T ledDevice;
    Device_T uartDevice;
    uint8_t data[4] = { 1u, 2u, 3u, 0u };
    uint8_t value = 0u;

    LedDevice_Create(&ledDevice, &ledPriv);
    UartDevice_Create(&uartDevice, &uartPriv);

    Device_Init(&ledDevice);
    Device_Init(&uartDevice);

    App_TransferData(&ledDevice, data, 1u);
    Device_Read(&ledDevice, &value, 1u);
    Check(value == 1u, "设备对象：LED 通过统一接口被点亮");

    App_TransferData(&uartDevice, data, sizeof(data));
    Check(uartPriv.writeCount == 4u, "设备对象：UART 统一接口写入 4 字节");

    App_TransferData(&ledDevice, data + 3u, 1u);
    Device_Read(&ledDevice, &value, 1u);
    Check(value == 0u, "设备对象：LED 通过统一接口被关闭");
}

/**
 * @brief  验证定时器对象累计计时与超时标志一次性语义
 * @param  无
 * @return 无返回值
 */
static void Test_Timer(void)
{
    Timer_T *pTimer = Timer_Create();

    Timer_SetPeriod(pTimer, 500u);
    Check(Timer_IsExpired(pTimer) == 0u, "定时器对象：初始未超时");

    Timer_Tick(pTimer, 300u);
    Check(Timer_IsExpired(pTimer) == 0u, "定时器对象：300ms 未超时");

    Timer_Tick(pTimer, 200u);
    Check(Timer_IsExpired(pTimer) == 1u, "定时器对象：500ms 超时");
    Check(Timer_IsExpired(pTimer) == 0u, "定时器对象：标志查询后自动清除");
}

/**
 * @brief  运行设备对象与定时器对象的测试
 * @param  无
 * @return 0 全部通过；1 存在失败用例
 */
int main(void)
{
    Test_Device();
    Test_Timer();

    if (s_FailCount == 0) {
        printf("\n第5章代码示例测试全部通过\n");
        return 0;
    }
    printf("\n第5章代码示例测试失败 %d 项\n", s_FailCount);
    return 1;
}
