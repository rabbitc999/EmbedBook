#include "stm32f10x.h"
#include "Delay.h"
#include "LCD.h"
#include "LED.h"
#include "Serial.h"
#include "Timer.h"
#include "task.h"
#include "key.h"

// LED1 状态机的四个相位，其枚举值作为回调返回值中的"状态"字段
enum { S1, S2, S3, S4 };

uint32_t LED1_Task(uint16_t State, uint16_t TickCount);
uint32_t LED2_Task(uint16_t State, uint16_t TickCount);

/**
 * @brief LED1 状态机回调：按状态点/灭灯并返回下一状态与延时
 * @param State 当前用户状态字
 * @param TickCount 已累计的节拍数
 * @return 函数返回值（具体含义见实现）
 */
uint32_t LED1_Task(uint16_t State, uint16_t TickCount)
{
    switch(State)
    {
    case S1:
        {
            LED1_ON();
            // 打包"下一状态+维持时间"：调度器据低 16 位的毫秒数重新设定周期
            return TASK_RENTUN(S2, 400); // osTaskDelay(400)
        }
    case S2:
        {
            LED1_OFF();
            return TASK_RENTUN(S3, 200); // osTaskDelay(200)
        }
    case S3:
        {
            LED1_ON();
            // 800ms 长亮，与其他相位形成非对称的闪烁节奏
            return TASK_RENTUN(S4, 800);
        }
    case S4:
        {
            LED1_OFF();
            return TASK_RENTUN(S1, 100);
        }
    default:
        {
            return TASK_RENTUN(S1, 100);
        }
    }
}

/**
 * @brief LED2 回调：翻转 LED2 并采用默认周期
 * @param State 当前用户状态字
 * @param TickCount 已累计的节拍数
 * @return 函数返回值（具体含义见实现）
 */
uint32_t LED2_Task(uint16_t State, uint16_t TickCount)
{
    LED2_Turn();
    return 0;
}

/**
 * @brief 按键回调：检测按键下降沿并触发 LED2 单次任务
 * @param State 当前用户状态字
 * @param TickCount 已累计的节拍数
 * @return 函数返回值（具体含义见实现）
 */
uint32_t Key_Task(uint16_t State, uint16_t TickCount)
{
    // State 保存上次电平，只有"上一拍松开、这一拍按下"才算一次有效按键
    uint16_t CurrentState = KEY1_Get(), LastState = State;
    if (CurrentState == KEY_VOL_PRESSED && LastState == KEY_VOL_RELEASED)
    {
        // 按键触发 LED2 单次执行，执行完自动禁用
        Task_RunOnce(TASK_LED2);
    }
    // 返回 0 表示沿用默认周期，避免按键检测任务失步
    return TASK_RENTUN(CurrentState, TASK_RET_INTERVAL);
}

Task_T TaskList[MAX_TASK_COUNT] = {
    // 400ms 默认周期，首次可直接运行
    { LED1_Task, 400, TASK_DEFAULT_INIT },
    { LED2_Task, 500, TASK_DEFAULT_INIT },
    // 按键需快速响应，默认 20ms 轮询一次
    { Key_Task, 20, TASK_DEFAULT_INIT }
};

/**
 * @brief 主函数：初始化外设与任务调度器，随后进入主循环
 * @return 函数返回值（具体含义见实现）
 */
int main(void)
{
    LED_Init();
    Key_Init();
    // 先启动 1ms 节拍再绑定任务列表，避免中断早于初始化访问空表
    Timer_Init();
    Task_Init(TaskList);
    
    // 上电后先让 LED2 亮一次作为启动指示
    Task_RunOnce(TASK_LED2);
    
    while(1)
    {
        // 所有任务由主循环调用，中断里只做节拍标记
        Task_Loop();
    }
}

/**
 * @brief TIM6 更新中断服务程序：驱动系统节拍并清除中断标志
 * @return 无返回值（void）
 */
void TIM6_IRQHandler(void)  // 1ms中断
{
	if (TIM_GetITStatus(TIM6, TIM_IT_Update) == SET)
	{
        // 1ms 节拍：中断中只更新计数，不执行耗时回调
        Task_Tick();
		// 必须清更新标志，否则中断结束后会立刻重入
		TIM_ClearITPendingBit(TIM6, TIM_IT_Update);
	}
}
