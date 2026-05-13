#ifndef __JSONHANDLE_H
#define __JSONHANDLE_H

#include "cJSON.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "GetLatestDocumemt.h"
#include "GlobalDefine.h"
#include "RTC.h"
#include "SaveLog.h"
#include "2GModuleHandle.h"
#include "meterHandle.h"
#include "OpenNumTest.h"
#include "time.h"

#define VOL_OVER_VALUE			10
#define CUR_OVER_VALUE			11
#define VOL_CHANGE				12
#define CUR_CHANGE				13
#define NORMAL_SCOPE			14

typedef  struct 
{

 float ctra;
 float ptra;
 float vca;
 float tca;
 float rva;
 float imaxa;

 float ctrb;
 float ptrb;
 float vcb;
 float tcb;
 float rvb;
 float imaxb;	
	
 float ctrc;
 float ptrc;
 float vcc;
 float tcc;
 float rvc;
 float imaxc;	
 
 float nom_freq;
 
 float ctnum;	//by zl 0716

}PARAMS;


/*变量声明*/
extern char SID[12];
//extern uint8_t Timesource;///by cph 0813
extern char Addr[20];
extern char Port[20];
extern char Iccid[30];

/*函数声明*/
extern void SaveScopedata(uint8_t type,uint8_t buffcount,uint8_t wavecount);
extern void SaveMeterElementdata(uint8_t saveharm);
extern void Device_Net_State_log(void);///by cph 0715
extern int NandFlash_format(void);///by cph 0723
extern int  WriteFileToNand(char *TextBuff, int TextSize, int FileType);
#endif
