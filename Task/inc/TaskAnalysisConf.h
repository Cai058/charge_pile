#ifndef __TASKANALYSISCONF_H_
#define __TASKANALYSISCONF_H_

#include "MQTT_Handle.h"
#include "UpdateHandle.h"
#include "eepromHandle.h"
#include "TaskEventRecord.h"
#include "zlib.h"
#include "DiDoAi.h"
#include "transport.h"
#include "timer.h"	
#include "eepromHandle.h"
#include "poolchunk.h"


/*宏定义*/
#define MQTT_PUBLOAD_LEN  (8*1024)////by cph 0621


/*提供给外部的函数*/
extern unsigned char pubLoadCCM [MQTT_PUBLOAD_LEN] ;
extern __task void Task_4GAnalysisConf(void);///by cph 0716

/*引用外部变量*/
extern OS_MUT Mutpublish;
extern char Downloadmd5[50];
extern char Downloadurl[100];
//extern uint8_t UpdateCommand;///by cph 0812
extern int g_CountTime;
//extern OS_MUT Mutsenddata;
extern u32 configBufCount;
extern EVENTTHTHRESHOLD EventThreshold;
extern PARAMS ParamsStruct;
///extern int PubackHandle(uint16_t msgid);//by cph 0731
extern float ADscopecal[12];
extern int SaveADCalPara(u8 *savepara);
 
/*外部变量*/
extern int GetRssi;
extern unsigned char RS485_Protocol;
extern unsigned char RS485_Workmode;
extern char* RS485_Para;
extern int SwitchType;
extern char Iccid[30];
extern int LibArrLen;
extern char DeviceType[50][25];
extern float FeatureLab[100][10];
extern char Readbuf[3072] SDRAM ;

extern float DeltaS;
extern int DelayAfWave;
extern u8  EachItemArrlen[50];
extern int DeviceTypeNum;
extern char Addr[20];
extern char Port[20];

extern void TCPRECV(void);
/*外部函数*/
extern void SystemReboot(void);
extern int NandFlash_format(void);///by cph 0723
extern int WriteHardWare_version(u8* Version);///by cph 0609
#endif
