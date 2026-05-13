#ifndef __2GMODULEHANDLE_H
#define __2GMODULEHANDLE_H

#include "timer.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include "transport.h"
#include "SaveLog.h"

#define GPRS_PWR	GPIO_Pin_2
#define GPRS_RST	GPIO_Pin_13
#define CONTRL_4V	GPIO_Pin_1

#define GPRS_PWR_HIGH()	GPIO_SetBits(GPIOH, GPRS_PWR)
#define GPRS_PWR_LOW()	GPIO_ResetBits(GPIOH, GPRS_PWR)
#define GPRS_RST_HIGH()	GPIO_SetBits(GPIOC, GPRS_RST)
#define GPRS_RST_LOW()	GPIO_ResetBits(GPIOC, GPRS_RST)
#define CONTRL_4V_HIGH()	GPIO_SetBits(GPIOI, CONTRL_4V)
#define CONTRL_4V_LOW()	  GPIO_ResetBits(GPIOI, CONTRL_4V)

/*外部变量*/
extern uint8_t g_NetRxBuffer[MAX_CODE_LEN];		//串口4接收数据
extern unsigned int g_NetRxCounter;			//串口4接收数据长度
extern volatile uint8_t g_NetReceiveState;		//串口4接收完1帧数据标志
extern char SID[12];

extern int PPPConnect(void);
extern int Wait4GModuleAck(char *ack);//by cph 0628
extern int Get4GModuleAck(char *ack);
extern void Reboot4GModule(void);
extern int CheckSignalStrength(void);
int _4GModuleReadyToConnect(void);
extern void GPRS_shotDown(void);///by cph 0706
extern void GPRS_Reset(void);////by cph 0706
extern int _4GModule_SIM_test(void);//by cph 00707


#endif
