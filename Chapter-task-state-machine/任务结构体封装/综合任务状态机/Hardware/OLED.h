#ifndef __OLED_H
#define __OLED_H

/**
 * @brief 初始化 OLED 屏幕并显示参数
 * @return 无返回值（void）
 */
void OLED_Init(void);
/**
 * @brief 清空 OLED 显存（全灭）
 * @return 无返回值（void）
 */
void OLED_Clear(void);
/**
 * @brief 在 OLED 指定行列显示一个字符
 * @param Line OLED 页行号
 * @param Column OLED 列地址
 * @param Char 待显示字符
 * @return 无返回值（void）
 */
void OLED_ShowChar(uint8_t Line, uint8_t Column, char Char);
/**
 * @brief 在 OLED 指定行列显示字符串
 * @param Line OLED 页行号
 * @param Column OLED 列地址
 * @param String 字符串首地址
 * @return 无返回值（void）
 */
void OLED_ShowString(uint8_t Line, uint8_t Column, char *String);
/**
 * @brief 在 OLED 指定行列显示无符号十进制数
 * @param Line OLED 页行号
 * @param Column OLED 列地址
 * @param Number 待显示/发送的数值
 * @param Length 长度
 * @return 无返回值（void）
 */
void OLED_ShowNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);
/**
 * @brief 在 OLED 指定行列显示带符号十进制数
 * @param Line OLED 页行号
 * @param Column OLED 列地址
 * @param Number 待显示/发送的数值
 * @param Length 长度
 * @return 无返回值（void）
 */
void OLED_ShowSignedNum(uint8_t Line, uint8_t Column, int32_t Number, uint8_t Length);
/**
 * @brief 在 OLED 指定行列显示十六进制数
 * @param Line OLED 页行号
 * @param Column OLED 列地址
 * @param Number 待显示/发送的数值
 * @param Length 长度
 * @return 无返回值（void）
 */
void OLED_ShowHexNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);
/**
 * @brief 在 OLED 指定行列显示二进制数
 * @param Line OLED 页行号
 * @param Column OLED 列地址
 * @param Number 待显示/发送的数值
 * @param Length 长度
 * @return 无返回值（void）
 */
void OLED_ShowBinNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);

#endif
