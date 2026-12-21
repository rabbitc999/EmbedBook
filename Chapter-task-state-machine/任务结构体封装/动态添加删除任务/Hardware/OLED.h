#ifndef __OLED_H
#define __OLED_H

/**
 * @brief 初始化 OLED 屏幕并清屏
 * @param 无
 * @return 无返回值
 */
void OLED_Init(void);
/**
 * @brief 清屏（向全部显存写 0）
 * @param 无
 * @return 无返回值
 */
void OLED_Clear(void);
/**
 * @brief 在指定行列显示一个 ASCII 字符
 * @param Line 行号（1~4）
 * @param Column 列号（1~16）
 * @param Char 待显示字符
 * @return 无返回值
 */
void OLED_ShowChar(uint8_t Line, uint8_t Column, char Char);
/**
 * @brief 从指定位置开始显示字符串
 * @param Line 起始行号
 * @param Column 起始列号
 * @param String 待显示字符串
 * @return 无返回值
 */
void OLED_ShowString(uint8_t Line, uint8_t Column, char *String);
/**
 * @brief 显示定长无符号十进制数
 * @param Line 行号
 * @param Column 列号
 * @param Number 数值
 * @param Length 位数
 * @return 无返回值
 */
void OLED_ShowNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);
/**
 * @brief 显示带符号十进制数
 * @param Line 行号
 * @param Column 列号
 * @param Number 数值
 * @param Length 位数
 * @return 无返回值
 */
void OLED_ShowSignedNum(uint8_t Line, uint8_t Column, int32_t Number, uint8_t Length);
/**
 * @brief 显示定长十六进制数
 * @param Line 行号
 * @param Column 列号
 * @param Number 数值
 * @param Length 位数
 * @return 无返回值
 */
void OLED_ShowHexNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);
/**
 * @brief 显示定长二进制数
 * @param Line 行号
 * @param Column 列号
 * @param Number 数值
 * @param Length 位数
 * @return 无返回值
 */
void OLED_ShowBinNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);

#endif
