#ifndef __TASKEVENTRECORD_H
#define __TASKEVENTRECORD_H

#include "GlobalDefine.h"
#include "TaskFeedWatchdog.h"
#include "JsonHandle.h"

#define MAX3(a,b,c) (a>b?(a>c?a:c):(b>c?b:c)) 
#define MAX2(a,b) (a>b?a:b) 

#define MIN3(a,b,c) (a<b?(a<c?a:c):(b<c?b:c)) 
#define MIN2(a,b) (a<b?a:b) 


#define	PHASEA				 6
#define	PHASEB				 7
#define	PHASEC				 8
#define	UTHD					 9
#define	ITHD					 10

#define	OVERTEMP				"overTemp"
#define	LEAKCURRENT			"overResidualCurrent"
#define	LOADRATE 				"overPR"
#define	OVERTHDU 				"overTHDU"
#define POWERQUALITY		"power_quality_low"///by zl
#define	OVERTHDI 				"overTHDI"
#define	OVERTEMPONEMIN 	"overTempRange1min"
#define OVERTEMPQUARTER "overTempRange15min"
#define OVERU 					"overU"
#define	OVERI					  "overI"
#define OVERLOADI				"ele_overload"///by zl
#define UNDERU 					"underU"
#define UNDERPF 				"underPhasePF"
#define UNBALANCEU 			"unbalanceU"
#define UNBALANCEI 			"unbalanceI"
#define UNDERTOTALPF 		"underTotalPF"

#define LOCATION1 			"temp1"
#define LOCATION2 			"temp2"
#define LOCATION3 			"temp3"
#define LOCATION4 			"temp4"


typedef  struct 
{
 U16   unbalanceUcnter;
 U16   unbalanceIcnter;
 U16   underUcnter[3];
 U16   overUcnter[3];	
 U16   overIcnter[3];		
 U16   overPcnter[3];	
 U16   failureIcnter[3];
 U16   underPFcnter[3];
 U16   underPFTtlcnter[3];
 U16   reversePcnter[3];
 U16   failurePhasecnter[3];
 U16   loseUcnter[3];
 U16   loseUallcnter[3];
 U16   reversePhSeqUcnter[3];
 U16   reversePhSeqIcnter[3];	
 U16   overDemandcnter[3];
 U16   uTHDcnter[3];
 U16   iTHDcnter[3];

}EVENTRECORDCNTER;




typedef  struct 
{
 float MaxUA;
 float MaxUB;	
 float MaxUC;

 float MaxIA;	
 float MaxIB;
 float MaxIC;

 float MinUA;
 float MinUB;
 float MinUC;
	
 float MinPF;
	
 float MinSinglePF[3];	

 float MaxTemperature[8];
	
 float MaxUnbalanceU;
 float MaxUnbalanceI;

}LIMITVALUE;

typedef struct///by zl
{
	int PCnter5to125W[3];// hzl 8.27
	int PCnterMinus5to125W[3];

	
}
WAVECNTER_ELEIRON;


extern float fCurrentTemp[4];
extern float fDelTempOneMin[4];
extern float fDelTempQuaMin[4];
extern float MaxLCRange1min;//by zl
extern u16 MaxLCnum;
extern u8 ArrFullFlag;///////by hzl 0708
extern float CalWaveArr[3][180];
extern u8 CountWorkshopFlag[3];

extern __task void TaskEventRecord(void);

#endif
