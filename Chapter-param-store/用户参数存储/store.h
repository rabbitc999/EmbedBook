#ifndef __BSP_STORE_H
#define __BSP_STORE_H

#include "bsp_system.h"
#include "bsp_qspi_w25q64.h"
#include "car.h"
#include "imu.h"
#include "cmd.h"

#include <string.h>

/** 参数文件魔数：读取时校验，防止把旧格式或 Flash 空白数据误当作有效参数 */
#define PARAM_MAGIC_NUMBER           0x20260426

#define PARAM_SAVE_CAR_CTRL_DATA     0x0001
#define PARAM_SAVE_SYSTEM_DATA       0x0002
#define PARAM_SAVE_AVOIDANCE_DATA    0x0004
#define PARAM_SAVE_COMMAND_DATA      0x0008
#define PARAM_SAVE_INFO_DATA         0x0010
#define PARAM_SAVE_BLUETOOTH_DATA    0x0020
#define PARAM_SAVE_ESP8266_DATA      0x0040
#define PARAM_SAVE_GUI_DATA          0x0080
#define PARAM_SAVE_LOC_X_PID_DATA    0x0100
#define PARAM_SAVE_LOC_Y_PID_DATA    0x0200
#define PARAM_SAVE_YAW_PID_DATA      0x0400
#define PARAM_SAVE_MOTOR_PID_DATA    0x0800
#define PARAM_SAVE_SLIP_DET_DATA     0x1000
#define PARAM_SAVE_MOTOR_MAPPER_DATA 0x2000
/** 位掩码：每一位代表一类参数，便于按需保存/恢复 */
#define PARAM_SAVE_ALL_DATA          0xFFFF /* 保存所有数据 */
#define PARAM_SAVE_STRUCTURE_DATA    0x0000 /* 保存结构体数据 */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 参数存储结构体：一次性写入 Flash 的完整配置快照
 * @note  首字段为魔数；结构体布局变化会破坏兼容性，修改字段需同步迁移工具
 */
typedef struct __ParamData_T
{
    /* 文件标识头 */
    uint32_t MagicNumber;

    /* 输出偏移和输入死区 */
    float car_InputDeadZone;

    /* 电池与蜂鸣器设置 */
    float system_BeepVoltage;
    int32_t system_VoltageCoff;
    uint8_t system_VoltageBeepFlag;
    uint8_t system_BeepEnableFlag;

    /* 底盘参数、车轮PID */
    float car_wheelBase;
    float car_MaxSpeedX;
    float car_MaxSpeedT;
    float car_wheelDiameter;
    PidParam_T car_pidLocationX;
    PidParam_T car_pidLocationY;
    PidParam_T car_pidYaw;
    PidParam_T car_pidMotor;
    ChassisType_T car_chassisType;
    uint32_t car_encoderPerRev;

    /* 电机-编码器映射 */
    CarMapper_T car_motorMapper[CAR_MAX_INDEX];
    CarMapper_T car_encoderMapper[CAR_MAX_INDEX];
    CarIndex_T car_useServoIndex;

    /* 外环控制参数 */
    uint8_t car_enableOuterLoop;                   /* 外环控制使能标志 */
    float car_motorIntSepThreshold[CAR_MAX_INDEX]; /* 积分分离阈值 */

    /* 串口信息广播 */
    uint8_t cmd_comBoardCast;

    /* 串口模式 */
    uint8_t cmd_hexStrictMode;
    uint8_t cmd_ReceiveMode;
    uint16_t cmd_boardCastDeltaTime[COM_COUNT];

    /* 外部设备选择 */
    uint8_t app_UseDevice;

    /* 串口硬件配置 */
    uint32_t uart_baudRate[COM_COUNT]; /* 波特率选项索引 */
    uint32_t uart_parity[COM_COUNT];   /* 奇偶校验 */
    uint32_t uart_stopBits[COM_COUNT]; /* 停止位 */

    /* 激光雷达与避障模式 */
    float lidar_frontBackAngleCheckThreshold;
    float lidar_sideAngleCheckThreshold;
    float avoidance_frontAngleRange;
    float avoidance_obstacleDistanceThreshold;
    float avoidance_ultraSonicThreshold;
    float avoidance_ctrlSpeedTGain;

    /* 打滑检测系数 */
    float car_slipK1;
    float car_slipK2;
    float car_slipTheta;

    /* 串口字符串数据接收模式 */
    uint8_t com_StringReceiveMode;

    /* 待机时间 */
    uint32_t pwr_standbyTime;

    /* 字符串参数 */
    char info_guiMainTitle[32];
    char info_guiMainWinProjectTitle[32];
    char info_guiMainWinProjectName[32];
    char info_guiMainWinExtraTitle[32];
    char info_guiMainWinExtraName[32];
    char info_guiMenuShowAnother[32];
    char info_guiMenuShowProject[32];
    char info_guiMenuShowVerision[32];
    char info_guiMenuShowOrganization1[32];
    char info_guiMenuShowOrganization2[32];
    char info_guiMenuShowExtraInfo[32];

    /* ESP8266参数 */
    char esp8266_wifiSsid[32];
    char esp8266_wifiPassword[32];
    char esp8266_protocol[5];
    char esp8266_serverIp[17];
    char esp8266_serverPort[6];
    char esp8266_serverLocalPort[6];
    char esp8266_clientId[32];
    char esp8266_mqttUser[32];
    char esp8266_mqttPass[32];

    /* 蓝牙参数 */
    char bluetooth_name[32];
    char bluetooth_pin[32];
    char bluetooth_role[9];

    /* GUI界面 */
    uint8_t gui_useNewUI;

    /* PCB版本信息 */
    char info_guiMenuShowPcbVersion[32];

    /* 电机控制模式 */
    uint8_t motor_controlMode;
    
    /* Lua代码程序自启动 */
    uint8_t lua_autoBootEnabled;
    char lua_autoBootPath[128];
} ParamData_T;

/**
 * @brief  初始化参数存储：从 Flash 读取并校验魔数，再同步到全局运行参数
 * @param  无
 * @return 无返回值
 */
void Param_Init(void);
/**
 * @brief  按类别把全局运行参数保存回 Flash
 * @param  saveFlags 需要保存的类别位掩码
 * @return 无返回值
 */
void Param_Save(uint16_t saveFlags);
/**
 * @brief  按类别把参数恢复为出厂默认值并立即保存
 * @param  saveFlags 需要恢复的类别位掩码
 * @return 无返回值
 */
void Param_LoadDefault(uint16_t saveFlags);
/**
 * @brief  从文件系统加载参数快照并同步到全局参数
 * @param  filePath 参数文件路径
 * @return 无返回值
 */
void Param_Load(char *filePath);
/**
 * @brief  将当前参数快照导出到文件系统
 * @param  filePath 输出文件路径
 * @return 无返回值
 */
void Param_Export(char *filePath);
/**
 * @brief  清空参数并恢复全部默认值
 * @param  无
 * @return 无返回值
 */
void Param_Clear(void);
/**
 * @brief  从外部参数结构体加载数据（校验魔数后同步）
 * @param  data 指向外部参数结构体的指针
 * @return 无返回值
 */
void Param_LoadFromData(ParamData_T *data);
/**
 * @brief  把当前参数快照导出到外部结构体
 * @param  data 接收数据的结构体指针
 * @return 无返回值
 */
void Param_ExportToData(ParamData_T *data);

/** 全局参数快照：运行时配置的唯一数据源 */
extern ParamData_T g_ParamData;
#ifdef __cplusplus
}
#endif

#endif
