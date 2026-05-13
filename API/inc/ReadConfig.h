#ifndef __READCONFIG_H__
#define __READCONFIG_H__

#include "GetLatestDocumemt.h"
#include "OpenNumTest.h"
#include "SaveLog.h"
#include "TaskEventRecord.h"
#include "eepromHandle.h"




extern EVENTTHTHRESHOLD EventThreshold;
extern PARAMS ParamsStruct;
extern char SID[12];
extern uint8_t Systemrebootflag;
extern int RS485_Config(void);

extern int ReadRebootTime(u8 *ptr_dat) ; 

/*��������*/
extern void ReadConfig(void);
extern int ReadParaConfig(void);
extern int ReadDIDOConfig(void);
extern int ReadRecogUConfig(void);
extern int ReadIDS(void);////by zl 0716
extern int ReadDataKeyConfig(void);
extern int ReadElectricConfig(void);
extern int ReadIpPortConfig(void);
extern int ReadModbus(void);
extern void ReadCommElectricPamamter(void);
#endif
