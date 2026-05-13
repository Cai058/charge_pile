#ifndef __METERHANDLE_H_
#define __METERHANDLE_H_

#include <stdio.h>
#include <string.h>
#include <math.h>
#include "atm90e36.h"
#include "timer.h"
#include "RTL.h"
#include "GlobalDefine.h"
#include "JsonHandle.h"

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

/*宏定义*/				
#define	SYSSTATUS1		0x02			
#define	FUNCEN0			0x03		
#define	FUNCEN1			0x04		
#define	ZXCONFIG		0x07			
#define	SAGTH			0x08	
#define	PHASELOSSTH		0x09		
#define	INWARNTH0		0x0A			
#define	INWARNTH1		0x0B			
#define	THDNUTH			0x0C		
#define	THDNITH			0x0D	
#define	DMACTRL			0x0E		
#define	LASTSPIDATA		0x0F				
#define	DETECTCTRL		0x10				
#define	DETECTTH1		0x11			
#define	DETECTTH3		0x13			
#define	PMOFFSETA		0x14			
#define	PMOFFSETB		0x15		
#define	PMPGA			0x17	
#define	PMIRMSB			0x19		
#define	PMCONFIG		0x1B			
#define	PMIRMSLSB		0x1D	
#define	MMODE0			0x33
#define	SSTARTTH		0x37	
#define	QPHASETH		0x39			
#define	CS0				0x3B
#define	QOFFSETA		0x42		
#define	POFFSETB		0x43			
#define	QOFFSETB		0x44			
#define	POFFSETC		0x45			
#define	QOFFSETC		0x46			
#define	CS1				0x4D

#define	POFFSETAF		0x51			
#define	POFFSETCF		0x53			
#define	PGAINBF			0x55		
#define	CS2				0x57					
#define	UOFFSETA		0x63			
#define	IOFFSETA		0x64		
#define	UOFFSETB		0x67			
#define	IOFFSETB		0x68		
#define	UOFFSETC		0x6B	
#define	IOFFSETC		0x6C
#define	IGAINN	   		0x6D
#define	IOFFSETN		0x6E
#define	CS3         	0x6F
#define	AP_ENERGYT		0x80
#define	AP_ENERGYA		0x81
#define	AP_ENERGYB		0x82
#define	AP_ENERGYC		0x83
#define	AN_ENERGYT		0x84
#define	AN_ENERGYA		0x85
#define	AN_ENERGYB		0x86
#define	AN_ENERGYC		0x87
#define	RP_ENERGYT		0x88
#define	RP_ENERGYA		0x89
#define	RP_ENERGYB		0x8A
#define	RP_ENERGYC		0x8B
#define	RN_ENERGYT		0x8C
#define	RN_ENERGYA		0x8D
#define	RN_ENERGYB		0x8E
#define	RN_ENERGYC		0x8F
#define	S_AENERGYT		0x90
#define	S_ENERGYA		0x91
#define	S_ENERGYB		0x92
#define	S_ENERGYC		0x93
#define	S_VENERGYT		0x94
#define	ENSTATUS0		0x95
#define	ENSTATUS1		0x96
#define	S_VMEAN_T		0x98
#define	S_VMEAN_TLSB	0x99

#define	APENERGYTF		0xA0				
#define	APENERGYAF		0xA1				
#define	APENERGYBF		0xA2				
#define	APENERGYCF		0xA3				
#define	ANENERGYTF		0xA4				
#define	ANENERGYAF		0xA5				
#define	ANENERGYBF		0xA6				
#define	ANENERGYCF		0xA7				
#define	APENERGYTH		0xA8				
#define	APENERGYAH		0xA9				
#define	APENERGYBH		0xAA				
#define	APENERGYCH		0xAB				
#define	ANENERGYTH		0xAC				
#define	ANENERGYAH		0xAD				
#define	ANENERGYBH		0xAE	
#define	PMEANT			0xB0
#define	SAMEANT			0xB8	
#define	SMEANB			0xBA		
#define	SMEANC			0xBB		
#define	PFMEANT			0xBC	
#define	PFMEANA			0xBD	
#define	PFMEANB			0xBE		
#define	PFMEANC			0xBF		
#define	PMEANTLSB		0xC0			
#define	PMEANALSB		0xC1			
#define	PMEANBLSB		0xC2			
#define	PMEANCLSB		0xC3			
#define	QMEANTLSB		0xC4			
#define	QMEANALSB		0xC5			
#define	QMEANBLSB		0xC6			
#define	QMEANCLSB		0xC7			
#define	SAMEANTLSB		0xC8			
#define	SMEANALSB		0xC9		
#define	PMEANTF			0xD0		
#define	PMEANAF			0xD1		
#define	PMEANBF			0xD2		
#define	PMEANCF			0xD3		
#define	PMEANTH			0xD4		
#define	PMEANAH			0xD5		
#define	PMEANBH			0xD6		
#define	PMEANCH			0xD7	

#define	URMSA			0xD9		
#define	URMSB			0xDA		
#define	URMSC			0xDB	
#define	URMSN0			0xDC	

#define	IRMSA			0xDD		
#define	IRMSB			0xDE	
#define	IRMSC			0xDF
#define	PMEANTFLSB		0xE0
#define	PMEANCFLSB		0xE3				
#define	PMEANCHLSB		0xE7
#define	URMSALSB		0xE9
#define	URMSBLSB		0xEA			
#define	IRMSALSB		0xED			
#define	IRMSCLSB		0xEF			
#define	THDNUB			0xF2	
#define	THDNIA			0xF5		
#define	THDNIC			0xF7
#define	FREQU			0xF8
#define	PANGLEA			0xF9		
#define	PANGLEB			0xFA		
#define	TEMP			0xFC
#define	UANGLEA			0xFD
#define	UANGLEB			0xFE	
#define	AI_HR2			0x100	
#define AI_THD			0x11F
#define BI_THD			0x13F
#define CI_THD			0x15F
#define	BI_HR2			0x120
#define	CI_HR2			0x140
#define	AV_HR2			0x160
#define	AV_THD			0x17F
#define	BV_HR2			0x180
#define	BV_THD			0x19F
#define	CV_HR2			0x1A0
#define	CV_THD			0x1BF
#define	AI_FUND			0x1C0
#define	AV_FUND			0x1C1
#define	BI_FUND			0x1C2
#define	BV_FUND			0x1C3
#define	CI_FUND			0x1C4
#define	CV_FUND			0x1C5
#define HARM_CONFIG 	0x1D0
#define HARM_STATU  	0x1D1

#define CF1_NUMNER    	  3600
#define ENERGY_LSB        (1/CF1_NUMNER*0.1)

#define  CONST_10      			10
#define  PL_CONSTANT 			6400
#define  CONSTANT_1000	    	1000
#define  CONSTANT_1_1000 		0.001f
#define  CONSTANT_10 			10
#define  CORRECTED_PARAMTER     1
#define  CONST_100_multiply     100.0f
#define  FABS(a)  				((a)>0?(a):(-a))


#define   PRINTF_TEST_COMM   0
#define   PRINTF_TEST_HARM   0
#define   PRINTF_CALIBRATION 0


/*函数声明*/
void ReadCommElectricPamamter(void);
void ReadCommElectricCalib(void);
void ReadEnergy(void);
u8 CheckM90e36Status(void);
void ReadFundHarmPamamter(void);
void enableHarmCal(void);
extern void elementData_FilterPhase(cJSON *root,uint8_t saveharmflag,char* Phase);//by zl
void elementData_FilterPhaseV2(cJSON *root,uint8_t saveharmflag,char* Phase);///by zl 0716
void elementData_Filter(cJSON *root,uint8_t saveharmflag);
void elementData_FilterV2(cJSON *root,uint8_t saveharmflag);///by zl 0716


#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif
