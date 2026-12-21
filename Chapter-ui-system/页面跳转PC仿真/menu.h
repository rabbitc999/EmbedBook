/**
 * 单片机环境的特殊性：
 * 1. 使用malloc/free会造成内存碎片
 * 2. 使用c++会导致程序的不稳定性
 * 3. 使用LVGL的大型UI库并不适合于新手
 *
 * 菜单分为几个文件：
 * 1. menu_port.c/h 目的是定义菜单的接口函数
 * 2. menu.c/h      目的是定义菜单的主操作方法
 * 3. menu_user.c/h 目的是定义用户创建菜单的过程
 *
 * 本项目解决的痛点：菜单的静态创建，使用缓冲区
 *
 * 作者：糖糖爱吹泡泡
 */

#ifndef __MENU_H
#define __MENU_H

//**********************************************************************************************
//********************************************头文件********************************************
//**********************************************************************************************
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include <time.h>
#include <assert.h>

#ifdef __cplusplus
extern "C" {
#endif

//**********************************************************************************************
//********************************************宏定义********************************************
//**********************************************************************************************

// 标志位说明定义
#define ENABLE 1
#define DISABLE 0

// UI信息
#define UI_SIZE_WIDTH            240       // UI显示宽度
#define UI_SIZE_HEIGHT           300       // UI显示高度
#define UI_LINE_INTERVAL         20        // UI每一行显示间隔
#define UI_CHAR_SIZE_WIDTH       8         // ASCII字符的显示宽度
#define UI_CHAR_SIZE_HEIGHT      16        // ASCII字符的显示高度

// 外围硬件信息
#define UI_KEYNUM                6         // 按键个数
#define UI_HAVE_ENCODER          0         // 是否有编码器

// 菜单空间分配
#define UI_MENU_STACK_SIZE       4         // 菜单调用栈
#define UI_MENU_BUFFER_SIZE      4096      // 菜单缓冲区大小 (字节)

// 菜单上的显示字符串
#define UI_MENU_ITEM_CHOOSE_STR      "->"      // 项目选中
#define UI_MENU_ITEM_NOT_CHOOSE_STR  "- "      // 项目未选中
#define UI_MENU_ITEM_CHOOSE_STR_LEN  2         // 项目选中/未选中字符串的长度
#define UI_MENU_JUMP_ITEM_STR        "[跳转]"  // 跳转项目显示的字符串
#define UI_MENU_JUMP_ITEM_STR_LEN    6         // 跳转项目字符串长度
#define UI_MENU_EXIT_ITEM_STR        "[退出]"  // 退出项目显示的字符串
#define UI_MENU_EXIT_ITEM_STR_LEN    6         // 退出项目字符串长度
#define UI_MENU_FUNC_ITEM_STR        "[功能]"  // 函数项目显示的字符串
#define UI_MENU_FUNC_ITEM_STR_LEN    6         // 函数项目字符串长度
#define UI_MENU_RADIO_NONE_STR       "[ ]"     // 单选项目显示的未选中字符串
#define UI_MENU_RADIO_SEL_STR        "[*]"     // 单选项目显示的选中字符串
#define UI_MENU_RADIO_STR_LEN        3         // 单选项目显示的字符串长度
#define UI_MENU_CHECK_NONE_STR       "[ ]"     // 多选项目显示的未选中字符串
#define UI_MENU_CHECK_SEL_STR        "[+]"     // 多选项目显示的选中字符串
#define UI_MENU_CHECK_STR_LEN        3         // 多选项目显示的字符串长度
#define UI_MENU_SPEARATE_CHAR        '-'       // 菜单分隔显示的字符
#define UI_MENU_VALUE_LEN            8         // 值数据长度 (包括符号)
#define UI_MENU_EDIT_MODE_STR        "数值>"   // 编辑模式字符串
#define UI_MENU_ITEM_MODE_STR        "项目>"   // 项目模式字符串
#define UI_MENU_MODE_STR_LEN         5         // 模式字符串的长度
#define UI_UNIT_MA_STR               "<01.00F" // 单位A显示字符串
#define UI_UNIT_MB_STR               "<10.00F" // 单位B显示字符串
#define UI_UNIT_MC_STR               "<00.10F" // 单位C显示字符串
#define UI_UNIT_MD_STR               "<00.01F" // 单位D显示字符串
#define UI_UNIT_STR_LEN              7         // 单位字符串的长度
#define UI_UNIT_MA_UNIT              01.00f    // 单位A步进值 (A/B为整数)
#define UI_UNIT_MB_UNIT              10.00f    // 单位B步进值
#define UI_UNIT_MC_UNIT              00.10f    // 单位C步进值 (C/D为小数)
#define UI_UNIT_MD_UNIT              00.01f    // 单位D步进值

// 系统生成宏定义
#define UI_MAX_CHAR_LINE             (UI_SIZE_HEIGHT / UI_LINE_INTERVAL)
#define UI_TypeTran(SRC,T)           *(T*)&SRC
#define UI_TypeTranPtr(SRC,T)        (T*)SRC

//**********************************************************************************************
//*******************************************类型定义*******************************************
//**********************************************************************************************

/**
 * @brief 按键键码枚举：用字符值表示菜单系统识别的各类按键
 */
// 0. 按键宏定义
enum UI_KEY_SEL
{
    UI_KEY_NONE = '\0',
    UI_KEY_ENTER = 'Q',
    UI_KEY_EXIT = 'A',
    UI_KEY_ITEM_UP = 'W',
    UI_KEY_ITEM_DOWN = 'S',
    UI_KEY_VAL_UP = 'E',
    UI_KEY_VAL_DOWN = 'D',
};

/**
 * @brief 数值项目的数据类型枚举：决定数值修改时按整数还是浮点数处理
 */
// 1.枚举定义
typedef enum __UI_MenuChangeValueType
{
    UI_TYPE_INT,
    UI_TYPE_FLOAT
} UI_MenuChangeValueType;

/**
 * @brief 数值项目的修改单位枚举：不同单位对应不同的步进值
 */
typedef enum __UI_MenuChangeUnit
{
    UI_UNIT_MA,
    UI_UNIT_MB,
    UI_UNIT_MC,
    UI_UNIT_MD
} UI_MenuChangeUnit;

/**
 * @brief 菜单系统核心结构体的前向声明，便于结构体间互相引用指针
 */
// 2.类型定义
struct _UI_MenuItem;
struct _UI_Menu;
struct _UI_MenuItemListNode;
struct _UI_MenuListNode;
struct _UI_Driver;
typedef struct _UI_MenuItem UI_MenuItem;
typedef struct _UI_Menu UI_Menu;
typedef struct _UI_MenuItemListNode UI_MenuItemListNode;
typedef struct _UI_MenuListNode UI_MenuListNode;
typedef struct _UI_Driver UI_Driver;

/**
 * @brief 菜单函数事件回调类型：带键码参数，用于界面绘制和数值修改等场景
 * @param sender 触发事件的菜单项
 * @param inputKey 当前输入的键码
 */
// 菜单函数事件
typedef void (*UI_FuncEvent)(UI_MenuItem* sender, int16_t inputKey);

/**
 * @brief 菜单无参事件回调类型：用于进入/退出等只需通知的场景
 * @param sender 触发事件的菜单项
 */
typedef void (*UI_Event)(UI_MenuItem* sender);

/**
 * @brief 菜单项基类：描述一个选项的标题、事件回调及其具体类型数据
 */
struct _UI_MenuItem                  // 所有菜单项目的类
{
    const char* ItemTitle;           // 选项标题字符串
    UI_Menu* BaseMenu;               // 基于的父菜单

    UI_FuncEvent DrawDetail;
    UI_FuncEvent Change;
    UI_Event Enter;
    UI_Event Exit;

    /**
     * @brief 菜单项子类型数据联合：按项目类型共用同一块存储空间
     */
    union _ChildUnion
    {
        UI_Menu* Jump;                   // 需要跳转的菜单
        UI_FuncEvent Func;               // 需要进入的函数
        uint32_t* BindPtr;               // 菜单变量绑定

        /**
         * @brief 数值项目参数：绑定变量及允许的修改范围
         */
        struct _ValueItem
        {
            uint32_t* BindPtr;               // 菜单变量绑定
            uint32_t Min;                    // 修改下限
            uint32_t Max;                    // 修改上限
            UI_MenuChangeValueType Type;     // 变量修改类型
        } Value;

        /**
         * @brief 单选项目参数：绑定变量及表示选中状态的成立值
         */
        struct _ChooseItem
        {
            uint32_t* BindPtr;               // 菜单变量绑定
            int32_t Establish;               // 选择成立值
        } Choose;
    } Union;
};

/**
 * @brief 菜单项双向链表节点：记录项目指针及其在菜单中的索引
 */
struct _UI_MenuItemListNode           // 项目链表节点
{
    UI_MenuItem* Item;                // 当前项目
    UI_MenuItemListNode* pNext;       // 下一个项目
    UI_MenuItemListNode* pPrev;       // 上一个项目
    uint16_t Index;                   // 菜单所在的索引
};

/**
 * @brief 菜单对象：管理一个页面的项目链表及当前显示/选中位置
 */
struct _UI_Menu                              // 菜单
{
    const char* MenuTitle;                   // 选项标题字符串
    UI_MenuItemListNode* MenuItemList;       // 菜单列表
    UI_Driver* BaseUI;                        // 基于的父界面

    UI_MenuItemListNode* StartItemNode;      // 选项列表开始显示的项目节点
    UI_MenuItemListNode* SelectItemNode;     // 选项列表选中显示的项目节点

    uint16_t ItemCount;                      // 项目个数
    uint16_t CurrentIndex;                   // 当前项目索引
};

/**
 * @brief 菜单单向链表节点：把多个菜单按创建顺序串接起来
 */
struct _UI_MenuListNode             // 菜单链表节点
{
    UI_Menu* Item;                  // 当前项目
    UI_MenuListNode* pNext;         // 下一个项目
};

/**
 * @brief UI驱动器：集中管理菜单栈、静态缓冲区、绘图状态与运行回调
 */
struct _UI_Driver                            // UI驱动器
{
    uint16_t MenuBufferTop;                  // 菜单缓冲区使用的大小

    uint8_t MenuCount;                       // 菜单数目
    uint8_t StackTop;                        // 栈顶
    uint8_t UpdateAllFlag;                   // 所有项目更新标志
    uint8_t UpdateValueFlag;                 // 数值更新标志
    uint8_t ValueFlag;                       // 数字修改模式标志
    uint8_t FunctionRunFlag;                 // 执行函数标志
    uint8_t LastFunctionRunFlag;             // 上次执行函数标志
    uint8_t ChangeUnit;                      // 修改单位值

    UI_FuncEvent MainUI;                     // 主界面的函数
    UI_FuncEvent RunningFun;                 // 运行的函数

    UI_MenuListNode* MenuList;               // 菜单列表 (第0个为初始调用菜单)
    UI_Menu* MenuStack[UI_MENU_STACK_SIZE];  // 菜单栈
    uint8_t MenuBuffer[UI_MENU_BUFFER_SIZE]; // 菜单缓冲区
};

/**
 * @brief 菜单事件类型枚举：用于向用户回调查询进入/退出及修改事件的响应
 */
typedef enum __MenuEvent
{
    UI_MENU_EVENT_ENTER,  // 进入事件，返回 ENABLE/DISENABLE
    UI_MENU_EVENT_EXIT,   // 退出事件，返回 ENABLE/DISENABLE
    UI_MENU_EVENT_VALUE,  // 数值修改事件，返回修改偏移量
    UI_MENU_EVENT_ITEM,   // 项目修改事件，返回修改偏移量
} MenuEvent;

//**********************************************************************************************
//*******************************************函数定义*******************************************
//**********************************************************************************************

/**
 * @brief 初始化UI驱动器并绑定主界面绘制函数
 * @param pthis 待初始化的UI驱动器
 * @param mainUI 主界面绘制回调
 * @return 无返回值
 */
// 菜单的操作函数 (用户调用)
void UI_StartInit(UI_Driver* pthis, UI_FuncEvent mainUI);

/**
 * @brief 结束UI初始化，准备进入菜单运行流程
 * @param pthis 已初始化的UI驱动器
 * @return 无返回值
 */
void UI_EndInit(UI_Driver* pthis);

/**
 * @brief 停止当前正在运行的界面函数
 * @param pDirver UI驱动器
 * @return 无返回值
 */
void UI_StopRunFunc(UI_Driver* pDirver);

/**
 * @brief 菜单系统主运行函数，按帧处理按键与界面切换
 * @param pDirver UI驱动器
 * @return 无返回值
 */
void UI_Run(UI_Driver* pDirver);

// UI的读取与保存变量 (菜单UI或用户调用)
/**
 * @brief 请求保存指定的数值变量
 * @param val 指向待保存变量的指针
 * @return 无返回值
 */
void UI_Save(uint32_t* val);

/**
 * @brief 重新读取外部存储中的数值变量到绑定变量
 * @return 无返回值
 */
void UI_Read(void);

// UI的运行与循环函数 (用户调用)
/**
 * @brief 初始化UI所需的硬件与内部状态
 * @return 无返回值
 */
void UI_Init(void);

/**
 * @brief 执行一次UI循环，驱动主界面与菜单运行
 * @return 无返回值
 */
void UI_While(void);

// 菜单的添加 (用户调用)
/**
 * @brief 创建一个新的菜单并挂接到菜单链表
 * @param pthis UI驱动器
 * @param menuTitle 新菜单标题
 * @return 新建的菜单对象指针
 */
UI_Menu* UI_AddMenu(UI_Driver* pthis, const char* menuTitle);

// 菜单项的添加 (用户调用)
/**
 * @brief 添加跳转菜单项
 * @param pMenu 目标菜单
 * @param itemTitle 项目标题
 * @param jumpMenu 按下后要跳转的菜单
 * @return 无返回值
 */
void UI_MenuAddJumpItem(UI_Menu* pMenu, const char* itemTitle, UI_Menu* jumpMenu);

/**
 * @brief 添加退出菜单项
 * @param pMenu 目标菜单
 * @param itemTitle 项目标题
 * @return 无返回值
 */
void UI_MenuAddExitItem(UI_Menu* pMenu, const char* itemTitle);

/**
 * @brief 添加函数菜单项
 * @param pMenu 目标菜单
 * @param itemTitle 项目标题
 * @param jumpFunction 按下后执行的函数回调
 * @return 无返回值
 */
void UI_MenuAddFuncItem(UI_Menu* pMenu, const char* itemTitle, UI_FuncEvent jumpFunction);

/**
 * @brief 添加整型数值菜单项
 * @param pMenu 目标菜单
 * @param itemTitle 项目标题
 * @param bindValPtr 绑定的整型变量指针
 * @param valueMin 允许修改的最小值
 * @param valueMax 允许修改的最大值
 * @return 无返回值
 */
void UI_MenuAddValueItem_Int(UI_Menu* pMenu, const char* itemTitle, int32_t* bindValPtr, int32_t valueMin, int32_t valueMax);

/**
 * @brief 添加浮点型数值菜单项
 * @param pMenu 目标菜单
 * @param itemTitle 项目标题
 * @param bindValPtr 绑定的浮点变量指针
 * @param valueMin 允许修改的最小值
 * @param valueMax 允许修改的最大值
 * @return 无返回值
 */
void UI_MenuAddValueItem_Float(UI_Menu* pMenu, const char* itemTitle, float* bindValPtr, float valueMin, float valueMax);

/**
 * @brief 添加单选菜单项
 * @param pMenu 目标菜单
 * @param itemTitle 项目标题
 * @param bindValPtr 绑定的变量指针
 * @param establishValue 表示选中成立的变量值
 * @return 无返回值
 */
void UI_MenuAddChooseItem(UI_Menu* pMenu, const char* itemTitle, int32_t* bindValPtr, int32_t establishValue);

/**
 * @brief 添加多选（开关）菜单项
 * @param pMenu 目标菜单
 * @param itemTitle 项目标题
 * @param bindValPtr 绑定的变量指针
 * @return 无返回值
 */
void UI_MenuAddSelectItem(UI_Menu* pMenu, const char* itemTitle, int32_t* bindValPtr);

// 接口函数定义
/**
 * @brief 初始化UI依赖的底层硬件
 * @return 无返回值
 */
void UI_HardwareInit(void);

/**
 * @brief 清空显示缓冲区
 * @return 无返回值
 */
void UI_Clear(void);

/**
 * @brief 在指定坐标显示字符串
 * @param x 显示起始横坐标
 * @param y 显示起始纵坐标
 * @param str 待显示的字符串
 * @return 无返回值
 */
void UI_ShowString(uint16_t x, uint16_t y, const char* str);

/**
 * @brief 在指定坐标显示整型数值
 * @param x 显示起始横坐标
 * @param y 显示起始纵坐标
 * @param num 待显示的整数
 * @return 无返回值
 */
void UI_ShowInt(uint16_t x, uint16_t y, int32_t num);

/**
 * @brief 在指定坐标显示浮点数值
 * @param x 显示起始横坐标
 * @param y 显示起始纵坐标
 * @param num 待显示的浮点数
 * @return 无返回值
 */
void UI_ShowFloat(uint16_t x, uint16_t y, float num);

/**
 * @brief 扫描按键并返回键值
 * @return 当前按键的键码，无按键时返回 UI_KEY_NONE
 */
uint8_t UI_KeyScan(void);

/**
 * @brief 获取经过处理的当前按键值
 * @return 当前有效的按键值
 */
uint8_t UI_GetKeyValue(void);

/**
 * @brief 查询用户回调对指定菜单事件的处理结果
 * @param event 待查询的菜单事件
 * @return 事件处理结果（偏移量或使能标志），-1 表示未处理
 */
int8_t UI_GetKeyEvent(MenuEvent event);

// 外部变量定义
extern uint8_t UI_FlushFlag;

// 菜单项创建定义
/**
 * @brief 菜单项基类的通用键值变化处理
 * @param pthis 当前菜单项
 * @param delta 变化量（正负表示方向）
 * @return 无返回值
 */
void UI_BaseItemChange(UI_MenuItem* pthis, int16_t delta);

/**
 * @brief 菜单项基类的通用退出处理
 * @param pthis 当前菜单项
 * @return 无返回值
 */
void UI_BaseItemExit(UI_MenuItem* pthis);

/**
 * @brief 绘制跳转菜单项的详细信息
 * @param pthis 当前菜单项
 * @param line 该菜单项所在的行号
 * @return 无返回值
 */
void UI_JumpItemDrawDetail(UI_MenuItem* pthis, int16_t line);

/**
 * @brief 处理跳转菜单项的进入事件
 * @param pthis 当前菜单项
 * @return 无返回值
 */
void UI_JumpItemEnter(UI_MenuItem* pthis);

/**
 * @brief 绘制退出菜单项的详细信息
 * @param pthis 当前菜单项
 * @param line 该菜单项所在的行号
 * @return 无返回值
 */
void UI_ExitItemDrawDetail(UI_MenuItem* pthis, int16_t line);

/**
 * @brief 处理退出菜单项的进入事件
 * @param pthis 当前菜单项
 * @return 无返回值
 */
void UI_ExitItemEnter(UI_MenuItem* pthis);

/**
 * @brief 绘制函数菜单项的详细信息
 * @param pthis 当前菜单项
 * @param line 该菜单项所在的行号
 * @return 无返回值
 */
void UI_FuncItemDrawDetail(UI_MenuItem* pthis, int16_t line);

/**
 * @brief 处理函数菜单项的进入事件
 * @param pthis 当前菜单项
 * @return 无返回值
 */
void UI_FuncItemEnter(UI_MenuItem* pthis);

/**
 * @brief 绘制数值菜单项的详细信息
 * @param pthis 当前菜单项
 * @param line 该菜单项所在的行号
 * @return 无返回值
 */
void UI_ValueItemDrawDetail(UI_MenuItem* pthis, int16_t line);

/**
 * @brief 处理数值菜单项的进入事件（切换到数值编辑模式）
 * @param pthis 当前菜单项
 * @return 无返回值
 */
void UI_ValueItemEnter(UI_MenuItem* pthis);

/**
 * @brief 处理数值菜单项的退出事件（保存修改结果）
 * @param pthis 当前菜单项
 * @return 无返回值
 */
void UI_ValueItemExit(UI_MenuItem* pthis);

/**
 * @brief 按当前步长修改数值菜单项绑定的变量
 * @param pthis 当前菜单项
 * @param delta 变化量（正负表示增减方向）
 * @return 无返回值
 */
void UI_ValueItemChange(UI_MenuItem* pthis, int16_t delta);

/**
 * @brief 绘制单选菜单项的详细信息
 * @param pthis 当前菜单项
 * @param line 该菜单项所在的行号
 * @return 无返回值
 */
void UI_ChooseItemDrawDetail(UI_MenuItem* pthis, int16_t line);

/**
 * @brief 处理单选菜单项的进入事件
 * @param pthis 当前菜单项
 * @return 无返回值
 */
void UI_ChooseItemEnter(UI_MenuItem* pthis);

/**
 * @brief 处理单选菜单项的退出事件
 * @param pthis 当前菜单项
 * @return 无返回值
 */
void UI_ChooseItemExit(UI_MenuItem* pthis);

/**
 * @brief 绘制多选菜单项的详细信息
 * @param pthis 当前菜单项
 * @param line 该菜单项所在的行号
 * @return 无返回值
 */
void UI_SelectItemDrawDetail(UI_MenuItem* pthis, int16_t line);

/**
 * @brief 处理多选菜单项的进入事件
 * @param pthis 当前菜单项
 * @return 无返回值
 */
void UI_SelectItemEnter(UI_MenuItem* pthis);

/**
 * @brief 处理多选菜单项的退出事件
 * @param pthis 当前菜单项
 * @return 无返回值
 */
void UI_SelectItemExit(UI_MenuItem* pthis);

#ifdef __cplusplus
};
#endif

#endif
