#ifndef _USART3_H_
#define _USART3_H_

#include "stm32f4xx_usart.h"
#include "stm32f4xx_gpio.h"
#include "stm32f4xx_rcc.h"
#include "sys.h"
#include "stdio.h"
#include <stdlib.h>
#include <string.h>
#include "crc16.h"
//#include "init.h"
#include "GlobalDefine.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"
{
#endif
#endif



#ifndef u8
typedef unsigned char u8;
#endif

#ifndef u16
typedef unsigned short u16;
#endif

#ifndef u32
typedef unsigned int u32;
#endif


#define USART3RECV_BUF_LEN 100
#define F030_RECV_MODE_ENABLE  GPIO_ResetBits(GPIOD,GPIO_Pin_9)//RECV_Eable()
#define F030_RECV_MODE_DISABLE GPIO_SetBits(GPIOD,GPIO_Pin_9) //RECV_Disable()

#define USART3_RX_BUFSIZE	2048
#define USART3_TX_BUFSIZE	1024

typedef struct
{	
	u8 RxBuf[USART3_RX_BUFSIZE];
	u16 RxCount;
	u8 RxNewFlag;	
	u8 TxBuf[USART3_TX_BUFSIZE];
	u16 TxCount;
}USARTBUFF_T;

typedef  struct 
{	
float ua;
float	ub;
float	uc;
float	ia;
float	ib;
float	ic;
float 	pa;
float 	pb;
float 	pc;	
float	pttl;	
float 	qa;	
float 	qb;	
float 	qc;	
float 	qttl;	
float 	sa;	
float 	sb;	
float 	sc;	
float 	sttl;	
float 	freq;	
float 	cosa;	
float 	cosb;	
float 	cosc;	
float 	costtl;	
float	kwhttli;	
float	kvarhttli;	
float	thdUa;	
float	thdUb;	
float	thdUc;	
float 	thdUttl;	
float	thdlRmsa;	
float	thdlRmsb;	
float	thdlRmsc;	
float	thdlRmsttl;	
float	unblU;	
float 	unblI;	
float 	leakCurrent;	
float 	md;//
float 	loadRatio;	
float 	di1State;	
float 	di2State;	
float 	temp1;	
float 	temp2;	
float 	temp3;	
float 	temp4;	
float 	Rssi;	
float 	NetState;	
float 	SIMState;	
float 	SIDState;
}
F030DataStruct;

typedef struct
{	
float AI1;	
float AI2;	
float temp1;	
float temp2;	
float temp3;	
float temp4;	
}ADIO_232DataSturct;




extern uint8_t _F030Revflag;

extern void USART3_Init(void);
extern int usart3TxDataTo030(int len);
extern int usart3TxData(void* data,int len);
extern int usart3RxDataFrom030(void* data,int len);
extern void USART3_IRQHandler(void);
extern void sendDatatoF030(void);
extern void get030StruData(void);
extern float Retainxbits(float data,uint8_t x);

#endif









