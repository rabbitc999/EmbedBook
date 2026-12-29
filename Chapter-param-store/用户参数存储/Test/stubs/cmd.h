#ifndef __CMD_H
#define __CMD_H

#include <stdint.h>

/** 串口数量，数组长度统一使用此宏避免硬编码 */
#define COM_COUNT 8
#define COM1 0
#define COM2 1
#define COM3 2
#define COM4 3
#define COM5 4
#define COM6 5
#define COM7 6

/** 命令模块运行参数：广播、解析模式与各串口广播周期 */
typedef struct __CmdControl_T
{
    uint8_t comBoardCast;
    uint8_t hexStrictMode;
    uint8_t receiveMode;
    uint16_t comBoardCastDeltaTime[COM_COUNT];
} CmdControl_T;

/** 全局命令控制对象，由 store_port_mock.c 定义 */
extern CmdControl_T g_CMD;

#endif /* __CMD_H */
