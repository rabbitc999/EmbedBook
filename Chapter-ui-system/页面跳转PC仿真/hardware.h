#ifndef __PAGE_SIM_HARDWARE_H
#define __PAGE_SIM_HARDWARE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* LCD 尺寸与字符尺寸（与菜单系统仿真保持一致） */
#define PAGE_SIM_WIDTH   240
#define PAGE_SIM_HEIGHT  300
#define PAGE_CHAR_W      8
#define PAGE_CHAR_H      16

/**
 * @brief 初始化LCD显示控制器
 * @return 无返回值
 */
void LCD_Init(void);

/**
 * @brief 清屏
 * @return 无返回值
 */
void LCD_Clear(void);

/**
 * @brief 在指定坐标显示字符串
 * @param x 横坐标
 * @param y 纵坐标
 * @param str 待显示的字符串
 * @return 无返回值
 */
void LCD_ShowString(uint16_t x, uint16_t y, const char *str);

/**
 * @brief 在指定坐标绘制一个 RGB565 像素
 * @param x 横坐标
 * @param y 纵坐标
 * @param rgb565 RGB565 颜色值
 * @return 无返回值
 */
void LCD_DrawPoint(uint16_t x, uint16_t y, uint16_t rgb565);

/**
 * @brief 在指定区域显示 RGB565 图像
 * @param x 左上角横坐标
 * @param y 左上角纵坐标
 * @param width 图像宽度
 * @param height 图像高度
 * @param pImage 指向 RGB565 像素数据的指针
 * @return 无返回值
 */
void LCD_ShowRGB565Image(uint16_t x, uint16_t y,
                         uint16_t width, uint16_t height,
                         const uint16_t *pImage);

#ifdef __cplusplus
}
#endif

#endif /* __PAGE_SIM_HARDWARE_H */
