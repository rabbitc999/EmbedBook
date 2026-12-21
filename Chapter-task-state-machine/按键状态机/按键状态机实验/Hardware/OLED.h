#ifndef __OLED_H
#define __OLED_H

/**
 * @brief 初始化 OLED 显示屏
 * @param 无
 * @return 无返回值
 */
void OLED_Init(void);
/**
 * @brief 清屏
 * @param 无
 * @return 无返回值
 */
void OLED_Clear(void);
/**
 * @brief 在指定行列显示一个字符
 * @param 无
 * @return 无返回值
 */
void OLED_ShowChar(uint8_t Line, uint8_t Column, char Char);
/**
 * @brief 在指定行列显示字符串
 * @param 无
 * @return 无返回值
 */
void OLED_ShowString(uint8_t Line, uint8_t Column, char *String);
/**
 * @brief 显示无符号十进制数
 * @param 无
 * @return 无返回值
 */
void OLED_ShowNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);
/**
 * @brief 显示带符号十进制数
 * @param 无
 * @return 无返回值
 */
void OLED_ShowSignedNum(uint8_t Line, uint8_t Column, int32_t Number, uint8_t Length);
/**
 * @brief 显示十六进制数
 * @param 无
 * @return 无返回值
 */
void OLED_ShowHexNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);
/**
 * @brief 显示二进制数
 * @param 无
 * @return 无返回值
 */
void OLED_ShowBinNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);

#endif
