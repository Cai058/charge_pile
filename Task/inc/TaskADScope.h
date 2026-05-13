#ifndef _SCOPEHANDLE_H_
#define _SCOPEHANDLE_H_

#include "GlobalDefine.h"
#include "adc.h"
#include "timer.h"
#include "JsonHandle.h"
#include "math.h"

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

/*∫Í∂®“Â*/
#define		MAXWAVE				280
#define 	SHORTSCOPECOUNT		20
#define 	LONGSCOPECOUNT		20

extern __task void TaskADScope(void);
extern __task void TaskADScopeSaveFile(void);
extern __task void TaskDiDOAi_Temp(void);//by hzl 7.16

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif
