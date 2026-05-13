#ifndef __TASKDEBUGUART_H
#define __TASKDEBUGUART_H

#include "eeprom.h"
#include "2GModuleHandle.h"
#include "usbh_bsp_msc.h"
#include "485uart.h"
#include "PCF8563_driver.h"
#include "string.h"
#include "led.h"
#include "timer.h"
#include "NAND_STM32F4xx.h"
#include "meterHandle.h"
#include "eepromHandle.h"
#include "OpenNumTest.h"
#include "math.h"


/*宏定义*/	
#define MCTDWRITE	0x00
#define MCTDDELETE	0xFF
	
#define PQGAIN		0xFFD3
#define ANGLE_REGULAR_VALUE 113.778f
	
#define TESTALLBOARD	0x20
#define TESTSMALLBOARD	0x21
#define TESTBAREBOARD	0x22

/*提供给外部的变量*/
extern int NandFlash_format(void);///by cph 0723
extern __task void TaskDebugUART(void);
/*外部变量*/
extern u8 SFVersion[3];
extern uint8_t g_GUIRxBuffer[2048];
extern uint8_t g_GUIReceiveState;

/*外部函数*/	

extern void CalibrationADscope(float *calvalue);


#endif
