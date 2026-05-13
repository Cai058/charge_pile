#ifndef __SLAVE485HANDLE_H
#define __SLAVE485HANDLE_H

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
#include "md5_cal.h"
#include "PCF8563_driver.h"

/* 从机模式报文标识 */

#define FILE_ASK			0xC1	/* CS12请求文件 */		
#define FILE_UPLOAD			0xC2	/* CS12请求传输文件 */
#define FILE_DONE			0xC3	/* CS12确认文件传输结束 */
#define CONFIG_ASK			0xC4	/* CS12请求下发配置文件 */
#define CONFIG_DOWNLOAD 	0xC5	/* CS12传输配置文件内容 */
#define FIX_TIME			0xC6	/* CS12下发对时信息 */

#define RSP_FILE_ASK		0xB1	/* PB820响应0xC1报文, 若有文件需上传则反馈文件信息, 准备传输文件内容 */
#define RSP_FILE_UPLOAD		0xB2	/* PB820响应0xC2报文, 传输文件 */
#define RSP_FILE_DONE		0xB3	/* PB820响应0xC3报文, 若CS12确认文件接收成功则删除本地文件 */
#define RSP_CONFIG_ASK		0xB4	/* PB820响应0xC4报文, 准备接收配置文件 */
#define RSP_CONFIG_DOWNLOAD	0xB5	/* PB820响应0xC5报文, 接收配置文件内容 */
#define RSP_FIX_TIME		0xB6	/* PB820响应0xC6报文, 接收时间信息*/

/* 声明外部变量 */
extern char SID[12];

void Slave485_Main(void);
#endif

