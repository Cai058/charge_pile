#ifndef __TASKDIDOAI_H
#define __TASKDIDOAI_H

//#include "DiDoAi.h"//////by cph 0622
#include "RTL.h"
//#include "GlobalDefine.h"
//#include "TaskFeedWatchdog.h"
#include <math.h>
//#include "timer.h"	
//#include "atm90e36.h"
#include "meterHandle.h"

extern float fCurrentTemp[4];
extern float fDelTempOneMin[4];
extern float fDelTempQuaMin[4];
extern u8 uDiState[2];
extern float DeltaS;
extern u8 saveEeltricAbraFlag[3];
extern float SvaluetNow[3];
extern int LibArrLen;

extern char DeviceType[50][25];
extern float FeatureLab[100][10];
typedef struct {
	float Pmax[3];
	float Pmedi[3];
	float Qmax[3];
	float Qmedi[3];	
	float COSmax[3];
	float COSmedi[3];
	float THDImax[3];
	float THDImedi[3];
	
}MAX_MEDI_VAL;

/*电气参数结构体*/
typedef struct
{
	float ua;
	float ub;
	float uc;
	
	float ia;
	float ib;
	float ic;	

	float pttl;	
	float pa;
	float pb;
	float pc;
	float qttl;
	float qa;
	float qb;
	float qc;		
	float sttl;
	float sa;
	float sb;
	float sc;	
	
	float costtl;
	float cosa;
	float cosb;	
	float cosc;	
		
	float fundia;
	float fundib;
	float fundic;	
	float THD[6];
	
	float fundpttl;
	float fundpa;
	float fundpb;
	float fundpc;
	float harmpttl;
	float harmpa;
	float harmpb;
	float harmpc;

	float hria2;
	float hrib2;
	float hric2;

	float hria3;
	float hrib3;
	float hric3;
	
	float hria5;
	float hrib5;
	float hric5;

	float hria7;///by hzl 0708
	float hrib7;
	float hric7;
	
	float hria9;
	float hrib9;
	float hric9;
	
		
}S_ATM90E36_RECON_VALUE;

extern OS_MUT MutReadIC;

extern __task void Task_Recognition(void);

#endif
