#ifndef __MODBUSHANDLE_H
#define __MODBUSHANDLE_H

#include "stm32f4xx_usart.h"
#include "stm32f4xx_gpio.h"
#include "stm32f4xx_rcc.h"
#include "sys.h"
#include "timer.h"
#include "stdio.h"
#include <stdlib.h>
#include <string.h>
#include "crc16.h"
#include "485uart.h"
#include "GlobalDefine.h"
#include "cJSON.h"
#include "PCF8563_driver.h"

/* Data Format Definition */
#define MODBUS_8U	0			/* unsigned char */
#define MODBUS_8S	1			/* signed char */
#define MODBUS_16U 	2			/* unsigned short */
#define MODBUS_16S	3			/* signed short */
#define MODBUS_32U	4			/* unsigned int */
#define MODBUS_32S	5			/* signed int */
#define MODBUS_32F	6			/* float */
#define MODBUS_64D	7			/* double */

/*
MODBUS字节序,MODBUS协议规定的寄存器为16位,16位数据按照高字节在前,低字节在后的顺序存储
对于32位数据需要拆分存储到两个寄存器中,协议未规定两个寄存器的先后顺序,所以可能会有两种
存储方式.32位数字0x00112233可能被存储为先0x0011后0x2233或者先0x2233后0x0011
*/
#define MODBUS0123	0	/* Modbus Tools中32位数据 Inverse*/
#define MODBUS2301	1	/* Modbus Tools中32位数据默认 */

/* MODBUS从机数据点表结构 */
typedef struct{
	char   		key[30];		/* data name */
	uint8_t		fcode;			/* function code */
	uint16_t 	reg;			/* reg addr */
	uint8_t 	num;			/* data quantity */
	uint8_t 	endian;			/* data Endianness */
	uint8_t 	format;			/* data format */
	float 		ratio;			/* data ratio */
   int 		threshold;	// 告警阈值
}MODBUS_TABLE;
/* MODBUS从机配置信息结构 */
typedef struct{
	uint8_t			slave_addr;		/* 从机地址 */
	RS485CONFIG_T 	g_config;		/* 串口配置 */
	uint16_t		meter_data_num;		/* 电气量数据点个数 */
	MODBUS_TABLE 	*meter_table;	/* 电气量数据点表 */
	uint16_t		other_data_num;		/* 其他类型数据点个数 */
	MODBUS_TABLE 	*other_table;	/* 其他类型数据点表*/
  	char   pdata_type[20];         /*other 类型数据的具体类型，如PCS\THSensor\Alarm\DS18B20*/
   uint8_t  current_error_channel[20];    //记录485从机当前故障通道号
   uint8_t  pre_error_channel[20];
}MODBUS_INFO;


extern RS485CONFIG_T CustoConfig;
extern char SID[12];



//函数声明
int RS485_ReadParameter(cJSON *para);
int MODH_ReadConfigInfo(cJSON *root);
int MODH_Poll(void);
int CUSTO_Poll(void);
int CUSTO_ReadConfigInfo(cJSON *root);
extern int  WriteFileToNand(char *TextBuff, int TextSize, int FileType);
#endif

