#ifndef __CMD_PARSER_H
#define __CMD_PARSER_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* 参数与表容量 */
#define CMD_NAME_MAX          16u
#define CMD_LINE_MAX          128u
#define CMD_ARGS_MAX           8u
#define CMD_TABLE_CAP         16u
#define CMD_PARAM_TEXT_MAX     32u

/* 返回码 */
#define CMD_ERR_OK              0
#define CMD_ERR_EMPTY          -1
#define CMD_ERR_TOO_LONG       -2
#define CMD_ERR_TOO_MANY_ARGS  -3
#define CMD_ERR_TABLE_FULL     -4
#define CMD_ERR_NOT_FOUND      -5
#define CMD_ERR_EXEC           -6

/** 参数动态类型：按 token 内容自动识别，而非由调用方显式声明 */
typedef enum __ParamType_T
{
    PARAM_TYPE_NONE = 0,
    PARAM_TYPE_INT,       /* 整数，如 12、-3 */
    PARAM_TYPE_UINT,      /* 无符号整数，如 0x10、255 */
    PARAM_TYPE_FLOAT,     /* 浮点数，如 3.5、1e2 */
    PARAM_TYPE_STRING     /* 字符串，如 led、on */
} ParamType_T;

/* 动态类型参数：既保留原始字符串，也保留解析后的数值。
 * 三个数值字段刻意不放进联合体，因为 INT_PARAM 可能希望把
 * "3.9" 直接当 3 读取，而 FLOAT_PARAM 又希望把 "12" 当 12.0 读取。 */
/** 动态参数：原始文本 + 三种解释视图，便于 handler 按需取值 */
typedef struct __Param_T
{
    ParamType_T type;              /* 识别出的参数类型 */
    char text[CMD_PARAM_TEXT_MAX]; /* 原始字符串 */
    int32_t intValue;              /* 按整数解释 */
    uint32_t uintValue;            /* 按无符号整数解释 */
    float floatValue;              /* 按浮点数解释 */
} Param_T;

/* 在 handler 中读取参数的便捷宏：
 * INT_PARAM(argv, 1) 表示“把 argv[1] 当 int 读取” */
#define INT_PARAM(argv, index)   ((argv)[(index)].intValue)
#define UINT_PARAM(argv, index)  ((argv)[(index)].uintValue)
#define FLOAT_PARAM(argv, index) ((argv)[(index)].floatValue)
#define STR_PARAM(argv, index)   ((argv)[(index)].text)

/** 命令处理函数：argv[0] 为命令名，后续为已解析参数，返回错误码 */
typedef int8_t (*CmdHandler_F)(uint8_t argc, Param_T *argv);

/** 命令表项：名称、处理函数与占用标记 */
typedef struct __CmdItem_T
{
    char name[CMD_NAME_MAX];  /* 命令名 */
    CmdHandler_F handler;     /* 处理函数 */
    uint8_t used;             /* 是否已被注册 */
} CmdItem_T;

/** 命令解析器：线性探测哈希表，容量固定便于静态分配 */
typedef struct __CmdParser_T
{
    CmdItem_T table[CMD_TABLE_CAP]; /* 哈希表：线性探测 */
    uint8_t count;                  /* 已注册命令数 */
} CmdParser_T;

/**
 * @brief  清空命令表并复位计数器
 * @param  pParser 解析器句柄
 * @return CMD_ERR_OK 成功；CMD_ERR_EMPTY 参数为空
 */
int8_t Cmd_ParserInit(CmdParser_T *pParser);

/**
 * @brief  注册命令；同名命令会覆盖原处理函数
 * @param  pParser 解析器句柄
 * @param  pCmdName 命令名
 * @param  handler 处理函数
 * @return 错误码，见 CMD_ERR_* 定义
 */
int8_t Cmd_ParserRegister(CmdParser_T *pParser,
                          const char *pCmdName,
                          CmdHandler_F handler);

/**
 * @brief  切分命令行、识别参数类型并调用对应处理函数
 * @param  pParser 解析器句柄
 * @param  pLine 原始命令行文本（函数内部会拷贝到缓冲区后修改）
 * @return 错误码；处理函数的返回值原样透传
 */
int8_t Cmd_ParserRun(CmdParser_T *pParser, const char *pLine);

/**
 * @brief  把参数类型转换为便于打印的名称
 * @param  type 参数类型
 * @return 类型名字符串常量
 */
const char *Cmd_ParamTypeName(ParamType_T type);

#ifdef __cplusplus
}
#endif

#endif /* __CMD_PARSER_H */
