#ifndef __TASKOPERATION_485_H
#define __TASKOPERATION_485_H

#include  <string.h>
#include  <stdio.h>
#include "stm32f4xx_usart.h"
#include "eeprom.h"
#include "485uart.h"
#include "modbusHandle.h"
#include "dlt645Handle.h"
#include "listen485Handle.h"
#include "slave485Handle.h"


#ifndef u8
typedef unsigned char u8;
#endif

#ifndef u16
typedef unsigned short u16;
#endif

#ifndef u32
typedef unsigned int u32;
#endif

/*宏定义*/
#define SLAVEID_ADDRESS  0
#define BATBRAT_ADDRESS  1
#define HARM_ADDRESS     2
	
#define THREESECOND			30
#define FIVESECOND			50
#define SEVENSECOND			70

/*外部变量*/
extern uint16_t Feeddogflag;
extern __task void TaskOperation_485(void);
#endif
