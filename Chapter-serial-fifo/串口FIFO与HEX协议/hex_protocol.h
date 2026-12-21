#ifndef __HEX_PROTOCOL_H
#define __HEX_PROTOCOL_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** 单帧最大数据负载长度，接收端据此防止缓冲区越界 */
#define HEX_MAX_DATA_LEN   64u
/** 帧头首字节：连续收到 0x55 0xAA 才认为一帧开始 */
#define HEX_FRAME_HEAD1    0x55u
#define HEX_FRAME_HEAD2    0xAAu
#define HEX_FRAME_TAIL1    0xFFu
#define HEX_FRAME_TAIL2    0xFEu

/** HEX 命令回调：收到校验正确的完整帧后由表驱动分发 */
typedef void (*CmdHexCallback_T)(uint16_t comIndex,
                                 uint8_t commandId,
                                 uint8_t *pData,
                                 uint16_t dataLength);

/** 命令表节点：把命令 ID 映射到处理回调 */
typedef struct __CmdHexNode_T
{
    uint8_t commandId;
    CmdHexCallback_T callback;
} CmdHexNode_T;

/** 命令表：数组首地址加节点数量，便于遍历查找 */
typedef struct __CmdHexTable_T
{
    uint8_t count;
    CmdHexNode_T *pTable;
} CmdHexTable_T;

/** HEX 逐字节解析状态机：双帧头 + 长度 + 数据 + 校验 + 双帧尾 */
typedef enum __HexParserState_T
{
    HEX_STATE_WAIT_HEAD1 = 0,
    HEX_STATE_WAIT_HEAD2,
    HEX_STATE_WAIT_CMD,
    HEX_STATE_WAIT_LEN,
    HEX_STATE_WAIT_DATA,
    HEX_STATE_WAIT_CHECK,
    HEX_STATE_WAIT_TAIL1,
    HEX_STATE_WAIT_TAIL2
} HexParserState_T;

/** HEX 解析器上下文：保存当前状态、命令、负载与校验值 */
typedef struct __HexParser_T
{
    HexParserState_T state;
    uint8_t commandId;
    uint8_t data[HEX_MAX_DATA_LEN];
    uint16_t dataLength;
    uint16_t dataIndex;
    uint8_t checkCode;
} HexParser_T;

/**
 * @brief  复位解析器状态机，丢弃未完成的半帧
 * @param  pParser 解析器句柄
 * @return 无返回值
 */
void Hex_ParserReset(HexParser_T *pParser);

/**
 * @brief  向解析器输入一个字节，收满一帧且校验通过时查表并回调
 * @param  pParser 解析器句柄
 * @param  byte 新收到的字节
 * @param  pTable 命令回调表
 * @return 1 表示本字节使一帧接收完成；0 表示尚未收完
 */
uint8_t Hex_ParserFeed(HexParser_T *pParser,
                       uint8_t byte,
                       const CmdHexTable_T *pTable);

/**
 * @brief  按协议格式组装一帧 HEX 数据并填写校验和
 * @param  commandId 命令 ID
 * @param  pData 负载数据
 * @param  dataLength 负载长度
 * @param  pFrame 输出帧缓冲区
 * @param  frameCapacity 输出缓冲区容量
 * @return 帧长；空间不足返回 0
 */
uint16_t Hex_BuildFrame(uint8_t commandId,
                        const uint8_t *pData,
                        uint16_t dataLength,
                        uint8_t *pFrame,
                        uint16_t frameCapacity);

#ifdef __cplusplus
}
#endif

#endif /* __HEX_PROTOCOL_H */
