/**
  ******************************************************************************
  * @file    Project/STM32F10x_StdPeriph_Template/stm32f10x_it.h 
  * @author  MCD Application Team
  * @version V3.5.0
  * @date    08-April-2011
  * @brief   This file contains the headers of the interrupt handlers.
  ******************************************************************************
  * @attention
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************
  */ 

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __STM32F10x_IT_H
#define __STM32F10x_IT_H

#ifdef __cplusplus
 extern "C" {
#endif 

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */

/**
 * @brief 不可屏蔽中断(NMI)服务程序
 * @param 无
 * @return 无返回值
 */
void NMI_Handler(void);
/**
 * @brief 硬件错误中断服务程序
 * @param 无
 * @return 无返回值
 */
void HardFault_Handler(void);
/**
 * @brief 存储器管理错误中断服务程序
 * @param 无
 * @return 无返回值
 */
void MemManage_Handler(void);
/**
 * @brief 总线错误中断服务程序
 * @param 无
 * @return 无返回值
 */
void BusFault_Handler(void);
/**
 * @brief 用法错误中断服务程序
 * @param 无
 * @return 无返回值
 */
void UsageFault_Handler(void);
/**
 * @brief SVC 系统调用中断服务程序
 * @param 无
 * @return 无返回值
 */
void SVC_Handler(void);
/**
 * @brief 调试监视器中断服务程序
 * @param 无
 * @return 无返回值
 */
void DebugMon_Handler(void);
/**
 * @brief 可挂起系统调用(PendSV)中断服务程序
 * @param 无
 * @return 无返回值
 */
void PendSV_Handler(void);
/**
 * @brief 系统滴答定时器(SysTick)中断服务程序
 * @param 无
 * @return 无返回值
 */
void SysTick_Handler(void);

#ifdef __cplusplus
}
#endif

#endif /* __STM32F10x_IT_H */

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/
