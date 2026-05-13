#ifndef __EEPROMHANDLE_H
#define __EEPROMHANDLE_H

#include <string.h>
#include "stm32f4xx.h"
#include "GlobalDefine.h"
#include "eeprom.h"
#include "timer.h"
#include "cJSON.h"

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
	
#ifndef u64
typedef unsigned long long u64;
#endif

/*�ⲿ����*/	
extern uint8_t Systemrebootflag;

/*��������*/	
int ReadParameterFromEeprom(void);
void CleanEnergToEeprom(void);
u8 SaveEnergToEeprom(void);
int saveCalibrationToEeprom(void);
void SetRebootFlag(uint8_t flag);
void eepromHandle(void);
void SaveMaxdemandToEeprom(uint8_t type);


#define TEMP1STARTADDR 		  ((float*)(&EventThreshold))
#define TEMP2STARTADDR 		  (((float*)(&EventThreshold))+6)
#define TEMP3STARTADDR 		  (((float*)(&EventThreshold))+12)
#define TEMP4STARTADDR		  (((float*)(&EventThreshold))+18)
#define LEAKCURRENTADDR  		(((float*)(&EventThreshold))+24)
#define LOADRATEADDR  		  (((float*)(&EventThreshold))+26)
#define THDUATHRDADDR		  	(((float*)(&EventThreshold))+28)	
#define THDUAENABLEADDR			(((float*)(&EventThreshold))+29)
#define THDIADDR			      (((float*)(&EventThreshold))+30)
	
#define OVERUSTARTADDR      (((float*)(&EventThreshold))+32)	
#define OVERIATHRDADDR      (((float*)(&EventThreshold))+35)
#define OVERIADURAADDR      (((float*)(&EventThreshold))+36)
#define OVERIAENABLEADDR    (((float*)(&EventThreshold))+37)	
#define UNDERUSTARTADDR     (((float*)(&EventThreshold))+38)
#define UNBALANCEUSTARTADDR (((float*)(&EventThreshold))+41)
#define UNBALANCEISTARTADDR (((float*)(&EventThreshold))+44)
#define UNDERPFTTSTARTADDR  (((float*)(&EventThreshold))+47)
#define UNDERPFSTARTADDR    (((float*)(&EventThreshold))+50)
	
#define OVERIBTHRDADDR      (((float*)(&EventThreshold))+53)
#define OVERIBDURAADDR      (((float*)(&EventThreshold))+54)
#define OVERIBENABLEADDR    (((float*)(&EventThreshold))+55)


#define OVERICTHRDADDR      (((float*)(&EventThreshold))+56)
#define OVERICDURAADDR      (((float*)(&EventThreshold))+57)
#define OVERICENABLEADDR    (((float*)(&EventThreshold))+58)

#define THDUBTHRDADDR		  	(((float*)(&EventThreshold))+59)	
#define THDUBENABLEADDR			(((float*)(&EventThreshold))+60)
	
#define THDUCTHRDADDR		  	(((float*)(&EventThreshold))+61)	
#define THDUCENABLEADDR			(((float*)(&EventThreshold))+62)
	
//PARAMS ����
#define CTRAADDR		  			((float*) (&ParamsStruct))
#define PTRAADDR		    		(((float*)(&ParamsStruct))+1)
#define VCAADDR		  				(((float*)(&ParamsStruct))+2)
#define TCAADDR		  				(((float*)(&ParamsStruct))+3)
#define RVAADDR							(((float*)(&ParamsStruct))+4)
#define	IMAXAADDR						(((float*)(&ParamsStruct))+5)	

#define CTRBADDR		  			(((float*)(&ParamsStruct))+6)
#define PTRBADDR		    		(((float*)(&ParamsStruct))+7)
#define VCBADDR		  				(((float*)(&ParamsStruct))+8)
#define TCBADDR		  				(((float*)(&ParamsStruct))+9)
#define RVBADDR							(((float*)(&ParamsStruct))+10)
#define	IMAXBADDR						(((float*)(&ParamsStruct))+11)	

#define CTRCADDR		  			(((float*)(&ParamsStruct))+12)
#define PTRCADDR		    		(((float*)(&ParamsStruct))+13)
#define VCCADDR		  				(((float*)(&ParamsStruct))+14)
#define TCCADDR		  				(((float*)(&ParamsStruct))+15)
#define RVCADDR							(((float*)(&ParamsStruct))+16)
#define	IMAXCADDR						(((float*)(&ParamsStruct))+17)	
#define	NOMFREQADDR					(((float*)(&ParamsStruct))+18)	

//PointsID ����
#define COMPANYIDADDR				((unsigned int*) (&DevicePointsID))
#define MONITORIDADDR				(((unsigned int*) (&DevicePointsID))+1)
#define POINTIDADDR					(((unsigned int*) (&DevicePointsID))+4)
#define T1LOCATIONADDR			(((unsigned int*) (&DevicePointsID))+7)
#define T2LOCATIONADDR			(((unsigned int*) (&DevicePointsID))+8)
#define T3LOCATIONADDR			(((unsigned int*) (&DevicePointsID))+9)
#define T4LOCATIONADDR			(((unsigned int*) (&DevicePointsID))+10)
#define RC1LOCATIONIDADDR		(((unsigned int*) (&DevicePointsID))+11)
#define RC2LOCATIONIDADDR		(((unsigned int*) (&DevicePointsID))+12)
#define SW1LOCATIONIDADDR		(((unsigned int*) (&DevicePointsID))+13)
#define SW2LOCATIONIDADDR		(((unsigned int*) (&DevicePointsID))+14)///by zl0716

//SID���Ⱥʹ�С	
#define SIDLEN		11
#define SIDSIZE   11+1


typedef  struct ////by zl 0716
{

//by zl
 float overTemp1TH[6];
 float overTemp2TH[6];	
 float overTemp3TH[6];	
 float overTemp4TH[6];
	
 float leakCurrentThrd;
 float leakCurrentEnable;
 float loadRateThrd;
 float loadRateEnable;	
	
 float UTHDaThrd;//by zl
 float UTHDaEnable;
	
 float ITHDThrd;
 float ITHDEnable;	

  
 float overUThrd;
 float overUTime;
 float overUEnable;
	
 float overIaThrd;
 float overIaTime;
 float overIaEnable;
 
 float underUThrd;
 float underUTime;  
 float underUEnable;
 float unbalanceUThrd;
 float unbalanceUTime;
 float unbalanceUEnable;
 float unbalanceIThrd; 
 float unbalanceITime; 
 float unbalanceIEnable;
 float underPFTtlThrd;
 float underPFTtlTime;
 float underPFTtlEnable;
 float underPFThrd;
 float underPFTime;
 float underPFEnable;

	
 float overIbThrd;//by zl
 float overIbTime;
 float overIbEnable;

 float overIcThrd;
 float overIcTime;
 float overIcEnable;
	
 float UTHDbThrd;
 float UTHDbEnable;
 
 float UTHDcThrd;
 float UTHDcEnable;

 
}EVENTTHTHRESHOLD;


//������ֵ�Ͳ����ĺ���
int UpdateTemp(cJSON*InsertItem,void*StructAddr);
int UpdateAdio(cJSON*InsertItem,void*StructAddr);
int UpdateElectric(cJSON* InsertItem,void*StructAddr);
int save_charing_info_to_eeprom( void *p_dat, u16 offset, u16 len ) ;
int get_charing_info_from_eeprom( void *p_dat, u32 len );
int record_charging_station_operation_information( void *p_dat, u16 offset, u16 len ) ;
//
extern int NandFlash_format(void);///by hzl 0819

extern int SaveRebootTimeFunc(u8 *ptr_data);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif
