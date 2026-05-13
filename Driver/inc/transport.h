#ifndef __TRANSPORT_H
#define __TRANSPORT_H
 
#include "stm32f4xx.h"
#include "stdio.h"
#include "string.h"
#include "stdlib.h"
#include "RTL.h"
#include "poolchunk.h"
#include "GlobalDefine.h"
#include "MQTTPacket.h"



/*宏定义*/
#define MAX_CONFIG_LEN  (3*1024)///by cph 0923
#define MAX_USART_SEND_LEN (9*1024)
#define MAX_CODE_LEN    358400//307200   /////350k by cph0802

/*本函数对外的提供的变量或者函数*/

extern char confiBufCCM[MAX_CONFIG_LEN];
extern u32 configBufCount;
extern uint8_t *usar4tSendBuff;
extern u32 g_NetRxCounter;		//串口2接收数据长度
extern volatile uint8_t g_NetReceiveState;		//串口2接收1帧数据标志

extern volatile u8 usart_ORE_flag;

extern OS_SEM Sem4GModelSerialPort ; 

/*对外的函数引用*/
extern int transport_sendPacketBuffer(unsigned char* buf, int buflen);
extern int transport_getdata(unsigned char* buf, int count);
extern void GUICOM1Init(void);
extern void GPRSCOM4Init(void);
extern int sendchar(int ch);
extern void SendATCommand(char *buf);
extern void SendATCommandNoEnter(char *buf);
extern void Reset4GCOMData(void);///by cph 0628
extern void ResetGUICOMData(void);
extern void assert_failed(uint8_t* file, uint32_t line);
extern void SendToGUI(u8 *send,u16 len);
extern void SendPublishbuf(char *buf,int len);

extern void Reset4GModeRxBuffer(u32 size);

/*引用的外部变量声明*/
extern OS_TID GprsSendRecv;
extern OS_TID AnalysisConf;
extern uint8_t Transmodeflag;
extern volatile uint8_t Publishflag;///by cph 0731
extern uint8_t Connectflag;



#endif
