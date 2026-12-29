#ifndef _LCD_H
#define _LCD_H

#include "stm32f10x.h"

#include <stdint.h>

// 定义LCD方向枚举
typedef enum LCD_Direction
{
    LCD_Horizontal = 0,     // 水平
    LCD_RevHorizontal = 1,  // 水平反转
    LCD_Vertical = 2,       // 垂直
    LCD_RevVertical = 3     // 垂直反转
} LCD_Direction;

// 定义LCD方向枚举
typedef enum LCD_FontSize
{
    LCD_FontSize16 = 16,  // 1608，支持中文1616
    LCD_FontSize24 = 24,  // 2412
    LCD_FontSize32 = 32,  // 3216
} LCD_FontSize;

// 定义LCD方向枚举
typedef enum LCD_MonoFill
{
    LCD_Cover = 0,        // 覆盖模式
    LCD_Transparent = 1,  // 透明模式
} LCD_MonoFill;

// 定义LCD设备的宽度和高度
#define LCD_DEVICE 4  // 1为114屏幕（ST7789），2为154屏幕（ST7789），3为200屏幕（ST7789），4为240屏幕（ST7789），5为180屏幕（ST7735）

#if LCD_DEVICE == 1
#define LCD_DEVICE_HEIGHT 240
#define LCD_DEVICE_WIDTH  135
#elif LCD_DEVICE == 2
#define LCD_DEVICE_HEIGHT 240
#define LCD_DEVICE_WIDTH  240
#elif LCD_DEVICE == 3
#define LCD_DEVICE_HEIGHT 240
#define LCD_DEVICE_WIDTH  320
#elif LCD_DEVICE == 4
#define LCD_DEVICE_HEIGHT 240
#define LCD_DEVICE_WIDTH  320
#else
#define LCD_DEVICE_HEIGHT 128
#define LCD_DEVICE_WIDTH  160
#endif

// 定义常用颜色宏
#define LCD_WHITE       0xFFFF
#define LCD_BLACK       0x0000
#define LCD_BLUE        0x001F
#define LCD_BRED        0XF81F
#define LCD_RED         0xF800
#define LCD_MAGENTA     0xF81F
#define LCD_GREEN       0x07E0
#define LCD_CYAN        0x7FFF
#define LCD_YELLOW      0xFFE0
#define LCD_BROWN       0XBC40  // 棕色
#define LCD_GRAY        0X8430  // 灰色
#define LCD_DARK_BLUE   0X01CF  // 深蓝色
#define LCD_LIGHT_BLUE  0X7D7C  // 浅蓝色
#define LCD_GRAY_BLUE   0X5458  // 灰蓝色
#define LCD_LIGHT_GREEN 0X841F  // 浅绿色

// 函数声明
/**
 * @brief 初始化 LCD 控制器、SPI 与显示参数
 * @return 无返回值（void）
 */
void LCD_Init(void);
/**
 * @brief 设置 LCD 的显示方向（横竖屏及镜像）
 * @param Direction 显示方向
 * @return 无返回值（void）
 */
void LCD_SetDirection(LCD_Direction Direction);
/**
 * @brief 设置 LCD 背景颜色（RGB565）
 * @param Color RGB565 颜色值
 * @return 无返回值（void）
 */
void LCD_SetBackColor(uint16_t Color);
/**
 * @brief 设置 LCD 前景/绘图颜色（RGB565）
 * @param Color RGB565 颜色值
 * @return 无返回值（void）
 */
void LCD_SetPaintColor(uint16_t Color);
/**
 * @brief 设置 LCD 显示字号
 * @param Size 缓冲区容量或字号
 * @return 无返回值（void）
 */
void LCD_SetFontSize(LCD_FontSize Size);
/**
 * @brief 设置单色图的填充模式（覆盖或透明）
 * @param Fill 单色填充模式
 * @return 无返回值（void）
 */
void LCD_SetMonoFill(LCD_MonoFill Fill);
/**
 * @brief 在指定坐标绘制一个像素点
 * @param X X 方向坐标或底数
 * @param Y Y 方向坐标或指数
 * @return 无返回值（void）
 */
void LCD_DrawPoint(uint16_t X, uint16_t Y);
/**
 * @brief 在指定坐标显示一个字符
 * @param X X 方向坐标或底数
 * @param Y Y 方向坐标或指数
 * @param ShowChar 字符码
 * @return 无返回值（void）
 */
void LCD_ShowChar(uint16_t X, uint16_t Y, uint8_t ShowChar);
/**
 * @brief 在指定坐标显示字符串
 * @param X X 方向坐标或底数
 * @param Y Y 方向坐标或指数
 * @param String 字符串首地址
 * @return 无返回值（void）
 */
void LCD_ShowString(uint16_t X, uint16_t Y, const char *String);
/**
 * @brief 在指定坐标显示无符号十进制数
 * @param X X 方向坐标或底数
 * @param Y Y 方向坐标或指数
 * @param Number 待显示/发送的数值
 * @param Length 长度
 * @return 无返回值（void）
 */
void LCD_ShowNumber(uint16_t X, uint16_t Y, uint32_t Number, uint8_t Length);
/**
 * @brief 在指定坐标显示带符号十进制数
 * @param X X 方向坐标或底数
 * @param Y Y 方向坐标或指数
 * @param Number 待显示/发送的数值
 * @param Length 长度
 * @return 无返回值（void）
 */
void LCD_ShowSignedNumber(uint16_t X, uint16_t Y, int32_t Number, uint8_t Length);
/**
 * @brief 在指定坐标显示十六进制数
 * @param X X 方向坐标或底数
 * @param Y Y 方向坐标或指数
 * @param Number 待显示/发送的数值
 * @param Length 长度
 * @return 无返回值（void）
 */
void LCD_ShowHexNumber(int16_t X, int16_t Y, uint32_t Number, uint8_t Length);
/**
 * @brief 在指定坐标显示二进制数
 * @param X X 方向坐标或底数
 * @param Y Y 方向坐标或指数
 * @param Number 待显示/发送的数值
 * @param Length 长度
 * @return 无返回值（void）
 */
void LCD_ShowBinNumber(int16_t X, int16_t Y, uint32_t Number, uint8_t Length);
/**
 * @brief 在指定坐标显示浮点数
 * @param X X 方向坐标或底数
 * @param Y Y 方向坐标或指数
 * @param Number 待显示/发送的数值
 * @param IntLength 整数部分位数
 * @param FraLength 小数部分位数
 * @return 无返回值（void）
 */
void LCD_ShowFloatNumber(int16_t X, int16_t Y, float Number, uint8_t IntLength, uint8_t FraLength);
/**
 * @brief 显示 RGB565 彩色图像
 * @param X X 方向坐标或底数
 * @param Y Y 方向坐标或指数
 * @param Width 宽度
 * @param Height 高度
 * @param Image 图像数据指针
 * @return 无返回值（void）
 */
void LCD_ShowImage(uint16_t X, uint16_t Y, uint16_t Width, uint16_t Height, const uint8_t *Image);
/**
 * @brief 显示单色位图（按填充模式处理背景）
 * @param X X 方向坐标或底数
 * @param Y Y 方向坐标或指数
 * @param Width 宽度
 * @param Height 高度
 * @param Image 图像数据指针
 * @return 无返回值（void）
 */
void LCD_ShowMonoImage(uint16_t X, uint16_t Y, uint16_t Width, uint16_t Height, const uint8_t *Image);
/**
 * @brief 用指定颜色填充 LCD 上的矩形区域
 * @param StartX 起始 X 坐标
 * @param StartY 起始 Y 坐标
 * @param EndX 结束 X 坐标
 * @param EndY 结束 Y 坐标
 * @param Color RGB565 颜色值
 * @return 无返回值（void）
 */
void LCD_Fill(uint16_t StartX, uint16_t StartY, uint16_t EndX, uint16_t EndY, uint16_t Color);
/**
 * @brief 格式化输出到 LCD 指定坐标
 * @param X X 方向坐标或底数
 * @param Y Y 方向坐标或指数
 * @param String 字符串首地址
 * @param ... 参数 ...
 * @return 无返回值（void）
 */
void LCD_Printf(uint16_t X, uint16_t Y, const char *String, ...);
/**
 * @brief 以当前背景色清屏
 * @return 无返回值（void）
 */
void LCD_Clear(void);

// 绘图函数
/**
 * @brief 使用 Bresenham 算法绘制直线
 * @param X0 起点 X 坐标
 * @param Y0 起点 Y 坐标
 * @param X1 终点 X 坐标
 * @param Y1 终点 Y 坐标
 * @return 无返回值（void）
 */
void LCD_DrawLine(uint16_t X0, uint16_t Y0, uint16_t X1, uint16_t Y1);
/**
 * @brief 绘制矩形框
 * @param X X 方向坐标或底数
 * @param Y Y 方向坐标或指数
 * @param Width 宽度
 * @param Height 高度
 * @return 无返回值（void）
 */
void LCD_DrawRectangle(uint16_t X, uint16_t Y, uint16_t Width, uint16_t Height);
/**
 * @brief 绘制三角形边框
 * @param X0 起点 X 坐标
 * @param Y0 起点 Y 坐标
 * @param X1 终点 X 坐标
 * @param Y1 终点 Y 坐标
 * @param X2 第三个顶点 X 坐标
 * @param Y2 第三个顶点 Y 坐标
 * @return 无返回值（void）
 */
void LCD_DrawTriangle(uint16_t X0, uint16_t Y0, uint16_t X1, uint16_t Y1, uint16_t X2, uint16_t Y2);
/**
 * @brief 绘制多边形边框
 * @param vx 多边形顶点 X 坐标数组
 * @param vy 多边形顶点 Y 坐标数组
 * @param n 顶点/元素个数
 * @return 无返回值（void）
 */
void LCD_DrawPoly(uint16_t vx[], uint16_t vy[], int n);
/**
 * @brief 使用中点算法绘制圆
 * @param X X 方向坐标或底数
 * @param Y Y 方向坐标或指数
 * @param Radius 半径
 * @return 无返回值（void）
 */
void LCD_DrawCircle(uint16_t X, uint16_t Y, uint8_t Radius);
/**
 * @brief 绘制椭圆
 * @param X X 方向坐标或底数
 * @param Y Y 方向坐标或指数
 * @param A 椭圆长半轴
 * @param B 椭圆短半轴
 * @return 无返回值（void）
 */
void LCD_DrawEllipse(uint16_t X, uint16_t Y, uint8_t A, uint8_t B);
/**
 * @brief 绘制圆弧
 * @param X X 方向坐标或底数
 * @param Y Y 方向坐标或指数
 * @param Radius 半径
 * @param StartAngle 起始角度
 * @param EndAngle 终止角度
 * @return 无返回值（void）
 */
void LCD_DrawArc(uint16_t X, uint16_t Y, uint8_t Radius, int16_t StartAngle, int16_t EndAngle);

// 定义一个结构体，用于存储LCD设备的相关参数
struct _LCD
{
    LCD_Direction Direction;  // 显示方向
    LCD_FontSize FontSize;    // 字体大小
    LCD_MonoFill MonoFill;    // 单色覆盖
    uint16_t Height;          // 显示高度
    uint16_t Width;           // 显示宽度
    uint16_t BackColor;       // 背景颜色
    uint16_t PaintColor;      // 绘图颜色
};

extern struct _LCD LCD;

#endif  // _LCD_H
