#ifndef __DLT645_HANDLE_H
#define __DLT645_HANDLE_H

#include "stm32f4xx_usart.h"
#include "stm32f4xx_gpio.h"
#include "stm32f4xx_rcc.h"
#include "sys.h"
#include "timer.h"
#include "stdio.h"
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "485uart.h"
#include "GlobalDefine.h"
#include "cJSON.h"

#define DLT_1997	0
#define	DLT_2007	1 

/* DLT645电表信息结构 */
typedef struct {
	uint8_t meter_addr[6];	/* 电表通信地址 */
	uint8_t confirmed;		/* 电表通信配置已确认的标志, 已确认的电表此项为1 */
	uint8_t protocol;		/* 电表规约, DLT_1997或DLT_2007 */
	uint32_t baudrate;		/* 电表串口通信波特率 */
}DLT645_INFO;

/* DLT645主寻数据项结构 */
typedef struct {
	char name[15];			/* 数据项名称 */
	uint8_t id[4];			/* 数据标识 */
	uint8_t bytes;			/* 数据长度,字节数 */
	float 	ratio;			/* 系数 */
	bool sign_bit;			/* 是否包含符号位,07规约部分数据项包含符号位,最高位为符号位 0正1负 */
}DLT645_ITEM;

int DLT_ReadConfigInfo(cJSON *root);
int DLT_Poll(void);



extern char SID[12];



#endif

