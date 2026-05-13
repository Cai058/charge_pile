/*
*********************************************************************************************************
*
*	模块名称 : BSP模块
*	文件名称 : bsp.h
*	说    明 : 这是底层驱动模块所有的h文件的汇总文件。 应用程序只需 #include bsp.h 即可，
*			  不需要#include 每个模块的 h 文件
*
*	Copyright (C), 2013-2014, 安富莱电子 www.armfly.com
*
*********************************************************************************************************
*/

#ifndef __INIT_H_
#define __INIT_H_

#define STM32_V5
//#define STM32_X4

/* 检查是否定义了开发板型号 */
#if !defined (STM32_V5) && !defined (STM32_X4)
	#error "Please define the board model : STM32_X4 or STM32_V5"
#endif

/* 定义 BSP 版本号 */
//#define __STM32F1_BSP_VERSION		"1.1"

/* 开关全局中断的宏 */
#define ENABLE_INT()	__set_PRIMASK(0)	/* 使能全局中断 */
#define DISABLE_INT()	__set_PRIMASK(1)	/* 禁止全局中断 */

/* 这个宏仅用于调试阶段排错 */
#define BSP_Printf		printf
//#define BSP_Printf(...)

#include "stm32f4xx.h"
//#include "NAND_STM32F4xx.h"
#include <stdio.h>
#include <string.h>



#ifndef TRUE
	#define TRUE  1
#endif

#ifndef FALSE
	#define FALSE 0
#endif

/* 通过取消注释或者添加注释的方式控制是否包含底层驱动模块 */
#include "bsp_cpu_flash.h"
#include "stm32f4flash.h"
#include "stm32f4xx_fmc.h"
#include "timer.h"
#include "transport.h" 
#include "led.h"
#include "bsp_dwt.h"
#include "usbh_bsp_msc.h"
#include "ReadConfig.h"	
#include "NetWorkHandle.h"
#include "NAND_STM32F4xx.h"///add  by hzl  05.11

extern nand_id_struct nand_id;

//函数声明

extern uint16_t g_TskBitAll ;///by cph 0630
extern uint8_t g_TskCreate_success ;///by cph 0512
extern void CheckUSBConect(void);
extern void SystemCoreClock_checkout(void);///by cph 0511
#endif

/***************************** 安富莱电子 www.armfly.com (END OF FILE) *********************************/
